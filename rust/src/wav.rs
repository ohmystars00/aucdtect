//! WAV input (08048ba8, 08048a90), with the original's stdio behaviour: 32-bit relative seeks, reads
//! until EOF regardless of the data chunk length, and a read buffer that persists across files.
//!
//! EXTENSION: FLAC input (recognised by its "fLaC" magic, on files and on stdin). It is decoded into
//! exactly the byte stream `flac -d` writes (a canonical 44-byte WAV header followed by the PCM data)
//! and fed through the same reader, so a .flac gives the same result as the original run on the
//! decoded .wav.
//!
//! EXTENSION: FLAC with a bit depth other than 16 (typically 24-bit) is converted to 16-bit first,
//! the way ffmpeg converts it by default (drop the low bits; shallower depths are shifted up). The
//! original only reads 16-bit, so these verdicts come from a step it never did; callers are told
//! through the `announce` callback so they can say so.
//!
//! EXTENSION: FLAC files as they occur in libraries are read the way ffmpeg and the reference
//! decoder read them: an ID3v2 tag in front of the stream is skipped, and bytes after the last
//! sample (an ID3v1 tag, padding, junk) are ignored. A stream cut short is analysed as far as it
//! decodes and reported as such (`Short`); damage inside the stream (a frame that fails its CRC or
//! does not parse) is an error, `Error::Damaged`.

use std::cell::RefCell;
use std::fs::File;
use std::io::{self, Cursor, Read, Seek, SeekFrom};
use std::path::Path;
use std::rc::Rc;

use crate::analysis::{Analyzer, BLOCK};
use crate::x87;

pub enum Error {
    /// Printed to stdout, exit status 1.
    Fatal(&'static str),
    Open,
    /// A FLAC stream damaged before its end: what failed, and where (seconds into the audio).
    Damaged(String, f64),
}

/// A FLAC stream that ends before all its samples (a truncated file). The part that decodes was
/// analysed.
pub struct Short {
    pub decoded: u64,
    /// Samples the stream header promises, when it says.
    pub expected: Option<u64>,
    pub rate: u32,
}

/// How a FLAC stream ended, shared between the decoder and `Reader::process`.
#[derive(Default)]
struct FlacEnd {
    decoded: u64,
    short: bool,
    damage: Option<String>,
}

pub enum Input<'a> {
    Path(&'a Path),
    Stdin,
}

enum Src<'a> {
    /// A regular file: skips are seeks.
    File(File),
    /// stdin: skips are reads into the sample buffer, as in the original.
    Stdin(Box<dyn Read + 'a>),
    /// Decoded FLAC: skips discard bytes (the original would seek in the decoded .wav).
    Pcm(Box<dyn Read + 'a>),
}

struct Stream<'a> {
    src: Src<'a>,
    eof: bool,
    err: bool,
}

impl Stream<'_> {
    /// fread: fill as much of `buf` as possible; bytes of a partial trailing item are still stored.
    fn read_full(&mut self, buf: &mut [u8]) -> usize {
        let mut got = 0;
        while got < buf.len() {
            let r = match &mut self.src {
                Src::File(f) => f.read(&mut buf[got..]),
                Src::Stdin(s) | Src::Pcm(s) => s.read(&mut buf[got..]),
            };
            match r {
                Ok(0) => {
                    self.eof = true;
                    break;
                }
                Ok(k) => got += k,
                Err(e) if e.kind() == io::ErrorKind::Interrupted => {}
                Err(_) => {
                    self.err = true;
                    break;
                }
            }
        }
        got
    }

    /// Skip forward (08048a90). Returns 0 on success, like the original.
    fn skip(&mut self, n: u32, scratch: &mut [u8; 2 * BLOCK]) -> i32 {
        match &mut self.src {
            Src::File(f) => {
                // fseek(f, (long)n, SEEK_CUR) with a 32-bit long: large skips go backwards.
                let Ok(pos) = f.stream_position() else { return -1 };
                let new = pos as i64 + n as i32 as i64;
                if new < 0 || f.seek(SeekFrom::Start(new as u64)).is_err() {
                    return -1;
                }
                self.eof = false;
                0
            }
            Src::Pcm(s) => {
                // A FLAC stream's header has no extra chunks and at most 8 channels, so skips are
                // never large enough to be negative as a 32-bit long.
                if (n as i32) < 0 {
                    return -1;
                }
                if io::copy(&mut s.by_ref().take(n as u64), &mut io::sink()).is_err() {
                    self.err = true;
                }
                self.eof = false;
                0
            }
            Src::Stdin(_) => {
                // Reads into the sample buffer, which the next short block will partly reuse.
                let mut n = n;
                while n > 0x1fff && !self.err {
                    let got = self.read_full(&mut scratch[..0x2000]);
                    // DEVIATION: the original loops forever here at EOF (stdin with -m > 0).
                    if got == 0 {
                        return self.err as i32;
                    }
                    n -= got as u32;
                }
                if n != 0 {
                    self.read_full(&mut scratch[..n as usize]);
                }
                self.err as i32
            }
        }
    }
}

/// FLAC decoded to the bytes of the .wav that `flac -d` would write.
struct FlacWav<'r, R: Read> {
    blocks: claxon::frame::FrameReader<&'r mut claxon::input::BufferedReader<R>>,
    /// Source bit depth; samples are converted to 16-bit.
    bits: u32,
    buf: Vec<i32>,
    pending: Vec<u8>,
    pos: usize,
    total: Option<u64>,
    end: Rc<RefCell<FlacEnd>>,
}

impl<R: Read> Read for FlacWav<'_, R> {
    fn read(&mut self, out: &mut [u8]) -> io::Result<usize> {
        while self.pos == self.pending.len() {
            // Nothing is decoded past damage (claxon would carry on with the next frame).
            if self.end.borrow().damage.is_some() {
                return Err(io::Error::new(io::ErrorKind::InvalidData, "damaged FLAC"));
            }
            let buf = std::mem::take(&mut self.buf);
            match self.blocks.read_next_or_eof(buf) {
                Ok(Some(block)) => {
                    self.end.borrow_mut().decoded += block.duration() as u64;
                    self.pending.clear();
                    self.pos = 0;
                    for i in 0..block.duration() {
                        for ch in 0..block.channels() {
                            let v = block.sample(ch, i);
                            let v = if self.bits >= 16 { v >> (self.bits - 16) } else { v << (16 - self.bits) };
                            self.pending.extend_from_slice(&(v as i16).to_le_bytes());
                        }
                    }
                    self.buf = block.into_buffer();
                }
                Ok(None) => {
                    let mut end = self.end.borrow_mut();
                    end.short = self.total.map_or(false, |t| end.decoded < t);
                    return Ok(0);
                }
                Err(e) => {
                    let mut end = self.end.borrow_mut();
                    // Every sample is in: whatever follows the last frame is not audio.
                    if self.total.map_or(false, |t| end.decoded >= t) {
                        return Ok(0);
                    }
                    match e {
                        // The file ends inside a frame: cut short.
                        claxon::Error::IoError(ref io) if io.kind() == io::ErrorKind::UnexpectedEof => {
                            end.short = true;
                            return Ok(0);
                        }
                        claxon::Error::IoError(io) => return Err(io),
                        claxon::Error::FormatError(m) => end.damage = Some(m.to_string()),
                        claxon::Error::Unsupported(m) => end.damage = Some(format!("unsupported: {m}")),
                    }
                    return Err(io::Error::new(io::ErrorKind::InvalidData, "damaged FLAC"));
                }
            }
        }
        let n = out.len().min(self.pending.len() - self.pos);
        out[..n].copy_from_slice(&self.pending[self.pos..self.pos + n]);
        self.pos += n;
        Ok(n)
    }
}

/// The canonical 44-byte header of a 16-bit PCM .wav (as written by `flac -d`).
fn wav_header(info: &claxon::metadata::StreamInfo) -> Vec<u8> {
    let ch = info.channels;
    let bits = 16;
    let align = ch * 2;
    // Unknown length (streamed FLAC): flac -d writes a placeholder; only the progress display uses it.
    let data = info.samples.map_or(u32::MAX, |s| s.wrapping_mul(align as u64) as u32);
    let mut h = Vec::with_capacity(44);
    h.extend_from_slice(b"RIFF");
    h.extend_from_slice(&data.wrapping_add(36).to_le_bytes());
    h.extend_from_slice(b"WAVEfmt ");
    h.extend_from_slice(&16u32.to_le_bytes());
    h.extend_from_slice(&1u16.to_le_bytes());
    h.extend_from_slice(&(ch as u16).to_le_bytes());
    h.extend_from_slice(&info.sample_rate.to_le_bytes());
    h.extend_from_slice(&(info.sample_rate * align).to_le_bytes());
    h.extend_from_slice(&(align as u16).to_le_bytes());
    h.extend_from_slice(&(bits as u16).to_le_bytes());
    h.extend_from_slice(b"data");
    h.extend_from_slice(&data.to_le_bytes());
    h
}

fn u16le(b: &[u8], o: usize) -> u16 {
    u16::from_le_bytes([b[o], b[o + 1]])
}

fn u32le(b: &[u8], o: usize) -> u32 {
    u32::from_le_bytes([b[o], b[o + 1], b[o + 2], b[o + 3]])
}

pub struct Reader {
    /// The original's static read buffer: a short final read leaves the previous block's tail (or
    /// the previous file's) in place, and it is analysed again.
    buf: Box<[u8; 2 * BLOCK]>,
    /// Print the original's "Data analysis: [n%]" progress to stderr.
    pub progress: bool,
}

impl Default for Reader {
    fn default() -> Self {
        Self::new()
    }
}

/// The length of an ID3v2 tag that starts with `head` ("ID3", version, flags, syncsafe size), or
/// None if `head` is not one.
fn id3v2_len(head: &[u8]) -> Option<u64> {
    if head.len() < 10 || &head[0..3] != b"ID3" || head[3] == 0xff || head[4] == 0xff || head[6..10].iter().any(|&b| b >= 0x80) {
        return None;
    }
    let size = head[6..10].iter().fold(0u64, |a, &b| a << 7 | b as u64);
    let footer = if head[5] & 0x10 != 0 { 10 } else { 0 };
    Some(10 + size + footer)
}

/// Peek at a regular file: the offset of its FLAC stream (behind any ID3v2 tags), or None (left
/// at the start either way).
fn flac_offset(f: &mut File) -> Option<u64> {
    let mut off = 0u64;
    loop {
        let mut head = Vec::with_capacity(10);
        if f.seek(SeekFrom::Start(off)).is_err() || (&mut *f).take(10).read_to_end(&mut head).is_err() {
            return None;
        }
        if head.starts_with(b"fLaC") {
            return Some(off);
        }
        off += id3v2_len(&head)?;
    }
}

/// The same on a stream: tags are read past. Returns the bytes after them (to be read again) and
/// whether they start a FLAC stream.
fn skip_id3_stream(r: &mut dyn Read) -> (Vec<u8>, bool) {
    loop {
        let mut head = Vec::with_capacity(10);
        let _ = (&mut *r).take(4).read_to_end(&mut head);
        if head.starts_with(b"fLaC") || &head[..head.len().min(3)] != b"ID3" {
            let flac = head.starts_with(b"fLaC");
            return (head, flac);
        }
        let _ = (&mut *r).take(6).read_to_end(&mut head);
        match id3v2_len(&head) {
            Some(n) => {
                if io::copy(&mut (&mut *r).take(n - 10), &mut io::sink()).ok() != Some(n - 10) {
                    return (Vec::new(), false);
                }
            }
            None => return (head, false),
        }
    }
}

impl Reader {
    pub fn new() -> Reader {
        Reader { buf: Box::new([0; 2 * BLOCK]), progress: true }
    }

    /// Open the input and feed it to the analyser. `announce` is called once the header has been
    /// accepted, before any data is read (the original prints the file name there), with the source
    /// bit depth if the audio was converted to 16-bit (see above).
    /// Returns `Some` for a FLAC stream that was cut short (see `Short`).
    pub fn process(&mut self, input: Input, mode: i32, an: &mut Analyzer,
                   announce: &mut dyn FnMut(Option<u32>)) -> Result<Option<Short>, Error> {
        let flac_err = |_| Error::Fatal("error: file format is not supported\n");
        let mut flac_file;
        let mut flac_stdin;
        let mut source_bits = 16;
        let mut stream_info = None;
        let end = Rc::new(RefCell::new(FlacEnd::default()));
        let src = match input {
            Input::Path(p) => {
                let mut f = File::open(p).map_err(|_| Error::Open)?;
                // Only regular files are sniffed (and rewound); pipes and devices are read exactly as
                // the original reads them.
                let regular = f.metadata().map(|m| m.is_file()).unwrap_or(false);
                let at = if regular { flac_offset(&mut f) } else { None };
                if let Some(at) = at {
                    f.seek(SeekFrom::Start(at)).map_err(|_| Error::Open)?;
                    flac_file = claxon::FlacReader::new(f).map_err(flac_err)?;
                    let info = flac_file.streaminfo();
                    stream_info = Some(info);
                    source_bits = info.bits_per_sample;
                    let flac = FlacWav { blocks: flac_file.blocks(), bits: info.bits_per_sample, buf: Vec::new(),
                                         pending: Vec::new(), pos: 0, total: info.samples, end: end.clone() };
                    Src::Pcm(Box::new(Cursor::new(wav_header(&info)).chain(flac)))
                } else {
                    if regular && f.seek(SeekFrom::Start(0)).is_err() {
                        return Err(Error::Fatal("error: can't read wave header\n"));
                    }
                    Src::File(f)
                }
            }
            Input::Stdin => {
                let mut stdin = io::stdin();
                let (head, is_flac) = skip_id3_stream(&mut stdin);
                let joined: Box<dyn Read> = Box::new(Cursor::new(head).chain(stdin));
                if is_flac {
                    flac_stdin = claxon::FlacReader::new(joined).map_err(flac_err)?;
                    let info = flac_stdin.streaminfo();
                    stream_info = Some(info);
                    source_bits = info.bits_per_sample;
                    let flac = FlacWav { blocks: flac_stdin.blocks(), bits: info.bits_per_sample, buf: Vec::new(),
                                         pending: Vec::new(), pos: 0, total: info.samples, end: end.clone() };
                    Src::Pcm(Box::new(Cursor::new(wav_header(&info)).chain(flac)))
                } else {
                    Src::Stdin(joined)
                }
            }
        };
        let is_pcm = matches!(src, Src::Pcm(_));
        let mut s = Stream { src, eof: false, err: false };

        // A short header leaves the rest of the original's stack struct uninitialised; zeros here.
        let mut h = [0u8; 0x24];
        s.read_full(&mut h);
        if s.err {
            return Err(Error::Fatal("error: can't read wave header\n"));
        }
        let fmt_size = u32le(&h, 16);
        let channels = u16le(&h, 22) as u32;
        let rate = u32le(&h, 24) as i32;
        if &h[0..4] != b"RIFF" || &h[8..12] != b"WAVE" || &h[12..16] != b"fmt "
            || u32le(&h, 4) < fmt_size || channels == 0 || u16le(&h, 34) != 16
        {
            return Err(Error::Fatal("error: file format is not supported\n"));
        }
        if fmt_size > 0x10 {
            s.skip(fmt_size - 0x10, &mut self.buf);
        }
        // ORIGINAL QUIRKS: chunk sizes are not padded to even, and the data chunk's size is only used
        // for the progress display: samples are read to EOF, trailing chunks included.
        let mut ck = [0u8; 8];
        while s.read_full(&mut ck) == 8 && &ck[0..4] != b"data" {
            s.skip(u32le(&ck, 4), &mut self.buf);
        }
        let ck_size = u32le(&ck, 4);
        let skip = (mode as u32).wrapping_mul(channels).wrapping_mul(0x2000);
        announce(if source_bits == 16 { None } else { Some(source_bits) });

        let mut done: u32 = 0;
        let mut pcm = [0i16; BLOCK];
        while !s.eof {
            let got = s.read_full(&mut self.buf[..]) / 2;
            if got == 0 {
                break;
            }
            done = done.wrapping_add(got as u32 * 2);
            for (i, v) in pcm.iter_mut().enumerate() {
                *v = i16::from_le_bytes([self.buf[2 * i], self.buf[2 * i + 1]]);
            }
            an.block(&pcm, rate, channels);
            if mode != 0 && s.skip(skip, &mut self.buf) == 0 {
                if skip < ck_size.wrapping_sub(done) {
                    done = done.wrapping_add(skip);
                } else {
                    done = ck_size;
                }
            }
            if self.progress {
                let pct = x87::x(100.0)
                    .mul(x87::x(done as f64).div(x87::x(ck_size as f64)))
                    .to_i32();
                eprint!("Data analysis:\t\t[{pct}%]\r");
            }
        }
        // EXTENSION: a damaged FLAC stream is an error (the original never checks for read errors
        // here; a .wav decoded with errors would not exist).
        if is_pcm && s.err {
            let end = end.borrow();
            return Err(match (&end.damage, stream_info) {
                (Some(what), Some(info)) => Error::Damaged(what.clone(), end.decoded as f64 / info.sample_rate as f64),
                _ => Error::Fatal("error: can't read from file\n\n"),
            });
        }
        let end = end.borrow();
        Ok(match stream_info {
            Some(info) if end.short => Some(Short { decoded: end.decoded, expected: info.samples, rate: info.sample_rate }),
            _ => None,
        })
    }
}

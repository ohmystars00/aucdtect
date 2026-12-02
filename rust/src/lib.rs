//! auCDtect 0.8.2 rewrite: the analysis core shared by `aucdtect` (the original's command line) and
//! `aucdtect-scan` (batch scanning).

pub mod analysis;
pub mod classify;
pub mod fht;
pub mod math;
pub mod qr;
pub mod report;
pub mod wav;
pub mod weights;
pub mod x87;

#!/usr/bin/env bash
# gcc -m32 against Debian sarge's glibc 2.3.2 (headers, crt files, libc/libm) extracted in tools/i386-sarge,
# so the C reference uses the same libm the original binary ran with. libgcc comes from tools/sysroot32.
# Output runs via sarge's ld-linux.so.2; it must run outside the Claude Code sandbox (32-bit syscalls blocked).
set -euo pipefail
R=$(cd "$(dirname "$0")/.." && pwd); S="$R/tools/i386-sarge"
G=$(ls -d "$R"/tools/sysroot32/usr/lib/gcc/x86_64-linux-gnu/*/32 | head -1)
exec gcc -m32 -std=gnu89 -fgnu89-inline -fno-stack-protector -fno-pie -no-pie -U_FORTIFY_SOURCE \
  -nostdinc -isystem "$S/usr/include" -isystem "$(gcc -print-file-name=include)" \
  -idirafter /usr/include -idirafter /usr/include/x86_64-linux-gnu \
  -nostdlib -Wl,--hash-style=sysv -Wl,--sysroot="$S" -Wl,--dynamic-linker="$S/lib/ld-linux.so.2" -Wl,-rpath,"$S/lib:$S/usr/lib" \
  "$S/usr/lib/crt1.o" "$S/usr/lib/crti.o" "$G/crtbegin.o" \
  "$@" -L"$S/usr/lib" -L"$S/lib" -lm -lc -L"$G" -lgcc "$G/crtend.o" "$S/usr/lib/crtn.o"

#!/usr/bin/env bash
# gcc -m32 against the extracted sysroot in tools/sysroot32 (no system multilib needed).
# Produced binaries load via the sysroot's ld-linux.so.2; they must run outside the Claude Code sandbox.
set -euo pipefail
R=$(cd "$(dirname "$0")/.." && pwd); S="$R/tools/sysroot32"
G=$(ls -d "$S"/usr/lib/gcc/x86_64-linux-gnu/*/32 | head -1)
exec gcc -m32 -Wl,--sysroot="$S" -B"$S/usr/lib32" -B"$G" -L"$S/usr/lib32" -L"$G" \
  -idirafter "$S/usr/include/x86_64-linux-gnu" -idirafter /usr/include/x86_64-linux-gnu \
  -Wl,--dynamic-linker="$S/usr/lib32/ld-linux.so.2" -Wl,-rpath,"$S/usr/lib32" "$@"

#!/usr/bin/env bash
# Run the original 32-bit auCDtect via an extracted i386 runtime (no system i386 libs needed).
# Usage: AUCD_RT=sarge|modern harness/orig.sh [auCDtect args...]
# Must run outside the Claude Code sandbox: its seccomp filter kills 32-bit syscalls (SIGSYS).
set -euo pipefail
R=$(cd "$(dirname "$0")/.." && pwd)
case "${AUCD_RT:-sarge}" in
  sarge)  L="$R/tools/i386-sarge/lib";                 LP="$L:$R/tools/i386-sarge/usr/lib" ;;
  modern) L="$R/tools/i386-modern/lib/i386-linux-gnu"; LP="$L:$R/tools/i386-modern/usr/lib" ;;
  *) echo "unknown AUCD_RT" >&2; exit 2 ;;
esac
exec "$L/ld-linux.so.2" --library-path "$LP" "$R/original/auCDtect" "$@"

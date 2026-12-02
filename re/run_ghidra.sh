#!/usr/bin/env bash
# Re-run Ghidra auto-analysis on the original binary and export decompiled C + function index to re/out/.
set -euo pipefail
. "$(dirname "$0")/env.sh"
mkdir -p "$R/re/ghidra_proj" "$R/re/out"
"$GHIDRA/support/analyzeHeadless" "$R/re/ghidra_proj" aucdtect \
  -import "$R/original/auCDtect" -overwrite \
  -scriptPath "$R/re/scripts" -postScript ExportDecomp.java "$R/re/out" > "$R/re/out/headless.log" 2>&1
grep -E 'REPORT|ERROR' "$R/re/out/headless.log"

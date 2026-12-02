#!/bin/sh
# Run cargo from the project-local Rust toolchain in tools/rust (no PATH or shell-config changes).
ROOT=$(cd "$(dirname "$0")/.." && pwd)
export RUSTUP_HOME="$ROOT/tools/rust/rustup" CARGO_HOME="$ROOT/tools/rust/cargo"
exec "$CARGO_HOME/bin/cargo" "$@"

# Source before running Ghidra: keeps all Ghidra state inside the project (sandbox can't write ~/.config).
R=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
export JAVA_HOME="$R/tools/jdk-25.0.5+8" PATH="$R/tools/jdk-25.0.5+8/bin:$PATH"
export XDG_CONFIG_HOME="$R/tools/.config" XDG_CACHE_HOME="$R/tools/.cache"
export GHIDRA="$R/tools/ghidra_12.2_PUBLIC"

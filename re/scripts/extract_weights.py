"""Extract the constant stores (model weights / lookup tables) from the original binary's machine code.

The classifier (0804cb18) and the two lookup functions (08054e44, 08058cac) switch on an int arg
(cases 0, 1, 2, default) and each case is a straight-line run of `movl $imm32, ...` stores.
This replays each case with a tiny symbolic x86 interpreter and records every store as
(base, offset, value). Any instruction outside the modelled set aborts, so nothing is skipped silently.

Usage: python3 -I re/scripts/extract_weights.py original/auCDtect > re/out/weights.json
Bases are named by the %ebp slot holding the pointer ("ptr-0x3e0") or "stack" for frame stores.
"""
import json, re, subprocess, sys

# function -> {case: (start, end)} ; end = address of the shared jmp target after the case
FUNCS = {
    "classifier_0804cb18": {"0": (0x804cbd4, 0x804ebe8), "1": (0x804ebf0, 0x8050c04),
                            "2": (0x8050c0c, 0x8052c20), "default": (0x8052c28, 0x8054c3c)},
    "table_08054e44": {"0": (0x8054e9c, 0x8055dfa), "1": (0x8055e00, 0x8056d5e),
                       "2": (0x8056d64, 0x8057cc2), "default": (0x8057cc8, 0x8058c26)},
    "table_08058cac": {"0": (0x8058d04, 0x8059c62), "1": (0x8059c68, 0x805abc6),
                       "2": (0x805abcc, 0x805bb2a), "default": (0x805bb30, 0x805ca8e)},
}

INS = re.compile(r"^\s*([0-9a-f]+):\s+(\S+)\s*(.*)$")
EBP = re.compile(r"^(-?0x[0-9a-f]+)\(%ebp\)$")
MEM = re.compile(r"^(-?0x[0-9a-f]+)?\((%e[a-z]{2})\)$")


def num(s):
    return int(s, 16) if s else 0


def disasm(binary, start, end):
    out = subprocess.run(["objdump", "-d", "--no-show-raw-insn", f"--start-address={start:#x}",
                          f"--stop-address={end:#x}", binary], capture_output=True, text=True, check=True).stdout
    for line in out.splitlines():
        m = INS.match(line)
        if m:
            yield int(m.group(1), 16), m.group(2), m.group(3).split("<")[0].strip()


def replay(binary, start, end):
    regs = {}  # reg -> (base name, addend) | ("int", value)
    stores = {}
    for addr, op, args in disasm(binary, start, end):
        a = [x.strip() for x in args.split(",")] if args else []
        if op == "movl" and a[0].startswith("$"):
            imm = num(a[0][1:]) & 0xFFFFFFFF
            if (m := EBP.match(a[1])):
                key = ("stack", num(m.group(1)))
            elif (m := MEM.match(a[1])) and a[1] != "":
                base, add = regs[m.group(2)]
                key = (base, add + num(m.group(1)))
            else:
                raise SystemExit(f"{addr:#x}: unhandled store target {a[1]}")
            stores[key] = imm
        elif op == "mov" and len(a) == 2 and EBP.match(a[0]) and a[1].startswith("%"):
            regs[a[1]] = (f"ptr{a[0].split('(')[0]}", 0)
        elif op == "add" and a[0].startswith("$") and a[1] in regs:
            b, add = regs[a[1]]
            regs[a[1]] = (b, add + num(a[0][1:]))
        elif op in ("nop", "lea") and (op == "nop" or a == ["0x0(%esi)", "%esi"] or a == ["0x0(%esi,%eiz,1)", "%esi"]):
            pass
        elif op == "mov" and a == ["%esi", "%esi"]:
            pass
        else:
            raise SystemExit(f"{addr:#x}: unhandled instruction {op} {args}")
    return stores


def main():
    binary = sys.argv[1]
    result = {}
    for fn, cases in FUNCS.items():
        result[fn] = {}
        for case, (s, e) in cases.items():
            st = replay(binary, s, e)
            by_base = {}
            for (base, off), v in sorted(st.items(), key=lambda kv: (kv[0][0], kv[0][1])):
                by_base.setdefault(base, []).append([off, v])
            result[fn][case] = by_base
            print(f"{fn} case {case}: {len(st)} stores, bases {sorted(by_base)}", file=sys.stderr)
    json.dump(result, sys.stdout, indent=0)


if __name__ == "__main__":
    main()

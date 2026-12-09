"""Map DLL addresses in a hook log (FAULT lines) to reconstruction symbols via build/hook/dinput8.map.

    python tools/hook_map.py [runtime/GP4/gp4hook.log]
"""
import bisect
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
m = (ROOT / "build" / "hook" / "dinput8.map").read_text(errors="replace").splitlines()
pref = int(re.search(r"Preferred load address is ([0-9a-fA-F]+)", "\n".join(m[:20])).group(1), 16)
syms = sorted((int(x.group(2), 16), x.group(1)) for l in m
              for x in [re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})", l)] if x)
keys = [s[0] for s in syms]
log = Path(sys.argv[1] if len(sys.argv) > 1 else ROOT / "runtime" / "GP4" / "gp4hook.log").read_text(errors="replace")
lo, hi = (int(x, 16) for x in re.search(r"fault log: on \(dll ([0-9a-f]+)-([0-9a-f]+)", log).groups())
seen = []
for line in log.splitlines():
    if line.startswith("FAULT"):
        for v in re.findall(r"\b([0-9a-f]{8})\b", line):
            v = int(v, 16)
            if lo <= v < hi and v not in seen:
                seen.append(v)
for v in seen:
    va = v - lo + pref
    i = bisect.bisect_right(keys, va) - 1
    print(f"{v:08x} {syms[i][1]}+{va - syms[i][0]:#x}")

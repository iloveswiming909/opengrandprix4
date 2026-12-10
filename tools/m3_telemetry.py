"""Lead helper for M3: the hooks-off vs hooks-on AI-race telemetry diff.

    python tools/m3_telemetry.py watch [--cars 22] [--all-confirmed]   # [watch] <- CarDynamicData
    python tools/m3_telemetry.py keep off|on                           # copy telemetry.csv aside
    python tools/m3_telemetry.py diff [A.csv B.csv]                     # first differing sim step

watch: rewrites the [watch] section of runtime/GP4/gp4hook.ini (the runtime copy, never the
install) with the sim clocks and, for every car of the static CarDynamicData array at 0x0066fef0
(stride 0x41c), the fields of include/gp4/types/CarDynamicData.h: a default set (position,
angles, speeds, steering, rpm, segment, fuel, lap time, damage) or every confirmed scalar field.
The [telemetry] tap at Sim_Step 0x004362cd samples one row per step.

keep: copies runtime/GP4/telemetry.csv to build/m3/telemetry-<off|on>.csv after a run.

diff: aligns the two logs on the `step` watch (the sim's own step counter, so wall-clock jitter
and the hooks' speed do not matter), compares every watch column per step and prints the first
step where any differs, the columns that differ there, and how many steps differ in all. Exit 0
for an empty diff, 1 for a divergence (then: tools/hook_bisect.py, with "diverged" as the bad
result). The columns tick/ms/qpc_us/tid/mark are run bookkeeping and are not compared.
"""
import argparse
import csv
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
from gp4re.paths import main_root   # noqa: E402

RT = main_root() / "runtime" / "GP4"
INI = RT / "gp4hook.ini"
HEADER = ROOT / "include" / "gp4" / "types" / "CarDynamicData.h"
OUT = main_root() / "build" / "m3"
CARS, STRIDE = 0x0066FEF0, 0x41C
CLOCKS = ["clock=i32@0x66d814", "step=i32@0x63b830", "stepper=i32@0x7ad8b8", "dtms=i32@0x679b10",
          "dtfrac=u16@0x679b54", "cwnorm=u16@0x6f29a6"]
DEFAULT = ["posX", "posY", "posZ", "angleZ", "angleX", "angleY", "speedAngleZ", "steer", "speed",
           "speedX", "speedY", "engineRPM", "segNr", "segNrDist_0x066", "fuelLaps", "timeLast",
           "missingCarParts", "ccSpeed"]
TYPES = {"int32_t": "i32", "uint32_t": "u32", "int16_t": "i16", "uint16_t": "u16", "int8_t": "i8",
         "uint8_t": "u8", "float": "f32", "double": "f64"}
FIELD = re.compile(r"^\s+(\w+)\s+(\w+);\s*//\s*0x([0-9a-f]+)\s+(\w+)")
BOOKKEEPING = {"tick", "ms", "qpc_us", "tid", "mark"}


def fields(all_confirmed: bool) -> list[tuple[str, str, int]]:
    out = []
    for line in HEADER.read_text().splitlines():
        m = FIELD.match(line)
        if not m or m.group(1) not in TYPES:
            continue
        typ, name, off, status = m.group(1), m.group(2), int(m.group(3), 16), m.group(4)
        if (all_confirmed and status == "confirmed") or (not all_confirmed and name in DEFAULT):
            out.append((name, TYPES[typ], off))
    return out


def cmd_watch(a) -> None:
    lines = list(CLOCKS)
    fl = fields(a.all_confirmed)
    for car in range(a.cars):
        base = CARS + car * STRIDE
        lines += [f"c{car:02d}_{n}={t}@0x{base + off:x}" for n, t, off in fl]
    text = INI.read_text()
    body = "\n".join(["; M3 (tools/m3_telemetry.py watch): sim clocks + CarDynamicData of "
                      f"{a.cars} cars at 0x{CARS:08x} stride 0x{STRIDE:x}, {len(fl)} fields each"] + lines)
    new, n = re.subn(r"(?ms)^\[watch\]\n.*?(?=^\[|\Z)", "[watch]\n" + body + "\n\n", text)
    if not n:
        new = text.rstrip() + "\n\n[watch]\n" + body + "\n"
    INI.write_text(new)
    print(f"{INI}: {len(lines)} watches ({len(fl)} fields x {a.cars} cars + {len(CLOCKS)} clocks)")


def cmd_keep(a) -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    dst = OUT / f"telemetry-{a.which}.csv"
    shutil.copy2(RT / "telemetry.csv", dst)
    print(dst)


def load(path: Path) -> tuple[list[str], dict[int, list[str]]]:
    with path.open(newline="") as fh:
        r = csv.reader(fh)
        head = next(r)
        k = head.index("step")
        rows: dict[int, list[str]] = {}
        for row in r:
            if len(row) != len(head) or not row[k]:
                continue
            rows.setdefault(int(row[k]), row)      # the first sample of each sim step
    return head, rows


def diff(pa: Path, pb: Path) -> int:
    ha, ra = load(pa)
    hb, rb = load(pb)
    if ha != hb:
        print("the two logs watch different columns: rerun with the same [watch] section")
        return 2
    cols = [i for i, h in enumerate(ha) if h not in BOOKKEEPING]
    common = sorted(set(ra) & set(rb))
    print(f"A {pa.name}: {len(ra)} steps; B {pb.name}: {len(rb)} steps; {len(common)} in both "
          f"(steps {common[0] if common else '-'}..{common[-1] if common else '-'})")
    bad = [s for s in common if any(ra[s][i] != rb[s][i] for i in cols)]
    if not bad:
        print("empty diff: every watched value equal on every common step")
        return 0
    s = bad[0]
    diffs = [(ha[i], ra[s][i], rb[s][i]) for i in cols if ra[s][i] != rb[s][i]]
    print(f"first divergence at step {s} (A tick {ra[s][0]}, B tick {rb[s][0]}); {len(bad)} of "
          f"{len(common)} common steps differ")
    for name, x, y in diffs[:40]:
        print(f"  {name}: {x} vs {y}")
    if len(diffs) > 40:
        print(f"  ... {len(diffs) - 40} more columns")
    return 1


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("watch")
    s.add_argument("--cars", type=int, default=22)
    s.add_argument("--all-confirmed", action="store_true")
    s.set_defaults(fn=cmd_watch)
    s = sub.add_parser("keep")
    s.add_argument("which", choices=["off", "on"])
    s.set_defaults(fn=cmd_keep)
    s = sub.add_parser("diff")
    s.add_argument("a", nargs="?", default=str(OUT / "telemetry-off.csv"))
    s.add_argument("b", nargs="?", default=str(OUT / "telemetry-on.csv"))
    s.set_defaults(fn=lambda a: sys.exit(diff(Path(a.a), Path(a.b))))
    a = ap.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()

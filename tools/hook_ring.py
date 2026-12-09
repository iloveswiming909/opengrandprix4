"""Read the hook's flight recorder (runtime/GP4/gp4hook.ring, [trace] ring=1): the last hooked
function entries before the game stopped, newest last, with the ledger state and region.

    python tools/hook_ring.py [--last 60] [--tid N]
"""
import argparse
import sqlite3
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--last", type=int, default=60)
    ap.add_argument("--tid", type=int)
    ap.add_argument("--ring", default=str(ROOT / "runtime" / "GP4" / "gp4hook.ring"))
    a = ap.parse_args()
    data = Path(a.ring).read_bytes()
    magic, count, cap, pid = struct.unpack_from("<4I", data)
    if magic != 0x474E4952:
        raise SystemExit("not a gp4hook ring")
    n = min(count, cap)
    entries = [struct.unpack_from("<4I", data, 16 + 16 * (k % cap)) for k in range(count - n, count)]
    if a.tid:
        entries = [e for e in entries if e[3] == a.tid]
    con = sqlite3.connect(ROOT / "state" / "gp4re.sqlite")
    print(f"pid {pid}: {count} hook entries recorded, showing the last {min(a.last, len(entries))}")
    for k, (addr, esp, ret, tid) in enumerate(entries[-a.last:]):
        row = con.execute("SELECT f.region, l.state FROM functions f JOIN ledger l USING(addr) WHERE addr=?",
                          (addr,)).fetchone() or ("?", "?")
        print(f"{addr:#010x} from {ret:#010x} esp={esp:#010x} tid={tid} {row[0][:2]} {row[1]}")


if __name__ == "__main__":
    main()

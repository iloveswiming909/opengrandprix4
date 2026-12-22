"""Lead helper: resumable regress, one JSON line per function, with optional memory logging.

    python tools/regress_batch.py --jobs 2 --maxtasks 1 \
        --first 0x00408478 0x004084e4 ... --above 0x0044d280 [--limit 50] [--rss build/regress-win/rss.csv]

Runs `gp4re.verify.regress` (one whole-set build, then the gates in a process pool) over: the
addresses after --first, in that order, then every accepted / accepted-runtime function above
--above (or all of them with --all, the nightly run), ascending. --changed keeps only functions
whose dependency fingerprint (gp4re.verify.dep_fingerprint) changed since their last regress;
every verdict's fingerprint is recorded in the regress_fp table (not ledger state). Addresses already in --out (default build/regress-win/results.jsonl) are
skipped, so a stopped run resumes where it was. Each result is appended as it arrives, with the
ledger state. Regress never changes the ledger.

--rss writes, after every function, the resident memory (MB) of the parent and of each worker
process, and each worker's peak so far (psutil; peak is Windows-only). --maxtasks replaces a worker after that many functions (see docs/HANDOFF.md,
"Regress memory").
--oldest-first runs never-checked functions first, then those whose last regress is longest ago; with
--max-hours N (stop N hours after the start; what is left keeps its old record) successive nights work
through the whole set.
"""
import argparse
import csv
import json
import os
import shutil
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from gp4re import db as dbm, verify   # noqa: E402


def done_addrs(out: Path) -> set[int]:
    if not out.exists():
        return set()
    return {int(json.loads(line)["addr"], 16) for line in out.open() if line.strip()}


def oldest_first(con, addrs: list[int]) -> list[int]:
    """Never-checked functions first, then by the time of the last regress, oldest first."""
    ts = dict(con.execute("SELECT addr, ts FROM regress_fp"))
    return sorted(addrs, key=lambda a: (ts.get(a) or 0, a))


def until(results, stop_at: float | None, clock=time.time):
    """Pass results on until stop_at, then close the source (its worker pool ends with it)."""
    try:
        for r in results:
            yield r
            if stop_at is not None and clock() >= stop_at:
                return
    finally:
        results.close()


def main() -> None:
    started = time.time()
    ap = argparse.ArgumentParser()
    ap.add_argument("--first", nargs="*", default=[], help="addresses to run first, in order")
    ap.add_argument("--above", help="then every accepted function above this address")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--maxtasks", type=int, default=None, help="functions per worker process before it is replaced")
    ap.add_argument("--limit", type=int, default=None, help="stop after this many functions")
    ap.add_argument("--cases", type=int, default=None)
    ap.add_argument("--out", default=str(ROOT / "build" / "regress-win" / "results.jsonl"))
    ap.add_argument("--rss", help="CSV of resident memory per function")
    ap.add_argument("--changed", action="store_true",
                    help="keep only functions whose dependency fingerprint changed since their last regress")
    ap.add_argument("--all", action="store_true", help="every accepted function, ascending (the nightly run)")
    ap.add_argument("--oldest-first", action="store_true", help="longest since the last regress first (after --first)")
    ap.add_argument("--max-hours", type=float, help="stop this many hours after the start")
    a = ap.parse_args()

    con = dbm.connect()
    acc = {r[0]: r[1] for r in con.execute(
        "SELECT addr, state FROM ledger WHERE state IN ('accepted','accepted-runtime')")}
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    skip = done_addrs(out)
    first = [int(x, 16) for x in a.first]
    order = [x for x in first if x in acc]
    if a.all:
        a.above = a.above or "0x0"
    if a.above:
        lo = int(a.above, 16)
        order += sorted(x for x in acc if x > lo and x not in set(first))
    todo = [x for x in dict.fromkeys(order) if x not in skip]
    changed, fps = verify.regress_changed(con, todo)
    if a.changed:
        keep = set(changed)
        print(f"--changed: {len(keep)} of {len(todo)} changed since their last regress", flush=True)
        todo = [x for x in todo if x in keep]
    if a.oldest_first:
        head = set(first)
        todo = [x for x in todo if x in head] + oldest_first(con, [x for x in todo if x not in head])
    if a.limit:
        todo = todo[:a.limit]
    print(f"{len(todo)} to run ({len(skip)} already in {out.name}; "
          f"{sum(x not in acc for x in first)} of --first not accepted)", flush=True)

    proc = rss_fh = rss_w = None
    if a.rss:
        import psutil
        proc = psutil.Process()
        rss_fh = open(a.rss, "a", newline="")
        rss_w = csv.writer(rss_fh)
        rss_w.writerow(["n", "addr", "t", "parent_mb", "workers_mb", "workers_peak_mb", "worker_pids"])

    first_set = set(first)
    t0, n = time.time(), 0
    with out.open("a") as fh:
        for addr, res in until(verify.regress(todo, a.cases, a.jobs, maxtasks=a.maxtasks,
                                              chunksize=1 if a.maxtasks else 4),
                               started + a.max_hours * 3600 if a.max_hours else None):
            n += 1
            res["set"] = "first" if addr in first_set else "above"
            res["state"] = acc.get(addr)
            res["dep_fp"] = fps.get(addr, "")
            verify.record_regress(con, addr, fps.get(addr, ""), res["overall"])
            fh.write(json.dumps(res) + "\n")
            fh.flush()
            if rss_w:
                kids = [k for k in proc.children(recursive=True) if k.name().lower().startswith("python")]
                mem = []
                for k in kids:
                    try:
                        mi = k.memory_info()   # peak_wset: Windows' peak working set of the process
                        mem.append((k.pid, mi.rss >> 20, getattr(mi, "peak_wset", 0) >> 20))
                    except Exception:   # a worker that just exited
                        pass
                rss_w.writerow([n, res["addr"], round(time.time() - t0, 1), proc.memory_info().rss >> 20,
                                " ".join(str(m[1]) for m in mem), " ".join(str(m[2]) for m in mem),
                                " ".join(str(m[0]) for m in mem)])
                rss_fh.flush()
            if n % 50 == 0:
                print(f"{n}/{len(todo)} {time.time() - t0:.0f}s", flush=True)
    if n < len(todo):          # verify.regress removes its build only when it ran to the end
        for d in (verify.build_dir() / "regress").glob(f"{os.getpid()}-*"):
            shutil.rmtree(d, ignore_errors=True)
        print(f"stopped at the {a.max_hours:g} h limit: {len(todo) - n} left for the next run", flush=True)
    print(f"done {n} in {time.time() - t0:.0f}s", flush=True)


if __name__ == "__main__":
    main()

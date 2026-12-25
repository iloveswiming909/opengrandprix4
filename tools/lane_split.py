"""Share the queue with a second machine (docs/VM.md) without a second ledger authority.

The PC's ledger stays the only one that counts. The other machine works on a copy in which every function that is
not its own is claimed by `pc`; its accepts come back as candidates that the PC verifies again before `src/` changes.

On the PC:
    python tools/lane_split.py reserve --until 2027-01-04T00:00      # claim a batch for vm1
    python tools/lane_split.py snapshot build/vm/gp4re.sqlite        # the ledger copy the other machine starts from
    python tools/lane_split.py pull [--host ogp4-worker]             # fetch its results over ssh, then adopt them
    python tools/lane_split.py adopt build/vm/results.json           # verify and accept fetched results
    python tools/lane_split.py status
    python tools/lane_split.py release                               # give the PC everything not finished
On the other machine:
    python tools/lane_split.py results build/vm/results.json

It always works on the main checkout, also when run from a linked worktree. `reserve` leaves out
the functions with captured or derived entry states, which the gates replay: the captures (10 GB) stay on the PC.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import sqlite3
import subprocess
import sys
import time
from datetime import datetime
from pathlib import Path


def main_checkout() -> Path:
    """The main checkout, also when this file is run from a linked worktree: the ledger, the captures `reserve` asks
    about and the src/ that accepts go into are there."""
    here = Path(__file__).resolve().parent.parent
    r = subprocess.run(["git", "rev-parse", "--path-format=absolute", "--git-common-dir"], cwd=here, capture_output=True, text=True)
    common = Path(r.stdout.strip()) if r.returncode == 0 else here / ".git"
    return common.parent.resolve() if common.name == ".git" else here


ROOT = main_checkout()
sys.path.insert(0, str(ROOT))

from gp4re import capture, db as dbm, work   # noqa: E402

PC = "pc"
FAR = 400 * 86400
SPLIT_KEY = "lane_split"      # meta row of a copy: which machine it is for and when it was made
WORKER = re.compile(r"[a-z]{2}\d+$")


def held(con, owner: str) -> list[int]:
    return [r[0] for r in con.execute("SELECT addr FROM ledger WHERE state='claimed' AND owner=? ORDER BY addr", (owner,))]


def reserve(con, owner: str, until: float, limit: int | None = None, leave_every: int | None = None) -> list[int]:
    """Claim for `owner`, until `until`, the open functions without real entry states: the gates give those the same
    inputs on both machines. `leave_every` N leaves each Nth of them, over all sizes, to the PC."""
    states = capture.states_by_function(ROOT)
    ranked, now = work._claim_ranked(con, goal="")
    free = [r for r in ranked if r["addr"] not in states]
    if leave_every:
        by_size = sorted(free, key=lambda r: (r["size"], r["addr"]))
        kept = {r["addr"] for r in by_size[leave_every - 1::leave_every]}
        free = [r for r in free if r["addr"] not in kept]
    got = []
    with dbm.tx(con):
        for a in (r["addr"] for r in free):
            if limit is not None and len(got) >= limit:
                break
            if not work._claimable(con.execute("SELECT state, owner, lease_until FROM ledger WHERE addr=?", (a,)).fetchone(), now):
                continue
            con.execute("UPDATE ledger SET state='claimed', owner=?, lease_until=?, updated=? WHERE addr=?",
                        (owner, until, now, a))
            dbm.log_event(con, a, owner, "claim", {"lane_split": True})
            got.append(a)
    return got


def snapshot(con, owner: str, out: Path) -> int:
    """A copy of the ledger for `owner`: its functions are open, every other open one is claimed by the PC."""
    out.parent.mkdir(parents=True, exist_ok=True)
    out.unlink(missing_ok=True)
    copy = sqlite3.connect(out)
    try:
        con.backup(copy)
        now = time.time()
        copy.execute("UPDATE ledger SET owner=?, lease_until=? WHERE state='todo' OR (state='claimed' AND owner IS NOT ?)",
                     (PC, now + FAR, owner))
        copy.execute("UPDATE ledger SET state='claimed' WHERE state='todo'")
        n = copy.execute("UPDATE ledger SET state='todo', owner=NULL, lease_until=NULL WHERE state='claimed' AND owner=?",
                         (owner,)).rowcount
        copy.execute("INSERT OR REPLACE INTO meta VALUES(?,?)", (SPLIT_KEY, json.dumps({"owner": owner, "ts": now})))
        copy.commit()
        copy.execute("PRAGMA journal_mode=DELETE")
        return n
    finally:
        copy.close()


def results(con, root: Path) -> dict:
    """What a machine's workers did since its copy was made."""
    split = json.loads(con.execute("SELECT value FROM meta WHERE key=?", (SPLIT_KEY,)).fetchone()[0])
    done = []
    for r in con.execute("SELECT addr, state, owner, src, why, needs FROM ledger WHERE updated > ? AND state IN "
                         "('accepted','accepted-runtime','deferred') ORDER BY updated", (split["ts"],)):
        d = {"addr": f"0x{r[0]:08x}", "state": r[1], "agent": r[2], "why": r[4], "needs": r[5]}
        if r[1] != dbm.DEFERRED:
            d["source"] = (root / r[3]).read_text(encoding="utf-8")
        else:
            d["tries"] = []
            for t in con.execute("SELECT agent, ts, file, src_sha, code_sha, verdict, summary FROM attempts WHERE addr=? "
                                 "AND ts > ? ORDER BY id", (r[0], split["ts"])):
                f = root / t[2]
                d["tries"].append(dict(zip(("agent", "ts", "file", "src_sha", "code_sha", "verdict", "summary"), t),
                                       text=f.read_text(encoding="utf-8", errors="replace") if f.is_file() else None))
        done.append(d)
    names = [dict(zip(("addr", "name", "kind", "type", "agent", "evidence"), r)) for r in con.execute(
        "SELECT addr, name, kind, type, source, evidence FROM names WHERE ts > ? AND conf='provisional' UNION ALL "
        "SELECT addr, name, 'func', type, agent, evidence FROM names_proposed WHERE ts > ?", (split["ts"], split["ts"]))]
    return {"owner": split["owner"], "done": done, "names": names}


def verify_and_accept(root: Path, addr: str, agent: str) -> tuple[bool, str]:
    """`work try --accept` as a worker runs it: every gate again, on this machine."""
    py = root / ".venv" / "Scripts" / "python.exe"
    r = subprocess.run([str(py if py.exists() else sys.executable), "-m", "gp4re", "work", "try", addr,
                        f"build/scratch/{addr[2:]}/cand.cpp", "--cap", "99", "--accept"], cwd=root,
                       env=dict(os.environ, GP4RE_AGENT=agent), capture_output=True, text=True, encoding="utf-8",
                       errors="replace")
    return f"ACCEPTED {addr}" in r.stdout and "NOT ACCEPTED" not in r.stdout, (r.stdout + r.stderr).strip()


def adopt(con, root: Path, res: dict, check=verify_and_accept, stop=lambda: False) -> dict:
    """Bring a machine's results into this ledger. Only functions still claimed for it are touched, so the same
    results can be adopted again. An accept that fails here goes back to the queue, not to src/."""
    owner, out = res["owner"], {"accepted": [], "deferred": [], "failed": [], "skipped": 0}
    mine = set(held(con, owner))
    for d in res["done"]:
        addr, a = d["addr"], int(d["addr"], 16)
        if a not in mine:
            out["skipped"] += 1
            continue
        if stop():
            out["stopped"] = True
            break
        agent = f"{owner}-{d['agent']}"
        folder = root / "build" / "scratch" / addr[2:]
        folder.mkdir(parents=True, exist_ok=True)
        if d["state"] != dbm.DEFERRED:
            (folder / "cand.cpp").write_text(d["source"], encoding="utf-8", newline="\n")
            ok, text = check(root, addr, agent)
            if ok:
                out["accepted"].append(addr)
            else:
                work.release(con, a, owner, f"{agent}: accepted on {owner}, not here")
                out["failed"].append({"addr": addr, "output": text[-600:]})
            print(f"{addr} {'ACCEPTED' if ok else 'FAILED HERE, back in the queue'}", flush=True)
            continue
        with dbm.tx(con):
            for t in d.get("tries", []):
                f = folder / f"{owner}-{Path(t['file']).name}"
                if t["text"] is not None:
                    f.write_text(t["text"], encoding="utf-8", newline="\n")
                con.execute("INSERT INTO attempts(addr, agent, ts, file, src_sha, code_sha, verdict, summary) "
                            "VALUES(?,?,?,?,?,?,?,?)", (a, f"{owner}-{t['agent']}", t["ts"], f.relative_to(root).as_posix(),
                                                        t["src_sha"], t["code_sha"], t["verdict"], t["summary"]))
        work.defer(con, a, agent, d["why"] or "", d["needs"])
        out["deferred"].append(addr)
    if not out.get("stopped"):
        for n in res.get("names", []):
            if WORKER.match(n["agent"] or ""):
                seen = con.execute("SELECT 1 FROM names_proposed WHERE addr=? AND name=?", (n["addr"], n["name"])).fetchone()
                if not seen:
                    work.name(con, n["addr"], n["name"], n["type"], f"{owner}-{n['agent']}", n["evidence"], n["kind"])
    return out


def pull(host: str, folder: str, out: Path) -> None:
    """Have the other machine write its results, and copy them here."""
    out.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(["ssh", host, f"cd {folder}; .venv/Scripts/python.exe tools/lane_split.py results build/vm/results.json"],
                   check=True)
    subprocess.run(["scp", "-q", f"{host}:{folder}/build/vm/results.json", str(out)], check=True)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("action", choices=("reserve", "snapshot", "results", "adopt", "pull", "status", "release"))
    ap.add_argument("file", nargs="?")
    ap.add_argument("--owner", default="vm1")
    ap.add_argument("--until", type=lambda x: datetime.fromisoformat(x).astimezone().timestamp(),
                    help="reserve: local time after which unfinished functions go back to the PC's queue by themselves")
    ap.add_argument("--limit", type=int)
    ap.add_argument("--leave-every", type=int, help="reserve: leave each Nth function, over all sizes, to the PC (2 or more)")
    ap.add_argument("--host", default="ogp4-worker", help="pull: ssh host")
    ap.add_argument("--folder", default="C:/ogp4", help="pull: the repository on that host")
    a = ap.parse_args(argv)
    con = dbm.connect()
    copy = con.execute("SELECT 1 FROM meta WHERE key=?", (SPLIT_KEY,)).fetchone() is not None
    if copy != (a.action == "results") and a.action != "status":
        print(f"refused: `{a.action}` is for the {'PC' if copy else 'other machine'}, not this ledger")
        return 2
    default = ROOT / "build" / "vm" / ("gp4re.sqlite" if a.action == "snapshot" else "results.json")
    path = Path(a.file) if a.file else default
    if a.action == "reserve":
        if not a.until or a.until <= time.time():
            print("refused: reserve needs --until, a time still to come")
            return 2
        if a.leave_every is not None and a.leave_every < 2:
            print("refused: --leave-every needs 2 or more")
            return 2
        got = reserve(con, a.owner, a.until, a.limit, a.leave_every)
        print(json.dumps({"reserved": len(got), "held": len(held(con, a.owner))}))
    elif a.action == "snapshot":
        print(json.dumps({"open_for": a.owner, "functions": snapshot(con, a.owner, path), "file": str(path)}))
    elif a.action == "results":
        res = results(con, ROOT)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(json.dumps(res), encoding="utf-8")
        print(json.dumps({"done": len(res["done"]), "names": len(res["names"]), "file": str(path)}))
    elif a.action in ("adopt", "pull"):
        if a.action == "pull":
            pull(a.host, a.folder, path)
        res = json.loads(path.read_text(encoding="utf-8"))
        # another session pauses lane B with these while src/ must not change
        stop = lambda: any((ROOT / m).exists() for m in ("state/INGAME", "build/nightly/RUNNING"))  # noqa: E731
        out = adopt(con, ROOT, res, stop=stop)
        print(json.dumps({**out, "accepted": len(out["accepted"]), "deferred": len(out["deferred"])}, indent=1))
        if out.get("stopped"):
            print("stopped at state/INGAME or build/nightly/RUNNING: run `adopt` again when it is gone")
    elif a.action == "release":
        left = held(con, a.owner)
        for x in left:
            work.release(con, x, a.owner, "lane_split release")
        print(json.dumps({"released": len(left)}))
    else:
        rows = con.execute("SELECT state, COUNT(*) FROM ledger WHERE state IN ('todo','claimed','deferred') GROUP BY 1").fetchall()
        print(json.dumps({"copy": copy, "held_for_" + a.owner: len(held(con, a.owner)), **{r[0]: r[1] for r in rows}}))
    return 0


if __name__ == "__main__":
    sys.exit(main())

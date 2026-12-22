"""Lane B pool lease: which worker pool (Devin SWE, OpenCode, or Vibe) runs the lane B workers.

    .venv\\Scripts\\python.exe tools/laneb_pool.py              # who holds lane B, which pools are out
    .venv\\Scripts\\python.exe tools/laneb_pool.py --clear vibe   # forget a pool's exhaustion mark

Why: Devin's free SWE pool has a hidden rate limit (lockouts of 2 to 20 hours),
and OpenCode and Vibe can also run lane B from their own accounts. Only one pool may spend its usage at a time, and when the one
in use runs out, the other takes over. Every `tools/laneb_driver.py` process, whatever its --backend, goes
through this lease before it launches a worker, so a Devin driver and an OpenCode driver started side by side
cannot both fill lane B.

The lease is one JSON file, `state/laneb-pool.json` (untracked, like the ledger), changed only under
`state/laneb-pool.lock` (created with O_EXCL; a lock older than LOCK_STALE_S is a crashed writer's and is
broken). It holds:

- `holder`: {backend, driver, since, heartbeat}. The holder's driver heartbeats every poll. A heartbeat older
  than HEARTBEAT_STALE_S means that driver is dead, and anyone may take lane B.
- `exhausted`: {backend: {until, why, at}}. A pool that hit its rate limit (or its soft token budget) is out
  until `until`. Marking the holder's pool exhausted drops the holder at once, so the other pool's driver
  takes over on its next poll. Expired marks are dropped on read.
- `standby`: {driver: {backend, heartbeat}}: drivers waiting for lane B. A driver asks `standby_for` before
  it gives up its pool for a soft reason (the token budget), so it never pauses lane B for nobody.
- `models`: {model: {until, why}}. OpenCode's free models have limits of their own: a model that hit one is out
  until `until`, and the pool is exhausted only when every model in use is out.
- `log`: the last LOG_KEEP takeovers, handovers and marks, for `--status`.

Rules (`try_acquire`): a pool that is exhausted is never acquired. Lane B is free when nobody holds it, the
holder is stale, the holder's pool is exhausted, or the holder is this same driver (an `--backend auto`
driver switching pools). Otherwise the caller stands by.
"""
from __future__ import annotations

import argparse
import json
import os
import socket
import sys
import time
from contextlib import contextmanager
from pathlib import Path

BACKENDS = ("devin", "opencode", "vibe")
HEARTBEAT_STALE_S = 300   # a holder silent this long is dead (the driver polls every 20 s)
LOCK_STALE_S = 30         # a lock file older than this belongs to a crashed writer
LOCK_WAIT_S = 15
LOG_KEEP = 50


def driver_id() -> str:
    return f"{socket.gethostname()}:{os.getpid()}"


class LeaseBusy(RuntimeError):
    pass


class Pool:
    def __init__(self, root: Path, me: str | None = None):
        self.root = Path(root)
        self.path = self.root / "state" / "laneb-pool.json"
        self.lock = self.root / "state" / "laneb-pool.lock"
        self.me = me or driver_id()

    # ---------------------------------------------------------------- file
    @contextmanager
    def _locked(self):
        self.path.parent.mkdir(parents=True, exist_ok=True)
        deadline = time.time() + LOCK_WAIT_S
        while True:
            try:
                fd = os.open(self.lock, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
                os.write(fd, self.me.encode())
                os.close(fd)
                break
            except FileExistsError:
                try:
                    if time.time() - self.lock.stat().st_mtime > LOCK_STALE_S:
                        self.lock.unlink(missing_ok=True)
                        continue
                except OSError:
                    continue
                if time.time() > deadline:
                    raise LeaseBusy(f"{self.lock} held for over {LOCK_WAIT_S}s")
                time.sleep(0.05)
        try:
            yield
        finally:
            self.lock.unlink(missing_ok=True)

    def _load(self, now: float) -> dict:
        try:
            d = json.loads(self.path.read_text(encoding="utf-8"))
            if not isinstance(d, dict):
                d = {}
        except (OSError, ValueError):
            d = {}
        d.setdefault("holder", None)
        d.setdefault("exhausted", {})
        d.setdefault("standby", {})
        d.setdefault("log", [])
        d["models"] = {m: e for m, e in (d.get("models") or {}).items() if float(e.get("until", 0)) > now}
        d["exhausted"] = {b: e for b, e in d["exhausted"].items() if float(e.get("until", 0)) > now}
        d["standby"] = {k: s for k, s in d["standby"].items()
                        if now - float(s.get("heartbeat", 0)) <= HEARTBEAT_STALE_S}
        return d

    def _save(self, d: dict) -> None:
        d["log"] = d["log"][-LOG_KEEP:]
        tmp = self.path.with_suffix(f".{os.getpid()}.tmp")
        tmp.write_text(json.dumps(d, indent=1, sort_keys=True), encoding="utf-8")
        os.replace(tmp, self.path)

    @staticmethod
    def _event(d: dict, now: float, text: str) -> None:
        d["log"].append({"t": round(now), "at": time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(now)),
                         "event": text})

    # ---------------------------------------------------------------- queries
    def read(self, now: float | None = None) -> dict:
        return self._load(time.time() if now is None else now)

    def exhausted_until(self, backend: str, now: float | None = None) -> float:
        e = self.read(now)["exhausted"].get(backend)
        return float(e["until"]) if e else 0.0

    @staticmethod
    def _live_holder(d: dict, now: float) -> dict | None:
        h = d.get("holder")
        if not h:
            return None
        if now - float(h.get("heartbeat", 0)) > HEARTBEAT_STALE_S:
            return None
        if h.get("backend") in d["exhausted"]:
            return None
        return h

    def holder(self, now: float | None = None) -> dict | None:
        now = time.time() if now is None else now
        return self._live_holder(self.read(now), now)

    def holds(self, backend: str, now: float | None = None) -> bool:
        h = self.holder(now)
        return bool(h) and h.get("driver") == self.me and h.get("backend") == backend

    def standby_for(self, backend: str, now: float | None = None) -> list[str]:
        """Other pools some live driver could run now (not `backend`, not exhausted)."""
        now = time.time() if now is None else now
        d = self.read(now)
        return sorted({s["backend"] for k, s in d["standby"].items()
                       if k != self.me and s.get("backend") != backend and s.get("backend") not in d["exhausted"]})

    # ---------------------------------------------------------------- changes
    def try_acquire(self, backend: str, now: float | None = None) -> bool:
        now = time.time() if now is None else now
        with self._locked():
            d = self._load(now)
            if backend in d["exhausted"]:
                return False
            h = self._live_holder(d, now)
            if h and h.get("driver") != self.me:
                return False
            old = d.get("holder")
            if not (old and old.get("driver") == self.me and old.get("backend") == backend):
                was = f" from {old['backend']} ({old['driver']})" if old else ""
                self._event(d, now, f"{backend} takes lane B{was} [{self.me}]")
                d["holder"] = {"backend": backend, "driver": self.me, "since": round(now), "heartbeat": now}
            else:
                d["holder"]["heartbeat"] = now
            d["standby"].pop(self.me, None)
            self._save(d)
            return True

    def heartbeat(self, backend: str, now: float | None = None) -> bool:
        """Refresh this driver's hold; False when it no longer holds lane B for `backend`."""
        now = time.time() if now is None else now
        with self._locked():
            d = self._load(now)
            h = d.get("holder")
            if not h or h.get("driver") != self.me or h.get("backend") != backend or backend in d["exhausted"]:
                return False
            h["heartbeat"] = now
            self._save(d)
            return True

    def stand_by(self, backend: str, now: float | None = None) -> None:
        now = time.time() if now is None else now
        with self._locked():
            d = self._load(now)
            d["standby"][self.me] = {"backend": backend, "heartbeat": now}
            self._save(d)

    def mark_exhausted(self, backend: str, until: float, why: str, now: float | None = None) -> None:
        now = time.time() if now is None else now
        with self._locked():
            d = self._load(now)
            prev = d["exhausted"].get(backend)
            if prev and float(prev["until"]) >= until:
                return
            d["exhausted"][backend] = {"until": until, "why": why, "at": round(now)}
            until_s = time.strftime("%Y-%m-%d %H:%M", time.localtime(until))
            self._event(d, now, f"{backend} exhausted until {until_s}: {why} [{self.me}]")
            h = d.get("holder")
            if h and h.get("backend") == backend:
                self._event(d, now, f"{backend} hands lane B over")
                d["holder"] = None
            self._save(d)

    def mark_model(self, model: str, until: float, why: str, now: float | None = None) -> None:
        now = time.time() if now is None else now
        with self._locked():
            d = self._load(now)
            d["models"][model] = {"until": until, "why": why}
            self._event(d, now, f"{model} out until {time.strftime('%Y-%m-%d %H:%M', time.localtime(until))}: {why}")
            self._save(d)

    def models_out(self, now: float | None = None) -> dict[str, float]:
        return {m: float(e["until"]) for m, e in self.read(now)["models"].items()}

    def clear(self, backend: str, now: float | None = None) -> None:
        now = time.time() if now is None else now
        with self._locked():
            d = self._load(now)
            if backend == "opencode":
                d["models"] = {}
            if d["exhausted"].pop(backend, None):
                self._event(d, now, f"{backend} exhaustion cleared by hand [{self.me}]")
            self._save(d)

    def release(self, now: float | None = None) -> None:
        now = time.time() if now is None else now
        with self._locked():
            d = self._load(now)
            h = d.get("holder")
            if h and h.get("driver") == self.me:
                self._event(d, now, f"{h['backend']} releases lane B (driver exit) [{self.me}]")
                d["holder"] = None
            d["standby"].pop(self.me, None)
            self._save(d)


def status(root: Path, now: float | None = None) -> str:
    now = time.time() if now is None else now
    p = Pool(root, "status")
    d = p.read(now)
    h = Pool._live_holder(d, now)
    L = [f"lane B holder: {h['backend']} ({h['driver']}, since "
         f"{time.strftime('%H:%M', time.localtime(h['since']))})" if h else "lane B holder: none"]
    for b in BACKENDS:
        e = d["exhausted"].get(b)
        L.append(f"  {b}: " + (f"exhausted until {time.strftime('%Y-%m-%d %H:%M', time.localtime(e['until']))} "
                               f"({e['why']})" if e else "available"))
    for m, e in sorted(d["models"].items()):
        L.append(f"    {m}: out until {time.strftime('%Y-%m-%d %H:%M', time.localtime(e['until']))} ({e['why']})")
    for k, s in d["standby"].items():
        L.append(f"  standby: {s['backend']} ({k})")
    L += ["recent:"] + [f"  {e['at']}  {e['event']}" for e in d["log"][-10:]]
    return "\n".join(L)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root", default=str(Path(__file__).resolve().parents[1]))
    ap.add_argument("--clear", choices=BACKENDS, help="forget a pool's exhaustion mark (after a manual check)")
    a = ap.parse_args(argv)
    if a.clear:
        Pool(Path(a.root), "by-hand").clear(a.clear)
    print(status(Path(a.root)))
    return 0


if __name__ == "__main__":
    sys.exit(main())

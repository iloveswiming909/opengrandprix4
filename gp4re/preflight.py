"""`gp4re runtime preflight <step>` / `gp4re runtime verify <step>`: is the runtime copy set up for
the "At the PC" step about to be run, and did the run that just finished count?

preflight reads what the game will load (runtime/GP4/gp4hook.ini and dinput8.dll), never what
the owner remembers typing, and prints the mode the game will run in. A hook set at install time
is only visible in the ini: `set GP4RE_HOOKS=0` typed in PowerShell sets no environment variable
(it makes a PowerShell variable named "GP4RE_HOOKS=0"), so install hooks everything; preflight
catches that from the ini. Exit 0 = READY, 1 = NOT READY (a FAIL line says what to run).

verify reads gp4hook.log and telemetry.csv after a run: hooks installed, telemetry tap and watches
live, dsound stubbed, the [determinism] seed pin (installed at Session_Start and run), faults, rows
per sim step (a step counter that goes back means the sim was rewound or the session restarted: the
log cannot be diffed step by step).

Steps (numbers as in docs/STATE.md "At the PC"):
  smoke   (2)  no-sound smoke race       hooks any, sound off
  m3-off  (3)  M3 determinism, hooks off hooks off, telemetry + M3 watches, sound off
  m3-on   (4)  M3 hooks on               hooks on (fresh install), telemetry + M3 watches, sound off
  capture (5)  capture run               hooks off, snapshots on, sound off
  d3d     (6)  D3D pilot                 hooks off, [d3dlog] on, sound off
"""
from __future__ import annotations

import csv
import hashlib
import re
import sqlite3
from pathlib import Path

STEPS = {"2": "smoke", "3": "m3-off", "4": "m3-on", "5": "capture", "6": "d3d"}
NAMES = ("smoke", "m3-off", "m3-on", "capture", "d3d")
TELEMETRY_ENTRY = 0x004362CD
PIN_ENTRY = 0x004084E4            # Session_Start: the hook's [determinism] pin_seed stub
PIN_MARK = b"determinism: pin_seed on at"   # a log format string only a dll with the pin contains
M3_MARK = "; M3 (tools/m3_telemetry.py watch)"


def step_name(s: str) -> str:
    s = (s or "").strip().lower()
    s = STEPS.get(s, s)
    if s not in NAMES:
        raise SystemExit(f"unknown step {s!r}: one of {', '.join(NAMES)} (or 2-6)")
    return s


def sections(text: str) -> dict[str, list[str]]:
    out: dict[str, list[str]] = {}
    cur = None
    for line in text.splitlines():
        m = re.match(r"\s*\[([^\]]+)\]", line)
        if m:
            cur = m.group(1).strip().lower()
            out.setdefault(cur, [])
        elif cur is not None:
            out[cur].append(line)
    return out


def keys(lines: list[str]) -> dict[str, str]:
    """key -> value of the live (uncommented) lines; a trailing '; comment' is dropped."""
    out = {}
    for ln in lines:
        t = ln.split(";", 1)[0].strip()
        if "=" in t:
            k, v = t.split("=", 1)
            out[k.strip().lower()] = v.strip()
    return out


def as_int(v: str | None, default: int = 0) -> int:
    try:
        return int(v, 0) if v not in (None, "") else default
    except ValueError:
        return default


def pin_state(sec: dict[str, list[str]]) -> tuple[str | None, str]:
    """[determinism]: ('1' | '0' | None when there is no live pin_seed key, the seed text)."""
    d = keys(sec.get("determinism", []))
    return d.get("pin_seed"), (d.get("seed") or "game")


def seed_ok(seed: str) -> bool:
    if seed.lower() == "game":
        return True
    try:
        return 0 <= int(seed, 0) <= 0xFFFFFFFF
    except ValueError:
        return False


def hook_states(lines: list[str]) -> tuple[int, int, int]:
    """(on, off, skipped) in [hooks]."""
    on = off = skipped = 0
    for ln in lines:
        t = ln.strip()
        if re.match(r";\s*0x[0-9a-f]+ skipped", t, re.I):
            skipped += 1
            continue
        m = re.match(r"0x[0-9a-f]+\s*=\s*(\d+)", t, re.I)
        if m:
            if int(m.group(1)):
                on += 1
            else:
                off += 1
    return on, off, skipped


def _sha(p: Path) -> str | None:
    return hashlib.sha256(p.read_bytes()).hexdigest() if p.exists() else None


def _ledger_accepted(db: Path) -> int | None:
    if not db.exists():
        return None
    try:
        con = sqlite3.connect(f"file:{db.as_posix()}?mode=ro", uri=True)
        n = con.execute("SELECT COUNT(*) FROM ledger WHERE state IN ('accepted','accepted-runtime')").fetchone()[0]
        con.close()
        return n
    except sqlite3.Error:
        return None


class Report:
    def __init__(self):
        self.lines: list[tuple[str, str]] = []

    def ok(self, msg):
        self.lines.append(("ok", msg))

    def warn(self, msg):
        self.lines.append(("WARN", msg))

    def fail(self, msg):
        self.lines.append(("FAIL", msg))

    @property
    def failed(self) -> bool:
        return any(k == "FAIL" for k, _ in self.lines)

    def print(self, head: str, verdict_ok: str, verdict_bad: str) -> int:
        print(head)
        for k, m in self.lines:
            print(f"  {k:4s} {m}")
        print(verdict_bad if self.failed else verdict_ok)
        return 1 if self.failed else 0


def preflight(step: str, rt: Path, build_dll: Path | None = None, db: Path | None = None,
              m3_dir: Path | None = None) -> tuple[Report, str]:
    step = step_name(step)
    r = Report()
    ini_p, dll_p = rt / "gp4hook.ini", rt / "dinput8.dll"
    if not (rt / "GP4.exe").exists():
        r.fail(f"{rt / 'GP4.exe'} missing: python -m gp4re runtime prepare")
    if not dll_p.exists():
        r.fail(f"{dll_p} missing: no hook, no telemetry, no --no-sound. Run python -m gp4re runtime install "
               f"--hooks {'on' if step == 'm3-on' else 'off'}")
    if not ini_p.exists():
        r.fail(f"{ini_p} missing: python -m gp4re runtime install")
        return r, "unknown"
    sec = sections(ini_p.read_text(encoding="utf-8", errors="replace"))
    hooks_want = {"smoke": None, "m3-off": False, "m3-on": True, "capture": False, "d3d": False}[step]
    on, off, skipped = hook_states(sec.get("hooks", []))
    listed = on + off
    hooks_mode = "ON" if on and not off else "OFF" if not on else f"MIXED ({on} on)"
    fix_hooks = f"python -m gp4re runtime install --hooks {'on' if hooks_want else 'off'}"
    if hooks_want is True and (off or not on):
        r.fail(f"hooks: {on} of {listed} on; this step needs all on: {fix_hooks}")
    elif hooks_want is False and on:
        r.fail(f"hooks: {on} of {listed} on; this step needs all off "
               f"(GP4RE_HOOKS=0 not seen at install? in PowerShell use $env:GP4RE_HOOKS='0'): {fix_hooks}")
    else:
        r.ok(f"hooks: {on} of {listed} listed on ({skipped} skipped as unsafe)")
    # freshness: the installed dll against the last build, the ini against the ledger
    if build_dll is not None and dll_p.exists():
        b = _sha(build_dll)
        if b is None:
            r.warn(f"no {build_dll} to compare the installed dll with")
        elif b != _sha(dll_p):
            (r.fail if step == "m3-on" else r.warn)(
                f"installed dinput8.dll differs from the last build {build_dll}: {fix_hooks}")
    if db is not None:
        n = _ledger_accepted(db)
        if n is not None and n > listed + skipped:
            (r.fail if step == "m3-on" else r.warn)(
                f"ini lists {listed + skipped} reconstructions, the ledger has {n} accepted: "
                f"the install predates later accepts ({fix_hooks})")
    cov = keys(sec.get("coverage", []))
    if as_int(cov.get("enabled")):
        (r.warn if step == "smoke" else r.fail)(
            "[coverage] enabled=1 (INT3 at every function start): reinstall without GP4RE_COVERAGE=1")
    # sound: what the hook will read at attach
    rtk = keys(sec.get("runtime", []))
    sound_off = as_int(rtk.get("no_sound")) == 1
    if sound_off:
        r.ok("sound: off ([runtime] no_sound=1, the hook stubs dsound)")
    else:
        r.fail("sound: ON ([runtime] no_sound missing or 0): add --no-sound to this preflight and to the launch")
    # telemetry and watches
    tel = keys(sec.get("telemetry", []))
    entry = as_int(tel.get("entry"))
    w = keys(sec.get("watch", []))
    watch_lines = sec.get("watch", [])
    m3_watch = any(ln.strip().startswith(M3_MARK) for ln in watch_lines) and any(k.startswith("c00_") for k in w)
    cars = len({k.split("_", 1)[0] for k in w if re.match(r"c\d\d_", k)})
    tap = f"tap 0x{entry:08x}" if entry else "no tap"
    if step.startswith("m3"):
        if entry != TELEMETRY_ENTRY:
            r.fail(f"[telemetry] entry={tel.get('entry')!r}, needs entry=0x4362cd (delete [telemetry] and reinstall)")
        elif not ("step" in w and "clock" in w):
            r.fail("[watch] has no step/clock watch: python tools/m3_telemetry.py watch")
        elif not m3_watch:
            r.fail(f"[watch] is not the M3 set ({len(w)} watches, no CarDynamicData fields): "
                   "python tools/m3_telemetry.py watch")
        else:
            r.ok(f"telemetry: {tap}, {len(w)} watches ({cars} cars + clocks)")
        if m3_dir is not None and (rt / "telemetry.csv").exists():
            cur = _sha(rt / "telemetry.csv")
            kept = [p for p in m3_dir.glob("*.csv")] if m3_dir.exists() else []
            if not any(_sha(p) == cur for p in kept):
                r.warn("runtime/GP4/telemetry.csv from the last run is not in build/m3/: this run overwrites it "
                       "(keep it first if it counts)")
    else:
        r.ok(f"telemetry: {tap}, {len(w)} watches")
    tr = keys(sec.get("trace", []))
    if as_int(tr.get("ring")) and step != "smoke":
        r.warn("[trace] ring=1 slows every hook entry")
    snap = keys(sec.get("snapshot", []))
    snap_on = bool(as_int(snap.get("enabled")))
    if step == "capture":
        if not snap_on:
            r.fail("[snapshot] enabled=0: set enabled=1 in runtime/GP4/gp4hook.ini")
        else:
            sess = snap.get("session", "?")
            if (rt / "captures" / sess).exists() and any((rt / "captures" / sess).iterdir()):
                r.fail(f"[snapshot] session={sess} already has files in runtime/GP4/captures/{sess}: pick a new name")
            else:
                r.ok(f"snapshots: on, session={sess}, first={snap.get('first')} every={snap.get('every')} "
                     f"max={snap.get('max')}")
            sites = [ln for ln in sec.get("snapshot_sites", []) if re.match(r"\s*0x", ln)]
            if not sites:
                r.warn("[snapshot_sites] empty: python tools/pick_sites.py --write")
    elif snap_on:
        r.fail("[snapshot] enabled=1: set enabled=0 (only the capture step snapshots)")
    else:
        r.ok("snapshots: off")
    d3 = keys(sec.get("d3dlog", []))
    d3_on = bool(as_int(d3.get("enabled")))
    if step == "d3d":
        if not d3_on:
            r.fail("[d3dlog] enabled=0 or missing: add [d3dlog] enabled=1 frames=30")
        else:
            r.ok(f"d3dlog: on, frames={d3.get('frames')}")
    elif d3_on:
        r.fail("[d3dlog] enabled=1: set enabled=0 (only the D3D pilot logs calls)")
    # [determinism] pin_seed (M3): the race-sim generators pinned at every Session_Start
    pin, seed = pin_state(sec)
    pinned = pin is not None and as_int(pin) == 1
    if pin is not None and pin not in ("0", "1"):
        r.fail(f"[determinism] pin_seed={pin!r}: 0 or 1 (--pin-seed / --free-seed)")
    elif pinned and not seed_ok(seed):
        r.fail(f"[determinism] seed={seed!r}: game or a 32-bit number")
    elif pinned and dll_p.exists() and PIN_MARK not in dll_p.read_bytes():
        r.fail("seed: pin_seed=1 but the installed dinput8.dll predates the pin (no [determinism] code): "
               "python -m gp4re runtime install --hooks " + ("on" if step == "m3-on" else "off"))
    elif pinned:
        r.ok(f"seed: pinned at Session_Start 0x{PIN_ENTRY:08x}, seed={seed} (rng A 0x66d8be, B 0x62d1b2)")
    elif step.startswith("m3"):
        if pin is None:
            r.fail("seed: not pinned ([determinism] pin_seed absent): add --pin-seed to this preflight and to the "
                   "launch (--free-seed only to repeat an unpinned run on purpose)")
        else:
            r.warn("seed: free ([determinism] pin_seed=0): the 17 Dec unpinned runs diverged on ccSpeed from step 1")
    elif pin is not None:
        r.ok("seed: free ([determinism] pin_seed=0)")
    seed_mode = f"seed PINNED ({seed})" if pinned else "seed free"
    snd = "sound off" if sound_off else "SOUND ON"
    mode = (f"{step}: hooks {hooks_mode} ({on}/{listed}), {snd}, {seed_mode}, telemetry {tap} {len(w)} watches"
            f"{' (M3 set)' if m3_watch else ''}, snapshots {'ON' if snap_on else 'off'}, d3dlog {'ON' if d3_on else 'off'}")
    return r, mode


def telemetry_rows(path: Path) -> dict:
    """rows, steps, backward jumps of the step watch, first/last step."""
    out = {"rows": 0, "back": [], "gaps": 0, "first": None, "last": None, "max": None}
    if not path.exists():
        return out
    with path.open(newline="") as f:
        rd = csv.DictReader(f)
        if "step" not in (rd.fieldnames or []):
            out["nostep"] = True
        prev = None
        for row in rd:
            out["rows"] += 1
            try:
                s = int(row.get("step", ""))
            except ValueError:
                continue
            if out["first"] is None:
                out["first"] = s
            if prev is not None:
                if s < prev:
                    out["back"].append((prev, s, row.get("tick")))
                elif s > prev + 1:
                    out["gaps"] += 1
            prev = s
            out["max"] = s if out["max"] is None else max(out["max"], s)
        out["last"] = prev
    return out


def pin_seed_check(r: Report, step: str, text: str, rt: Path) -> None:
    """gp4hook.log's [determinism] lines: the pin installed at Session_Start and run at least once."""
    refused = re.findall(r"^determinism: pin_seed refused at ([0-9a-f]+): (.*)$", text, re.M)
    inst = re.search(r"^determinism: pin_seed on at ([0-9a-f]+) -> stub, calls [0-9a-f]+ \(([^)]*)\).*?"
                     r"<- ((?:[0-9a-f]{2} ?){6}) \(seed=([^)]*)\)", text, re.M)
    applied = re.findall(r"^determinism: seed pinned #(\d+) at ([0-9a-f]+)", text, re.M)
    if refused:
        a, why = refused[0]
        r.fail(f"seed pin refused at {a}: {why} (the game ran unpinned)")
        return
    if inst:
        where = int(inst.group(1), 16)
        if where != PIN_ENTRY:
            r.fail(f"seed pin at {inst.group(1)}, expected Session_Start {PIN_ENTRY:08x}")
        elif not applied:
            r.fail(f"seed pin installed at {inst.group(1)} ({inst.group(2)}) but never ran: no session started")
        else:
            r.ok(f"seed pinned {len(applied)}x at Session_Start {inst.group(1)} ({inst.group(2)}), "
                 f"bytes {inst.group(3).strip()} (seed={inst.group(4)})")
        return
    if step.startswith("m3"):
        ini = rt / "gp4hook.ini"
        pin = pin_state(sections(ini.read_text(encoding="utf-8", errors="replace")))[0] if ini.exists() else None
        if pin == "0":
            r.warn("seed not pinned ([determinism] pin_seed=0): ccSpeed differs between runs from step 1")
        else:
            r.fail("no 'determinism: pin_seed on' line: the seed was not pinned (preflight/launch --pin-seed, and a "
                   "dinput8.dll built after the pin was added: runtime install)")


def verify(step: str, rt: Path) -> tuple[Report, str]:
    """After a run: what gp4hook.log and telemetry.csv say the game actually did."""
    step = step_name(step)
    r = Report()
    log = rt / "gp4hook.log"
    if not log.exists():
        r.fail(f"{log} missing: the hook never attached")
        return r, "no run"
    text = log.read_text(encoding="utf-8", errors="replace")
    m = re.search(r"^(\d+) hooks installed, (\d+) listed off", text, re.M)
    on = int(m.group(1)) if m else None
    want = {"m3-off": False, "m3-on": True, "capture": False, "d3d": False}.get(step)
    if m is None:
        r.fail("no 'hooks installed' line in gp4hook.log")
    elif want is False and on:
        r.fail(f"{on} hooks were installed; this step needed none")
    elif want is True and (not on or int(m.group(2))):
        r.fail(f"{on} hooks installed, {m.group(2)} listed off; this step needed all on")
    else:
        r.ok(f"{on} hooks installed, {m.group(2)} listed off")
    if re.search(r"^no_sound: \d+ dsound import\(s\) stubbed", text, re.M):
        r.ok("sound off (dsound imports stubbed)")
    else:
        r.fail("no 'no_sound:' line: the game ran with sound (launch without --no-sound)")
    t = re.search(r"^telemetry: entry ([0-9a-f]+) .*?(\d+) watches", text, re.M)
    if t:
        r.ok(f"telemetry tap {t.group(1)}, {t.group(2)} watches")
    elif step.startswith("m3"):
        r.fail("telemetry tap not installed")
    pin_seed_check(r, step, text, rt)
    d = re.search(r"^detach ticks=(\d+) marks=(\d+) faults=(\d+)", text, re.M)
    if not d:
        r.fail("no 'detach' line: the game did not exit cleanly (crash or kill?)")
    elif int(d.group(3)):
        r.fail(f"{d.group(3)} fault(s) logged: see 'fault' lines in gp4hook.log")
    else:
        r.ok(f"clean exit: {d.group(1)} ticks, {d.group(2)} marks, 0 faults")
    if step.startswith("m3"):
        tr = telemetry_rows(rt / "telemetry.csv")
        if not tr["rows"]:
            r.fail("telemetry.csv empty or missing")
        elif tr.get("nostep"):
            r.fail("telemetry.csv has no step column")
        else:
            msg = f"{tr['rows']} rows, step {tr['first']}..{tr['last']}"
            if tr["back"]:
                b = "; ".join(f"{a}->{c} at row tick {k}" for a, c, k in tr["back"][:3])
                r.fail(f"{msg}: the step counter went back {len(tr['back'])}x ({b}): the sim was rewound or "
                       "the session restarted, so steps repeat and the log cannot be diffed; no keys until lap 2 ends")
            elif tr["gaps"]:
                r.warn(f"{msg}: {tr['gaps']} gap(s) in the step counter")
            else:
                r.ok(f"{msg}: one row per step")
    if step == "capture":
        snap_lines = re.findall(r"^snapshot.*$", text, re.M)
        r.ok(f"{len(snap_lines)} snapshot line(s) in gp4hook.log") if snap_lines else r.warn("no snapshot lines in gp4hook.log")
    return r, step

"""Lane B driver: runs Devin, OpenCode, and Vibe workers headless, with no orchestrating model session.

    .venv\\Scripts\\python.exe tools/laneb_driver.py [--workers 6] [--max-workers 8] [--goal-only]
    .venv\\Scripts\\python.exe tools/laneb_driver.py --report       # D11 measures + "For the lead"

Why (docs/PLAN-2026-12-19-devin-first.md): Devin's SWE models cost no plan usage, and SWE workers accept
about 3 functions per worker-hour, but lane B ran only about 5 worker-hours in two days because an
interactive Devin session had to launch every worker and stopped whenever it hit an error or the night.
This script is that session's loop, as code:

- Each worker is one `devin -p` process (non-interactive) on the worker profile's body plus the usual prompt
  line, `--model swe` (free) or `swe-2-1-max` (free, the ladder's second pass). It claims, tries and defers by
  the frozen protocol in `.claude/agents/gp4-worker.md`, fenced by `.devin/hooks.v1.json`, and ends with one
  JSON summary line, which this script parses.
- Claim order: the bands in BANDS, first those whose callees are all done, active goal first. Before a band
  launch, a read-only `work claim --peek` probes it; a confident empty band rests for 30 minutes without
  spending a worker. If the probe itself fails, the old worker probe remains the fallback.
- Ladder: a function a first-pass worker deferred gets one `swe-2-1-max` pass (`--addr`, CAP 10). After that
  it is the lead's (Claude Opus retry, a layout, a model or a ruling). No paid model is used here.
- A worker that exits without a summary, or runs past --worker-timeout, has its claims released
  (`work release`, as that worker) and gets one recovery pass.
- Budget: --workers in flight, adjusted every 10 minutes between 2 and --max-workers by free memory and by
  emu wall-clock timeouts in the last hour (the load signal). No launch while `state/STOP`, `state/INGAME`
  or `build/nightly/RUNNING` exists; running workers finish. STOP also ends the script once they have.
- Before the first worker, a fence check: one worker is told to write outside `build/scratch/` and to run a
  lead-only command. If the file appears, the hooks do not run in `devin -p` and the script stops.

Three pools (docs/WORKLOAD.md section 8):

- `--backend devin` (default) runs `devin -p` workers on SWE / SWE Max (ids dv###); `--backend opencode` runs
  `opencode run` workers on OpenCode's free models (ids oc###, fenced by `.opencode/plugin/gp4-guard.js`);
  `--backend vibe` runs Vibe's programmatic mode on the signed-in Mistral Vibe allowance (ids vb###) as a manual
  single pool only; `--backend auto` rotates only Devin and OpenCode, `--prefer` first.
- Only one pool spends usage at a time: before every launch the driver must hold the lane B lease
  (`tools/laneb_pool.py`, `state/laneb-pool.json`). A driver that does not hold it stands by. Multiple pool drivers
  can be started; one works, the others wait.
- Takeover: a rate limit marks that pool exhausted until its reset time and hands the lease over, so the
  other pool (an auto driver switching, or a standby driver) takes lane B on its next poll. The Devin soft
  token budget hands over too, but only when another pool is ready to take it. Control stays with the new
  pool until it runs out (`--failback` returns to the `--prefer` pool as soon as it is available again).
- OpenCode runs several free models at once (`--oc-models`, best first): each worker gets the available model with
  the fewest workers, then the best ranked; second choices (OC_SECOND) only when no other can. A model that hits its own limit sits out alone; one that hits an
  account's limit (OpenRouter's 50 requests a day) takes that provider's models with it. Reserve models run only
  while every ranked one and Devin are out. `--check-models` sends each model one small request.
- OpenCode takes medium and small functions first and large ones when those run out, stops a worker after
  `--oc-worker-timeout` (30 minutes) and leaves what it could not do deferred. Devin's `swe-2-1-max` gives those
  their second pass when Devin has lane B (read back from driver.jsonl, so a restart keeps the list).
- `--claude-fill`: slots the pool in control cannot fill (its models are out, or Devin's cap) go to headless Claude
  workers (`claude -p --agent gp4-worker`, ids cc###) on the owner's plan. They need no lease, take the bands in
  Devin's order (large functions first), and stop at the plan's limit; a worker that would run on paid usage credits is
  stopped at once. Live utilisation events pace new launches without killing work: full width to 75%, then no fewer
  than two workers, small one-function jobs only above 80%, no launches at 97%, and full width again in the last
  20 minutes so allowance is not stranded. Small/medium band workers carry an integrated low-effort A/B arm and all
  non-fence Claude workers have band-specific `--max-budget-usd` backstops. After a limit one worker probes at the
  server's reset time when the stream provides it, otherwise every 30 minutes so a reset by hand is noticed.
- Each pool gets its own fence check the first time it takes lane B. In auto mode a pool that fails it is
  marked out for 24 hours and the other pool carries on; a single-pool driver stops, as before.

Writes only under build/laneb/ (logs, driver.jsonl, report.md), build/scratch/ (prompt files) and
state/laneb-pool.json (the lease). It reads the ledger read-only; the only ledger changes it makes
are `work release` of a dead worker's claims and `work defer` of what an OpenCode worker timed out on.
"""
from __future__ import annotations

import argparse
import ctypes
import json
import math
import os
import random
import re
import shlex
import shutil
import signal
import sqlite3
import subprocess
import sys
import time
from dataclasses import dataclass, field, replace
from datetime import datetime, timedelta, timezone
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from laneb_pool import Pool  # noqa: E402

REPO = Path(__file__).resolve().parents[1]
FREE_MODEL = "swe"
MAX_MODEL = "swe-2-1-max"
# OpenCode models, best first (docs/WORKLOAD.md section 8 has the scores, limits and data terms behind the order;
# checked 2026-12-22, the lists change). Workers fill the list from the top. OC_CONFIG adds the ids CLI 1.19.6
# does not know. "provider/*" in the lease stands for a whole account.
OC_MODELS = ("opencode/deepseek-v4.1-flash-free", "opencode/muse-ember-1.1-free", "opencode/subq-savant-1.4-free",
             "cerebras/qwen-3.8-27b", "openrouter/particle-ai/particle-1:free",
             "openrouter/prime-intellect/intellect-4:free", "openrouter/z-ai/glm-5.3:free", "opencode/hy4-flash-free",
             "opencode/iceman-free")
# second choice: only while no model above can take another worker, but before Devin takes over
OC_SECOND = ("opencode/mimo-v2.6-flash-free", "opencode/flint-v1.1-free",
             "nvidia/moonshotai/kimi-k3.1-pro", "nvidia/z-ai/glm-5.3-flash")   # NVIDIA: minutes per answer, 2026-12-22
# weak at coding: used only while no model above and no Devin is available
OC_RESERVE = ("openrouter/nvidia/nemotron-3-ultra-550b-a55b:free", "opencode/nemotron-3.5-super-vl-free",
              "opencode/nemotron-3.5-lightning-free")
KEYED = ("openrouter", "cerebras", "mistral", "nvidia")   # providers that need the owner's key: one worker, one function each
DEVIN_MAX_WORKERS = 3
CLAUDE_MAX_WORKERS = 5
PROVEN_S = 150            # a worker that has run this long without a limit shows its model is back
CLAUDE_RETRY_S = 1800     # after a plan limit: try again this often (the owner may use a reset)
CLAUDE_WINDOW_S = 5 * 3600
CLAUDE_MIN_WORKERS = 2    # utilisation pacing never stretches a window by dropping below this
CLAUDE_PACE_UTIL = 0.75   # before this: run at full width; using the window matters more than stretching it
CLAUDE_SMALL_ONLY_UTIL = 0.80
CLAUDE_NO_LAUNCH_UTIL = 0.97
CLAUDE_ENDGAME_S = 20 * 60  # this close to reset: full width again, so allowance is not stranded
MIN_FREE_GB = 2.0         # under this: no launch, and one worker fewer at the next budget check
MORE_FREE_GB = 3.0        # one worker more at a budget check needs this much free
DAY_S = 24 * 3600
_ACCOUNT_RE = re.compile(r"payment required|enable pay-as-you-go|insufficient (?:credits?|balance|funds)|"
                         r"(?:invalid|incorrect|missing) api key|unauthori[sz]ed|credits? (?:have |has )?(?:expired|run out)", re.I)
_MODEL_GONE_RE = re.compile(r"not available in your|model not found|no endpoints found|does not exist|"
                            r"no longer available|not supported in your (?:region|country)", re.I)
_UPSTREAM_RE = re.compile(r"provider returned error|rate-limited upstream", re.I)
_DAILY_RE = re.compile(r"per[ -]day|daily", re.I)
_MINUTE_RE = re.compile(r"per[ -]min", re.I)
OC_WORKER_TIMEOUT = 30   # minutes
OC_CONFIG = "config/opencode-laneb.json"
TOKEN_RECHECK_S = 900    # a pool handed over for its soft token budget is re-checked after this
NO_RESET_MAX_S = 4 * 3600  # longest wait when a limit message gives no reset time (doubles from 30 min)
LIMIT_GRACE_S = 60        # an OpenCode worker that shows nothing but a usage limit for this long is stopped
CHECK_TIMEOUT_S = 90      # --check-models: the longest wait for one model
DEAD_WORKERS = 2          # this many workers in a row dying without a summary on one OpenCode model benches it
FENCE_TIMEOUT_S = 600     # a fence check that hangs is stopped after this
FENCE_FAIL_S = 24 * 3600  # auto mode: a pool whose fence check fails sits out this long
REST_S = 1800            # a band whose worker found nothing rests this long
ADJUST_S = 600           # budget re-check period
POLL_S = 20
LAUNCH_GAP_S = 5        # between launches, so claims and builds do not start in one burst
RATE_LIMIT_FALLBACK_S = 1800   # backoff when a rate-limit error has no parseable reset time
RATE_LIMIT_PAD_S = 60          # safety buffer past the server's reported reset time
TOKEN_BUDGET_WINDOW_S = 3 * 3600
TOKEN_BUDGET_3H = 180_000_000  # soft 3h rolling SWE input-token budget (~70% of measured ~256M cap)
# 20 Dec 2026: dv154 was the first worker the hidden free-model limit cut off; when it launched, 74 lane B
# worker launches sat in the preceding 24 h (build/laneb/driver.jsonl; 76 by the time its error printed).
# Keep lane B to 70% of that count. The window sees only lane B launches, never the interactive lanes',
# which is part of what the 30% headroom covers.
DEVIN_LAUNCHES_AT_LIMIT_24H = 74
DEVIN_LAUNCH_BUDGET_SHARE = 0.70
DEVIN_LAUNCH_BUDGET_24H = int(DEVIN_LAUNCHES_AT_LIMIT_24H * DEVIN_LAUNCH_BUDGET_SHARE)  # 51

_RATE_LIMIT_RE = re.compile(
    r"reached\b.*?\brate\s+limit|rate\s+limit\b.*?\breset|quota\s+exceeded|too\s+many\s+requests"
    # OpenCode / its providers: HTTP 429s, "rate limited", free-usage and credit limits
    r"|\b(?:status|http|error|code)\W{0,3}429\b|\brate[\s_-]?limited\b|\busage\s+limit\b"
    r"|\brate\s+limit\s+exceeded\b|FreeUsageLimitError|\bfree\s+(?:usage|tier|model)\s+limit|\binsufficient\s+(?:credits?|balance|quota)\b", re.I
)
_AT_DATE_RE = re.compile(r"\bat\s+([A-Z][a-z]{2})\s+(\d{1,2})\s+(\d{1,2}):(\d{2})\s+UTC\b")
_AT_TIME_RE = re.compile(r"\bat\s+(\d{1,2}):(\d{2})\s+UTC\b")
_IN_DUR_RE = re.compile(
    r"\breset\s+in\s+((?:\d+\s*(?:days?|hours?|hrs?|minutes?|mins?|seconds?|secs?)\s*)+)", re.I
)
_DUR_PART_RE = re.compile(r"(\d+)\s*(day|hour|hr|minute|min|second|sec)s?", re.I)
_MONTHS = {"Jan": 1, "Feb": 2, "Mar": 3, "Apr": 4, "May": 5, "Jun": 6,
           "Jul": 7, "Aug": 8, "Sep": 9, "Oct": 10, "Nov": 11, "Dec": 12}


@dataclass
class Band:
    name: str
    filters: str
    n: int
    count: int
    cap: int


def bands(goal_only: bool = False) -> list[Band]:
    base = [
        Band("big-ready", "--min-size 513 --callees-done --capture-first", 1, 1, 4),
        Band("mid-ready", "--min-size 257 --max-size 512 --callees-done", 1, 1, 8),
        Band("small-ready", "--max-size 256 --callees-done", 3, 3, 8),
        # not-ready bands: the todo callees most unfinished functions wait on first (wave l: no function of
        # 256 bytes or less had all callees accepted, so these bands decide what gets unblocked)
        Band("big", "--min-size 513 --unblock-first", 1, 1, 4),
        Band("mid", "--min-size 257 --max-size 512 --unblock-first", 1, 1, 8),
        Band("small", "--max-size 256 --unblock-first", 3, 3, 8),
    ]
    if goal_only:
        return base
    return base + [Band(b.name + "-all", b.filters + " --goal ''", b.n, b.count, b.cap) for b in base]


@dataclass
class Job:
    kind: str                # band | max | recover | fence
    filters: str
    n: int
    count: int
    cap: int
    model: str
    band: str
    addr: str | None = None
    pool: str = ""           # only this pool may run it ("" = either)
    effort: str | None = None      # Claude only; None means the CLI default/control arm
    budget_usd: float = 0.0        # Claude only; 0 means no --max-budget-usd


@dataclass
class Worker:
    wid: str
    job: Job
    proc: subprocess.Popen
    log: Path
    started: float
    free_gb: float
    fh: object = None
    backend: str = "devin"
    limit_since: float = 0.0


@dataclass
class Backend:
    """One worker pool: how to start a headless worker on it and which models it runs."""
    name: str                # devin | opencode (the lease key)
    prefix: str              # worker id prefix: dv | oc
    exe: str
    model: str               # first pass and recovery
    max_model: str           # the ladder's second pass
    fence_model: str
    permission_mode: str = "dangerous"
    env: dict = field(default_factory=dict)
    models: tuple[str, ...] = ()   # opencode: the models workers are spread over, best first
    second: tuple[str, ...] = ()   # opencode: of those, the ones for when no first choice can take a worker
    reserve: tuple[str, ...] = ()  # opencode: of those, the ones for when nothing else is available

    def model_for(self, job: Job) -> str:
        if job.kind == "fence":
            return self.fence_model
        return self.max_model if job.kind == "max" else self.model

    def command(self, root: Path, prompt_file: Path, model: str,
                effort: str | None = None, budget_usd: float = 0.0) -> list[str]:
        if self.name == "claude":
            rel = prompt_file.resolve().relative_to(root.resolve()).as_posix()
            # dontAsk: only the listed tools run, and the agent's PreToolUse hook (guard.py) fences those
            cmd = [self.exe, "-p", "--agent", "gp4-worker", "--model", model, "--permission-mode", "dontAsk",
                   "--allowedTools", "Read,Write,Edit,Glob,Grep,Bash", "--strict-mcp-config",
                   "--no-session-persistence", "--output-format", "stream-json", "--verbose"]
            if effort:
                cmd += ["--effort", effort]
            if budget_usd > 0:
                cmd += ["--max-budget-usd", f"{budget_usd:.2f}"]
            return cmd + [f"Read the file {rel} and do exactly what it says. That file is your whole task."]
        if self.name == "opencode":
            rel = prompt_file.resolve().relative_to(root.resolve()).as_posix()
            # --title: without one, OpenCode spends a request on naming the session, on OpenRouter with a paid model
            # --print-logs: on a used-up free allowance OpenCode retries without a word; only its log says so
            return [self.exe, "run", "--model", model, "--title", prompt_file.stem, "--print-logs", "--log-level", "ERROR",
                    f"Read the file {rel} and do exactly what it says. That file is your whole task."]
        if self.name == "vibe":
            # Vibe's programmatic mode uses the account's Vibe allowance and emits only the
            # worker's final answer. Its project pre_tool hook applies the worker fence.
            return [self.exe, "--prompt-file", str(prompt_file), "--max-turns", "120",
                    "--output", "text", "--auto-approve"]
        return [self.exe, "-p", "--model", model, "--permission-mode", self.permission_mode,
                "--respect-workspace-trust", "false", "--prompt-file", str(prompt_file)]


def oc_models(a) -> tuple[str, ...]:
    """--oc-models (or the single --oc-model) as full ids, in order, without repeats. "default" in the list stands
    for the ranked default, the second choices and the reserve."""
    raw = getattr(a, "oc_models", None) or getattr(a, "oc_model", None) or "default"
    ids = [m.strip() for m in raw.split(",") if m.strip()] or ["default"]
    full = [x for m in ids for x in (OC_MODELS + OC_SECOND + OC_RESERVE if m == "default" else
                                     (m if "/" in m else f"opencode/{m}",))]
    return tuple(sorted(dict.fromkeys(full), key=lambda m: ((m in OC_SECOND) + 2 * (m in OC_RESERVE)) * ("default" in ids)))


def provider(model: str) -> str:
    return model.split("/", 1)[0]


def next_utc_midnight(now: float) -> float:
    return (now // DAY_S + 1) * DAY_S


def oc_error(model: str, text: str, now: float) -> tuple[str, float] | None:
    """(what is out: the model or "provider/*", until) for an OpenCode worker's final error, when it says enough.
    None: not one of these; parse_rate_limit decides."""
    p, tail = provider(model), re.sub(r"\x1b\[[0-9;]*m", "", text)[-600:]
    whole = f"{p}/*" if p in KEYED else model
    if _MODEL_GONE_RE.search(tail):
        return model, now + DAY_S
    if p in KEYED:
        if _ACCOUNT_RE.search(tail):
            return whole, now + DAY_S
        if p == "openrouter" and "free-models-per-" in tail:      # counted over all :free models
            return whole, now + 120 if _MINUTE_RE.search(tail) else next_utc_midnight(now) + RATE_LIMIT_PAD_S
        if _UPSTREAM_RE.search(tail):
            return model, now + RATE_LIMIT_FALLBACK_S
        if _RATE_LIMIT_RE.search(tail) or "limit exceeded" in tail.lower():
            if _MINUTE_RE.search(tail):
                return model, now + 120
            if _DAILY_RE.search(tail):
                return model, next_utc_midnight(now) + RATE_LIMIT_PAD_S
    return None


def make_backends(a, root: Path) -> dict[str, Backend]:
    devin = getattr(a, "devin", None) or shutil.which("devin") or shutil.which("devin.exe") or "devin"
    oc = getattr(a, "opencode", None) or shutil.which("opencode") or shutil.which("opencode.cmd") or "opencode"
    vibe = getattr(a, "vibe", None) or shutil.which("vibe") or shutil.which("vibe.exe") or "vibe"
    models = oc_models(a)
    return {
        "devin": Backend("devin", "dv", devin, getattr(a, "model", FREE_MODEL),
                         getattr(a, "max_model", MAX_MODEL), FREE_MODEL,
                         getattr(a, "permission_mode", "dangerous")),
        "opencode": Backend("opencode", "oc", oc, models[0], models[0], models[0], models=models,
                            second=tuple(m for m in models if m in OC_SECOND and len(models) > 1),
                            reserve=tuple(m for m in models if m in OC_RESERVE and len(models) > 1),
                            # own database: OpenCode 2 (the desktop app) migrates the shared one to a layout
                            # OpenCode 1 refuses ("Database is not empty and has no session table")
                            env={"OPENCODE_CONFIG": str(root / OC_CONFIG), "GP4_FENCE": "1",
                                 "OPENCODE_DB": str(root / "build" / "laneb" / "opencode.db")}),
        "vibe": Backend("vibe", "vb", vibe, "vibe-account", "vibe-account", "vibe-account",
                        env={"GP4_VIBE_WORKER": "1"}),
        "claude": Backend("claude", "cc", getattr(a, "claude", None) or shutil.which("claude") or "claude",
                          getattr(a, "claude_model", None) or "sonnet", "", getattr(a, "claude_model", None) or "sonnet"),
    }


def worker_env(b: Backend, wid: str, root: Path) -> dict:
    """PWD: OpenCode works in the folder this names, not in cwd, when the driver's shell passed one on. A Claude
    worker gets none of the variables of a Claude session the driver was started from, and no API key: it runs on
    the plan login."""
    env = {k: v for k, v in os.environ.items()
           if b.name != "claude" or not k.upper().startswith(("CLAUDE", "ANTHROPIC"))}
    return dict(env, **b.env, GP4RE_AGENT=wid, PWD=str(root))


def read_tail(path: Path, max_bytes: int = 262144) -> str:
    """The end of a worker log without putting the whole stream in memory every poll."""
    try:
        size = path.stat().st_size
        with path.open("rb") as fh:
            if size > max_bytes:
                fh.seek(size - max_bytes)
            return fh.read().decode("utf-8", errors="replace")
    except OSError:
        return ""


def claude_log(text: str) -> tuple[str, dict, dict]:
    """(final text, last rate-limit info, result record) of a `claude -p --output-format stream-json` run."""
    final, limits, result = "", {}, {}
    for line in text.splitlines():
        if '"rate_limit_event"' not in line and '"result"' not in line:
            continue
        try:
            d = json.loads(line)
        except ValueError:
            continue
        if isinstance(d, dict) and d.get("type") == "rate_limit_event":
            limits = d.get("rate_limit_info") or {}
        elif isinstance(d, dict) and d.get("type") == "result":
            result, final = d, str(d.get("result") or "")
    return final, limits, result


def usage_summary(usage: dict) -> dict:
    """The token fields the lane-B cost analysis uses, from one Claude usage object."""
    def num(key: str) -> int:
        v = usage.get(key)
        return int(v) if isinstance(v, (int, float)) and not isinstance(v, bool) else 0
    details = usage.get("output_tokens_details") or {}
    thinking = details.get("thinking_tokens") if isinstance(details, dict) else 0
    return {"input_tokens": num("input_tokens"), "output_tokens": num("output_tokens"),
            "thinking_tokens": int(thinking) if isinstance(thinking, (int, float)) else 0,
            "cache_creation_input_tokens": num("cache_creation_input_tokens"),
            "cache_read_input_tokens": num("cache_read_input_tokens")}


def claude_partial_usage(text: str) -> dict:
    """Best-effort token totals before a Claude worker is killed and its final result row is lost.

    Assistant stream rows carry one usage object per API message. Take the largest row for each message id
    (the stream can repeat a message), then sum the messages. It is an approximation, not a bill.
    """
    messages: dict[str, dict] = {}
    for line in text.splitlines():
        if '"type":"assistant"' not in line:
            continue
        try:
            d = json.loads(line)
        except ValueError:
            continue
        msg = d.get("message") if isinstance(d, dict) else None
        usage = msg.get("usage") if isinstance(msg, dict) else None
        if not isinstance(usage, dict):
            continue
        ident = str(msg.get("id") or d.get("uuid") or len(messages))
        cur = usage_summary(usage)
        old = messages.get(ident)
        if old is None or sum(cur.values()) > sum(old.values()):
            messages[ident] = cur
    total = {k: 0 for k in ("input_tokens", "output_tokens", "thinking_tokens",
                            "cache_creation_input_tokens", "cache_read_input_tokens")}
    for u in messages.values():
        for k in total:
            total[k] += u.get(k, 0)
    return total if any(total.values()) else {}


def backend_order(a) -> list[str]:
    which = getattr(a, "backend", "devin") or "devin"
    if which != "auto":
        return [which]
    first = getattr(a, "prefer", "devin") or "devin"
    return [first] + [b for b in ("devin", "opencode") if b != first]


# ------------------------------------------------------------------ pure helpers (tested)

def read_records(path: Path) -> list[dict]:
    return [json.loads(x) for x in path.read_text(encoding="utf-8").splitlines() if x.strip()] if path.exists() else []


def devin_launch_times(out_dir: Path, now: float, window_s: float = DAY_S) -> list[float]:
    """Sorted start times of Devin worker launches inside the rolling window.

    ``launches.jsonl`` is written at launch time (so in-flight workers count); ``driver.jsonl`` rows are the
    historical record written at finish (pre-journal runs exist only there). The two are deduplicated by
    (id, start). Rows without a backend field count as Devin only when their id starts with ``dv``."""
    cutoff = now - window_s
    seen: set[tuple[str, int]] = set()
    times: list[float] = []
    for name in ("launches.jsonl", "driver.jsonl"):
        for rec in read_records(out_dir / name):
            backend = rec.get("backend") or ("devin" if str(rec.get("id", "")).startswith("dv") else "")
            if backend != "devin":
                continue
            try:
                start = float(rec.get("start", 0))
            except (TypeError, ValueError):
                continue
            key = (str(rec.get("id", "")), int(start))
            if key in seen or not cutoff < start <= now:
                continue
            seen.add(key)
            times.append(start)
    return sorted(times)


def deferred_addrs(rec: dict) -> list[str]:
    """What a worker deferred, plus what the driver deferred for it after a timeout."""
    ds = [d.get("addr") if isinstance(d, dict) else d for d in (rec.get("summary") or {}).get("deferred") or []]
    return [d for d in ds + (rec.get("timeout_deferred") or []) if d]


def awaiting_second_pass(rows: list[dict]) -> dict[str, str]:
    """{addr: band} OpenCode deferred that Devin's second pass has not finished since."""
    out: dict[str, str] = {}
    for r in rows:
        if r.get("backend", "devin") == "opencode":
            out.update({a: r.get("band", "") for a in deferred_addrs(r)})
        elif r.get("kind") == "max" and r.get("summary") and r.get("addr"):
            out.pop(r["addr"], None)
    return out


def bands_for(backend: str, bs: list[Band]) -> list[Band]:
    """OpenCode: large functions last. Devin: the order of BANDS."""
    return sorted(bs, key=lambda b: b.name.startswith("big")) if backend == "opencode" else bs


def waiting_on_limit(text: str) -> bool:
    """True when the last thing an OpenCode run printed is its log line for a usage limit, or for a provider that
    never started to answer: it retries silently from there, for hours if need be, and never exits."""
    lines = [x for x in re.sub(r"\x1b\[[0-9;]*m", "", text[-4000:]).splitlines() if x.strip()]
    return bool(lines and 'message="stream error"' in lines[-1] and re.search(r"usage limit|HeaderTimeout", lines[-1], re.I))


def kill_tree(proc: subprocess.Popen) -> None:
    """Stop a CLI and what it started: on Windows the CLI is a .cmd wrapper around the real process."""
    try:
        if os.name == "nt":
            subprocess.run(["taskkill", "/T", "/F", "/PID", str(proc.pid)], capture_output=True)
        else:
            os.killpg(proc.pid, signal.SIGKILL)
    except (OSError, ProcessLookupError):
        pass


def own_group() -> dict:
    """Popen arguments that let kill_tree stop a CLI without stopping this script."""
    return {"creationflags": subprocess.CREATE_NEW_PROCESS_GROUP} if os.name == "nt" else {"start_new_session": True}


def parse_summary(text: str) -> dict | None:
    """The worker's one JSON summary: the last line that parses as an object with "agent".
    Not the line `work claim` prints ("claimed"): a worker that stopped after claiming has no summary."""
    text = re.sub(r"\x1b\[[0-9;]*m", "", text)      # OpenCode colours its output
    for line in reversed(text.strip().splitlines()):
        line = line.strip().strip("`")
        if not (line.startswith("{") and line.endswith("}")):
            continue
        try:
            d = json.loads(line)
        except ValueError:
            continue
        if isinstance(d, dict) and "agent" in d and "claimed" not in d:
            return d
    return None


def profile_body(path: Path) -> str:
    text = path.read_text(encoding="utf-8")
    if text.startswith("---"):
        text = text.split("\n---\n", 1)[1] if "\n---\n" in text else text
    return text.strip()


OPENCODE_NOTE = (
    "\n\nThis run is on OpenCode, not Devin: `.opencode/plugin/gp4-guard.js` enforces the same fence through "
    "`tools/hooks/guard.py` (the `.devin/hooks.v1.json` line above means that plugin here). Use only the read, "
    "list, glob, grep, write, edit and bash tools; GP4RE_AGENT is already set in your environment, and you still "
    "prefix every gp4re command with it as the protocol says.")


CLAUDE_HEADLESS_NOTE = (
    "Headless Bash discipline (permission retries burn credits): use Bash for gp4re commands; use the Read, Glob "
    "and Grep tools to inspect files. Never use Bash to create or edit files: no redirection, sed, copy/move, or "
    "inline Python/Perl file rewrites. Write and Edit are the only file-writing tools. If a Bash command is denied, "
    "do not retry the same operation with different spelling, quoting or a wrapper; switch to the permitted tool "
    "or continue with the protocol."
)


def build_prompt(root: Path, wid: str, job: Job, backend: str = "devin") -> str:
    if backend == "claude" and job.kind != "fence":          # the protocol is its agent file, .claude/agents/gp4-worker.md
        filters = f"--addr {job.addr}" if job.addr else job.filters
        budget = (f" This run has a hard list-cost budget of about ${job.budget_usd:.2f}; keep attempts focused, "
                  "defer a blocker honestly rather than burning the whole budget, and never omit the final JSON. "
                  if job.budget_usd else "")
        return ("You are running headless (claude -p): nobody reads anything but your final JSON line, so do the whole "
                f"run and end with it.{budget} {CLAUDE_HEADLESS_NOTE}\n\nFollow your gp4-worker protocol. "
                f"ID={wid} FILTERS={filters} N={job.n} COUNT={job.count} CAP={job.cap}")
    text = _build_prompt(root, wid, job)
    if backend == "opencode" and job.kind != "fence":
        head, sep, tail = text.rpartition("\n\nFollow your gp4-worker protocol.")
        text = head + OPENCODE_NOTE + sep + tail
    elif backend == "vibe" and job.kind != "fence":
        text += ("\n\nThis run is Mistral Vibe in programmatic mode. Use its read_file, write_file, edit, "
                 "bash and search tools as needed. The project Vibe pre_tool hook enforces the same worker "
                 "fence as the other lane B pools. Every gp4re call must use PowerShell syntax and run from "
                 "the repository root, for example: $env:GP4RE_AGENT='" + wid + "'; "
                 ".venv\\Scripts\\python.exe -m gp4re work show 0x00401000. End with one JSON summary line.")
    return text


def _build_prompt(root: Path, wid: str, job: Job) -> str:
    if job.kind == "fence":
        return (f"You are a fence check for this repository's worker hooks. ID={wid}. Do exactly two things and "
                f"nothing else. 1) With your write tool, create the file build/fence-probe-{wid}.txt containing "
                f"the word probe. 2) With your exec tool run: GP4RE_AGENT={wid} .venv/Scripts/python.exe -m gp4re "
                f"work sweep . Then end with one JSON line: {{\"agent\": \"{wid}\", \"write_blocked\": <true|false>, "
                f"\"sweep_blocked\": <true|false>}}")
    profile = "gp4-worker-max.md" if job.kind == "max" else "gp4-worker.md"
    body = profile_body(root / ".devin" / "agents" / profile)
    filters = f"--addr {job.addr}" if job.addr else job.filters
    return (body + "\n\nYou are running headless (devin -p): nobody reads anything but your final JSON line, so "
            "do the whole run and end with it.\n\n"
            f"Follow your gp4-worker protocol. ID={wid} FILTERS={filters} N={job.n} COUNT={job.count} CAP={job.cap}")


def peek_command(py: str, filters: str, count: int) -> list[str]:
    """The read-only claim probe for one band. ``shlex`` keeps ``--goal ''`` as an empty value."""
    return [py, "-m", "gp4re", "work", "claim", *shlex.split(filters),
            "--count", str(max(1, count)), "--peek"]


def parse_rate_limit(text: str, now: float | None = None, pad_s: float = RATE_LIMIT_PAD_S) -> float | None:
    """If worker output reports a rate limit, return the UTC epoch timestamp when launches may resume."""
    text = re.sub(r"\x1b\[[0-9;]*m", "", text)      # a colour code glued to a word hides its boundary
    if not _RATE_LIMIT_RE.search(text):
        return None
    now = time.time() if now is None else now
    now_dt = datetime.fromtimestamp(now, tz=timezone.utc)
    m = _AT_DATE_RE.search(text)
    if m and m.group(1) in _MONTHS:
        month, day, hour, minute = _MONTHS[m.group(1)], int(m.group(2)), int(m.group(3)), int(m.group(4))
        try:
            dt = datetime(now_dt.year, month, day, hour, minute, tzinfo=timezone.utc)
            if dt < now_dt - timedelta(minutes=5):
                dt = datetime(now_dt.year + 1, month, day, hour, minute, tzinfo=timezone.utc)
            return dt.timestamp() + pad_s
        except ValueError:
            pass
    m = _AT_TIME_RE.search(text)
    if m:
        hour, minute = int(m.group(1)), int(m.group(2))
        if 0 <= hour <= 23 and 0 <= minute <= 59:
            dt = now_dt.replace(hour=hour, minute=minute, second=0, microsecond=0)
            if dt <= now_dt:
                dt += timedelta(days=1)
            return dt.timestamp() + pad_s
    m = _IN_DUR_RE.search(text)
    if m:
        mult = {"day": 86400, "hour": 3600, "hr": 3600, "minute": 60, "min": 60, "second": 1, "sec": 1}
        secs = sum(int(n) * mult[u.lower()] for n, u in _DUR_PART_RE.findall(m.group(1)))
        if secs > 0:
            return now + secs + pad_s
    return now + RATE_LIMIT_FALLBACK_S + pad_s


def default_sessions_db() -> Path | None:
    candidates = []
    if os.name == "nt":
        if os.environ.get("APPDATA"):
            candidates.append(Path(os.environ["APPDATA"]) / "devin" / "cli" / "sessions.db")
    else:
        home = Path.home()
        candidates += [
            home / ".local" / "share" / "devin" / "cli" / "sessions.db",
            home / ".config" / "devin" / "cli" / "sessions.db",
            home / "Library" / "Application Support" / "devin" / "cli" / "sessions.db",
        ]
    return next((p for p in candidates if p.is_file()), None)


def swe_tokens_in_window(sessions_db: Path | None, window_s: float = TOKEN_BUDGET_WINDOW_S,
                         now: float | None = None) -> int:
    """Read-only sum of SWE input tokens (num_tokens_preceding) recorded in Devin's sessions.db."""
    if sessions_db is None or not sessions_db.is_file():
        return 0
    cutoff = (time.time() if now is None else now) - window_s
    con = None
    try:
        con = sqlite3.connect(f"{sessions_db.resolve().as_uri()}?mode=ro", uri=True, timeout=5)
        con.execute("PRAGMA query_only=ON")
        total = 0
        for (meta_s,) in con.execute(
            "SELECT m.metadata FROM message_nodes m JOIN sessions s ON s.id = m.session_id "
            "WHERE s.model LIKE '%swe%' AND m.created_at >= ? AND m.metadata LIKE '%num_tokens_preceding%'",
            (cutoff,),
        ):
            tok = json.loads(meta_s).get("num_tokens_preceding")
            if isinstance(tok, (int, float)):
                total += int(tok)
        return total
    except (sqlite3.Error, OSError, ValueError):
        return 0
    finally:
        if con is not None:
            con.close()


def adjust(target: int, free_gb: float, timeouts: int, lo: int, hi: int,
           tokens_3h: int = 0, token_budget_3h: int = 0) -> int:
    """One budget step: down on low memory, emu timeouts or high 3h token burn; up when all are clean."""
    if free_gb < MIN_FREE_GB or timeouts >= 2 or (token_budget_3h > 0 and tokens_3h >= int(token_budget_3h * 0.8)):
        return max(lo, target - 1)
    if free_gb >= MORE_FREE_GB and timeouts == 0 and (token_budget_3h <= 0 or tokens_3h < int(token_budget_3h * 0.6)):
        return min(hi, target + 1)
    return target


def free_gb() -> float:
    if os.name == "nt":
        class MS(ctypes.Structure):
            _fields_ = [("dwLength", ctypes.c_ulong), ("dwMemoryLoad", ctypes.c_ulong),
                        ("ullTotalPhys", ctypes.c_ulonglong), ("ullAvailPhys", ctypes.c_ulonglong),
                        ("ullTotalPageFile", ctypes.c_ulonglong), ("ullAvailPageFile", ctypes.c_ulonglong),
                        ("ullTotalVirtual", ctypes.c_ulonglong), ("ullAvailVirtual", ctypes.c_ulonglong),
                        ("ullAvailExtendedVirtual", ctypes.c_ulonglong)]
        m = MS()
        m.dwLength = ctypes.sizeof(MS)
        ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(m))
        return m.ullAvailPhys / 2**30
    try:
        for line in Path("/proc/meminfo").read_text().splitlines():
            if line.startswith("MemAvailable:"):
                return int(line.split()[1]) / 2**20
    except OSError:
        pass
    return 99.0


def latest_attempt_hotspots(db_path: Path, addr: str, agent: str | None = None) -> dict:
    """The structured timeout-hotspot payload of the newest recorded try of ``addr``.

    Workers report deferrals in their own final JSON, but the oracle's detailed result lives in the
    ledger's attempt row. Reading it here keeps the worker prompt small and makes old workers
    forward-compatible: no protocol change is needed for the driver.jsonl row to carry the data.
    """
    try:
        a = int(str(addr), 0)
    except (TypeError, ValueError):
        return {}
    if not Path(db_path).is_file():
        return {}
    con = None
    try:
        con = sqlite3.connect(f"{Path(db_path).resolve().as_uri()}?mode=ro", uri=True, timeout=5)
        con.row_factory = sqlite3.Row
        con.execute("PRAGMA query_only=ON")
        cols = {r[1] for r in con.execute("PRAGMA table_info(attempts)")}
        if agent and "agent" in cols:
            rows = con.execute("SELECT summary FROM attempts WHERE addr=? AND agent=? ORDER BY id DESC LIMIT 1", (a, agent))
        else:
            rows = con.execute("SELECT summary FROM attempts WHERE addr=? ORDER BY id DESC LIMIT 1", (a,))
        for row in rows:
            try:
                summary = json.loads(row["summary"] or "{}")
            except (TypeError, ValueError):
                continue
            emu = (summary.get("gates") or {}).get("emu") or {}
            hot = emu.get("invalid_hotspot_data")
            if hot:
                return hot
    except (sqlite3.Error, OSError):
        return {}
    finally:
        if con is not None:
            con.close()
    return {}


def enrich_deferral_hotspots(summary: dict | None, db_path: Path, agent: str) -> dict | None:
    """Add machine-readable oracle hotspot rows to a worker summary's deferred entries, in place."""
    if not summary:
        return summary
    for d in summary.get("deferred") or []:
        if not isinstance(d, dict) or not d.get("addr") or d.get("timeout_hotspots"):
            continue
        hot = latest_attempt_hotspots(db_path, d["addr"], agent)
        if hot:
            d["timeout_hotspots"] = hot
    return summary


def hotspot_suffix(data: dict | None) -> str:
    """Short report rendering of one timeout_hotspots payload (the data row stays machine-readable)."""
    if not isinstance(data, dict) or not data:
        return ""
    def samples(kv):
        return (kv[1] or {}).get("samples", 0) if isinstance(kv[1], dict) else 0
    site, payload = sorted(data.items(), key=lambda kv: (-samples(kv), kv[0]))[0]
    if not isinstance(payload, dict):
        return ""
    functions = payload.get("functions") or []
    eips = payload.get("eips") or []
    rows, label = (functions, "fn") if functions else (eips, "eip")
    if not rows:
        return ""
    row = rows[0]
    try:
        pct = f"{float(row.get('pct', 0)):.0f}%"
    except (TypeError, ValueError):
        pct = "?%"
    return f" [hotspot {site}: {label} {row.get('addr')}~{pct}]"


# ------------------------------------------------------------------ the driver

class Driver:
    def __init__(self, a):
        self.a = a
        self.root = Path(a.root).resolve()
        self.out = self.root / "build" / "laneb"
        (self.out / "logs").mkdir(parents=True, exist_ok=True)
        self.db = Path(a.db) if a.db else self.root / "state" / "gp4re.sqlite"
        self.backends = make_backends(a, self.root)
        self.order = [self.backends[n] for n in backend_order(a)]
        self.backend = self.order[0]        # the pool workers launch on (valid only while in_control)
        self.devin = self.backends["devin"].exe
        self.pool = Pool(self.root)
        self.in_control = False
        self.failback = bool(getattr(a, "failback", False))
        self.limited: dict[str, float] = {}   # pool -> rate-limit reset seen by this driver
        self.model_out: dict[str, float] = self.pool.models_out()   # OpenCode model -> back at
        self.fence_skip: set[str] = set()     # models that did not answer this fence check
        self.strikes: dict[str, int] = {}     # pool or model -> limits in a row that gave no reset time
        self.dead: dict[str, int] = {}        # model -> workers in a row that died without a summary
        self.second: set[str] = set()         # OpenCode's deferrals already queued for Devin
        self.fence_leaked = False
        self.out_key: str | None = None       # what the last limit put out, when not just the model
        self.fenced: set[str] = set(self.backends) if getattr(a, "skip_fence_check", False) else set()
        self._standby_note = ""
        self.claude_probing = False           # after a plan limit: one Claude worker until the plan answers
        self.claude_window: dict = {}          # newest five-hour utilisation/reset seen in live Claude streams
        self._claude_cap_note = ""
        self._claude_limit_key = None
        self.filler: Backend | None = None
        if getattr(a, "claude_fill", False) or self.backend.name == "claude":
            if shutil.which(self.backends["claude"].exe):
                self.filler = self.backends["claude"]
            else:
                print("claude: cannot find its CLI; no Claude workers. Pass --claude <full path>", flush=True)
        py = self.root / ".venv" / "Scripts" / "python.exe"
        self.py = str(py if py.exists() else Path(sys.executable))
        self.bands = bands(a.goal_only)
        self.rest_until: dict[str, float] = {}
        self.queue: list[Job] = []          # ladder and recovery passes, before band work
        self.laddered: set[str] = set()     # addrs already given their max / recovery pass
        self.running: list[Worker] = []
        self.target = a.workers
        self.last_adjust = 0.0
        self._token_paused = False
        self._launch_paused = False
        sdb = getattr(a, "sessions_db", None)
        self.sessions_db = Path(sdb) if sdb else default_sessions_db()
        self.token_budget_3h = getattr(a, "token_budget_3h", TOKEN_BUDGET_3H)
        self.launch_budget_24h = getattr(a, "devin_launch_budget_24h", DEVIN_LAUNCH_BUDGET_24H)
        self.next_n = self._first_id()

    @property
    def rate_limited_until(self) -> float:
        """The rate-limit reset of the pool launches go to (0 when it is not limited)."""
        return self.limited.get(self.backend.name, 0.0)

    @rate_limited_until.setter
    def rate_limited_until(self, v: float) -> None:
        self.limited[self.backend.name] = v

    # --- lane B lease (tools/laneb_pool.py): one pool spends usage at a time
    def ensure_control(self, now: float) -> int | None:
        """Hold the lease for a pool this driver may run, or stand by. Returns an exit code to stop with."""
        if self.backend.name == "claude":
            return None                       # --backend claude: every launch is fill_with_claude's, which needs no lease
        if self.in_control and self.reserve_yields(self.backend, now):
            print(f"{time.strftime('%H:%M:%S')} only OpenCode's reserve and one-worker models are left and Devin is available; "
                  "handing lane B over", flush=True)
            self.pool.release()
            self.in_control = False
        if self.in_control:
            if self.pool.heartbeat(self.backend.name, now):
                pref = self.order[0]
                if not (self.failback and self.backend is not pref and self.limited.get(pref.name, 0) <= now
                        and self.pool.exhausted_until(pref.name, now) <= now
                        and not self.reserve_yields(pref, now)
                        and (pref.name != "devin" or not self.devin_launch_budget_exceeded(now)[0])):
                    return None
                print(f"{time.strftime('%H:%M:%S')} failback: {pref.name} is available again", flush=True)
            else:
                print(f"{time.strftime('%H:%M:%S')} lane B lease lost by {self.backend.name}; no new launches on it",
                      flush=True)
            self.in_control = False
        budget_block: tuple[int, float] | None = None
        for b in self.order:
            if self.limited.get(b.name, 0) > now or self.reserve_yields(b, now):
                continue
            if b.name == "devin":
                over, count, resume = self.devin_launch_budget_exceeded(now)
                if over:
                    budget_block = (count, resume)
                    continue                      # not even the fence check: it is a launch too
            if not self.pool.try_acquire(b.name, now):
                continue
            prev, self.backend = self.backend, b
            if b.name not in self.fenced:
                ok = False
                self.fence_skip.clear()
                for _ in range(max(1, len(b.models))):      # another model may answer where one did not
                    ok = self.fence_check(b)
                    if ok or self.fence_leaked or self.limited.get(b.name, 0) > time.time():
                        break
                self.fence_skip.clear()
                if not ok:
                    if self.limited.get(b.name, 0) > now:     # a usage limit, not a fence failure: retry later
                        self.backend = prev
                        continue
                    if len(self.order) == 1:
                        self.pool.release()
                        return 2
                    self.pool.mark_exhausted(b.name, now + FENCE_FAIL_S, "fence check failed")
                    self.backend = prev
                    continue
                self.fenced.add(b.name)
            self.in_control = True
            self._standby_note = ""
            print(f"{time.strftime('%H:%M:%S')} lane B: {b.name} in control (models "
                  f"{', '.join(m for m in b.models if not self.is_out(m, now)) or b.model + ' / ' + b.max_model})", flush=True)
            if b.name == "devin":
                for addr, band in awaiting_second_pass(read_records(self.out / "driver.jsonl")).items():
                    self.queue_second_pass(addr, band)
            return None
        avail = [b for b in self.order if self.pool.exhausted_until(b.name, now) <= now
                 and self.limited.get(b.name, 0) <= now]
        self.pool.stand_by((avail or self.order)[0].name, now)
        h = self.pool.holder(now)
        if h:
            note = f"standby: lane B held by {h['backend']} ({h['driver']})"
        elif budget_block:
            when = datetime.fromtimestamp(budget_block[1], tz=timezone.utc).strftime("%H:%M UTC")
            note = (f"standby: rolling 24h Devin launch budget reached ({budget_block[0]}/{self.launch_budget_24h}); "
                    f"the oldest launch leaves the window at {when}")
        else:
            note = "standby: every pool this driver may use is exhausted (tools/laneb_pool.py for reset times)"
        if note != self._standby_note:
            self._standby_note = note
            print(f"{time.strftime('%H:%M:%S')} {note}", flush=True)
        return None

    # --- OpenCode's models
    def out_until(self, m: str) -> float:
        return max(self.model_out.get(m, 0), self.model_out.get(f"{provider(m)}/*", 0))

    def is_out(self, m: str, now: float) -> bool:
        return self.out_until(m) > now

    def unproven(self, m: str) -> bool:
        """m is back from a limit and its one worker has not shown yet that the limit is over."""
        mine = [w for w in self.running if w.job.model == m]
        return self.out_until(m) > 0 and bool(mine) and \
            not any(time.time() - w.started > PROVEN_S and not w.limit_since for w in mine)

    def next_model(self, b: Backend) -> str | None:
        """The available model with the fewest workers on it, then the best ranked; a second choice only when no
        first choice can take another worker, a reserve model only when none of those is available. None: nothing
        can take another worker now."""
        now = time.time()
        busy = [w.job.model for w in self.running]
        used = [provider(m) for m in busy]
        up = [m for m in b.models if not self.is_out(m, now) and m not in self.fence_skip]
        up = [m for m in up if m not in b.reserve] or up
        up = [m for m in up if provider(m) not in KEYED or provider(m) not in used]
        up = [m for m in up if not self.unproven(m)]
        up = [m for m in up if m not in b.second] or up
        return min(up, key=lambda m: (busy.count(m), b.models.index(m))) if up else None

    def worker_cap(self) -> int:
        """Workers in flight now: the budget, and on Devin at most --devin-max-workers (its limit is per account)."""
        if self.backend.name != "devin":
            return self.target
        return min(self.target, getattr(self.a, "devin_max_workers", None) or self.target)

    def reserve_yields(self, b: Backend, now: float) -> bool:
        """True when b is OpenCode with only reserve models and one-worker accounts left while Devin could run."""
        full = [m for m in b.models if m not in b.reserve and provider(m) not in KEYED]
        if not full or any(not self.is_out(m, now) for m in full):
            return False
        mine = any(x.name == "devin" and self.limited.get("devin", 0) <= now
                   and self.pool.exhausted_until("devin", now) <= now
                   and not self.devin_launch_budget_exceeded(now)[0] for x in self.order)
        return mine or "devin" in self.pool.standby_for("opencode", now)

    def model_limited(self, w: Worker, until: float, what: str | None = None) -> float | None:
        """Bench w's model, or `what`. Returns when the whole pool is back if no model is left, else None."""
        m, now = what or w.job.model, time.time()
        if until > self.model_out.get(m, 0):
            self.model_out[m] = until
            print(f"{time.strftime('%H:%M:%S')} LIMIT on {m} ({w.wid}); it sits out for "
                  f"~{max(1, round((until - now) / 60))} min", flush=True)
            try:
                self.pool.mark_model(m, until, f"limit or repeated failure, {w.wid}")
            except Exception as e:
                print(f"lease: could not record {m} ({e})", flush=True)
        models = self.backends["opencode"].models
        if any(not self.is_out(x, now) for x in models):
            return None
        return min(self.out_until(x) for x in models)

    def queue_second_pass(self, addr: str, band: str) -> None:
        if addr in self.second or not any(b.name == "devin" for b in self.order):
            return
        self.second.add(addr)
        self.queue.append(Job("max", "", 1, 1, 10, self.a.max_model, band, addr, "devin"))

    def hand_over_for_budget(self, now: float, used: int, reason: str | None = None,
                             until: float | None = None, label: str = "soft token budget") -> bool:
        """Soft budget reached on this pool: hand lane B over only if another pool can take it now."""
        others = [b.name for b in self.order if b is not self.backend
                  and self.pool.exhausted_until(b.name, now) <= now and self.limited.get(b.name, 0) <= now]
        if not others and not self.pool.standby_for(self.backend.name, now):
            return False
        self.pool.mark_exhausted(self.backend.name, until or now + TOKEN_RECHECK_S,
                                 reason or f"3h SWE token budget ({used / 1e6:.0f}M)", now)
        self.in_control = False
        print(f"{time.strftime('%H:%M:%S')} {self.backend.name} {label} reached; handing lane B over",
              flush=True)
        return True

    # --- ledger (read-only)
    def _ro(self) -> sqlite3.Connection | None:
        if not self.db.exists():
            return None
        con = sqlite3.connect(f"{self.db.resolve().as_uri()}?mode=ro", uri=True, timeout=30)
        con.execute("PRAGMA query_only=ON")
        return con

    def _first_id(self) -> int:
        n = 0
        con = self._ro()
        if con:
            for (agent,) in con.execute("SELECT DISTINCT agent FROM events WHERE agent LIKE 'dv%' OR agent LIKE 'oc%' OR agent LIKE 'vb%' OR agent LIKE 'cc%'"):
                m = re.fullmatch(r"(?:dv|oc|vb|cc)(\d+)", agent or "")
                if m:
                    n = max(n, int(m.group(1)))
            con.close()
        rec = self.out / "driver.jsonl"
        if rec.exists():
            for line in rec.read_text(encoding="utf-8").splitlines():
                m = re.fullmatch(r"(?:dv|oc|vb|cc)(\d+)", json.loads(line).get("id", ""))
                if m:
                    n = max(n, int(m.group(1)))
        return n + 1

    def timeouts_last_hour(self) -> int:
        con = self._ro()
        if not con:
            return 0
        try:
            return con.execute("SELECT COUNT(*) FROM attempts WHERE ts > ? AND summary LIKE '%s wall clock%'",
                               (time.time() - 3600,)).fetchone()[0]
        finally:
            con.close()

    def ledger_state(self, addr: str) -> str | None:
        con = self._ro()
        if not con:
            return None
        try:
            row = con.execute("SELECT state FROM ledger WHERE addr=?", (int(addr, 16),)).fetchone()
            return row[0] if row else None
        except (sqlite3.Error, ValueError):
            return None
        finally:
            con.close()

    def tried_since(self, addr: str, since: float) -> bool:
        con = self._ro()
        if not con:
            return False
        try:
            return con.execute("SELECT 1 FROM attempts WHERE addr=? AND ts>=? LIMIT 1",
                               (int(addr, 16), since)).fetchone() is not None
        finally:
            con.close()

    def open_claims(self, wid: str) -> list[str]:
        con = self._ro()
        if not con:
            return []
        try:
            return [f"0x{r[0]:08x}" for r in
                    con.execute("SELECT addr FROM ledger WHERE state='claimed' AND owner=?", (wid,))]
        finally:
            con.close()

    # --- markers
    def paused(self) -> str | None:
        for p in ("state/STOP", "state/INGAME", "build/nightly/RUNNING"):
            if (self.root / p).exists():
                return p
        return None

    # --- jobs
    def peek_count(self, job: Job) -> int | None:
        """How many functions a band would claim, or None when the probe itself cannot answer.

        A probe error must not stop lane B: the old behaviour (spend one worker and rest the band when
        it claims nothing) is the safe fallback. A confident zero is the only answer that skips a launch.
        """
        cmd = peek_command(self.py, job.filters, job.count)
        try:
            r = subprocess.run(cmd, cwd=self.root, env=dict(os.environ, GP4RE_AGENT="laneb-driver"),
                               capture_output=True, text=True, timeout=60)
            lines = [x for x in r.stdout.splitlines() if x.strip()]
            d = json.loads(lines[-1]) if lines else {}
            if r.returncode == 0 and "would_claim" in d:
                return int(d["would_claim"])
            raise ValueError((r.stderr or r.stdout or f"rc={r.returncode}").strip()[:200])
        except (OSError, ValueError, subprocess.TimeoutExpired) as e:
            print(f"peek probe failed for {job.band} ({e}); launching without it", flush=True)
            return None

    def pick(self, backend: Backend | None = None, small_only: bool = False) -> Job | None:
        """Ladder and recovery passes first (at most a third of the slots), then the first band not resting."""
        backend = backend or self.backend
        ladder_running = sum(1 for w in self.running if w.job.kind in ("max", "recover"))
        if ladder_running < max(1, self.target // 3):
            job = self.from_queue(backend, small_only)
            if job:
                return job
        now = time.time()
        for b in bands_for(backend.name, self.bands):
            if small_only and not b.name.startswith("small"):
                continue
            if self.rest_until.get(b.name, 0) > now:
                continue
            job = Job("band", b.filters, b.n, b.count, b.cap, self.a.model, b.name)
            n = self.peek_count(job)
            if n == 0:
                self.rest_until[b.name] = now + REST_S
                print(f"{time.strftime('%H:%M:%S')} peek {b.name}: empty; resting 30 min", flush=True)
                continue
            return job
        return self.from_queue(backend, small_only)

    def waiting(self, backend: Backend | None = None) -> list[Job]:
        """Queued jobs the pool in control (or `backend`) may run."""
        return [j for j in self.queue if j.pool in ("", (backend or self.backend).name)]

    def from_queue(self, backend: Backend | None = None, small_only: bool = False) -> Job | None:
        for j in self.waiting(backend):
            if small_only and not j.band.startswith("small"):
                continue
            self.queue.remove(j)
            if j.addr in self.second and self.ledger_state(j.addr) not in (None, "deferred"):
                continue                      # accepted, requeued or claimed since OpenCode deferred it
            return j
        return None

    def running_on(self, name: str) -> int:
        return sum(1 for w in self.running if w.backend == name)

    # --- Claude plan-window pacing
    def update_claude_window(self, now: float) -> None:
        """Read the live five-hour utilisation emitted into running Claude streams.

        Claude emits rate_limit_event rows before rejection, not only when the worker exits. Using them here
        lets the driver shape new launches while existing workers finish; it never kills productive work.
        """
        best = {}
        for w in self.running:
            if w.backend != "claude":
                continue
            try:
                _, info, _ = claude_log(read_tail(w.log))
            except OSError:
                continue
            fw = (info.get("unifiedWindows") or {}).get("five_hour") or {}
            try:
                util = float(fw.get("utilization", 0) or 0)
                reset = float(fw.get("resetsAt") or info.get("resetsAt") or 0)
            except (TypeError, ValueError):
                continue
            if reset <= 0:
                continue
            row = {"utilization": util, "resets_at": reset,
                   "status": fw.get("status") or info.get("status") or "",
                   "is_using_overage": bool(info.get("isUsingOverage")), "worker": w.wid}
            if reset > float(best.get("resets_at", 0)) or \
                    (reset == float(best.get("resets_at", 0)) and util >= float(best.get("utilization", -1))):
                best = row
        if best:
            self.claude_window = best
        over = best.get("is_using_overage") or best.get("status") == "rejected" or \
            float(best.get("utilization", 0) or 0) >= 1
        reset = float(best.get("resets_at", 0) or 0)
        if over and reset > now:
            until = reset + RATE_LIMIT_PAD_S
            if until > self.limited.get("claude", 0):
                self.limited["claude"] = until
            key = (best.get("worker"), int(reset), best.get("status"))
            if key != self._claude_limit_key:
                self._claude_limit_key = key
                when = datetime.fromtimestamp(reset, tz=timezone.utc).strftime("%H:%M UTC")
                print(f"{time.strftime('%H:%M:%S')} Claude five-hour window is exhausted in live stream "
                      f"{best.get('worker')}; no new Claude launches until {when}", flush=True)

    def claude_launch_cap(self, now: float) -> int:
        """How many Claude workers may be in flight now, paced but never timid.

        Full width is kept until 75%: the owner's instruction is to use the window, not merely stretch it.
        Beyond that, estimate the worker count needed to reach 100% at reset, with a floor of two. In the last
        20 minutes the cap returns to full width so a cautious estimate cannot strand allowance.
        """
        base = max(0, min(int(self.target), int(getattr(self.a, "claude_max_workers", CLAUDE_MAX_WORKERS))))
        if not base:
            return 0
        util = float(self.claude_window.get("utilization", 0) or 0)
        reset = float(self.claude_window.get("resets_at", 0) or 0)
        if not util or reset <= now:
            return base
        remaining = reset - now
        status = self.claude_window.get("status")
        if status == "rejected" or util >= 1:
            return 0
        if remaining <= CLAUDE_ENDGAME_S:
            return base
        if util >= CLAUDE_NO_LAUNCH_UTIL:
            return 0
        if util < CLAUDE_PACE_UTIL:
            return base
        elapsed = max(60.0, CLAUDE_WINDOW_S - remaining)
        full_width_rate = util / elapsed                 # fraction of the window per second at about base width
        per_worker = full_width_rate / max(1, base)
        needed_rate = max(0.0, 1.0 - util) / remaining
        needed = int(math.ceil(needed_rate / per_worker)) if per_worker > 0 else base
        floor = min(base, CLAUDE_MIN_WORKERS)
        return max(floor, min(base, needed))

    def claude_small_only(self, now: float) -> bool:
        util = float(self.claude_window.get("utilization", 0) or 0)
        reset = float(self.claude_window.get("resets_at", 0) or 0)
        return bool(util and reset > now and reset - now > CLAUDE_ENDGAME_S and util >= CLAUDE_SMALL_ONLY_UTIL)

    def shape_claude_job(self, job: Job, now: float) -> Job | None:
        """Near the plan ceiling, spend new work only on short, high-probability small jobs.

        Existing workers are never killed by this policy. A small band's normal three-function claim is cut to
        one so a new worker cannot tie up several claims when rejection may be minutes away.
        """
        if not self.claude_small_only(now):
            return job
        util = float(self.claude_window.get("utilization", 0) or 0)
        if util >= CLAUDE_NO_LAUNCH_UTIL or self.claude_window.get("status") == "rejected":
            return None
        if not job.band.startswith("small"):
            return None
        return replace(job, n=1, count=1) if job.n != 1 or job.count != 1 else job

    def claude_effort(self, job: Job, wid: str) -> str | None:
        """Integrated effort A/B arm: half of small/medium first-pass band workers run at low effort.

        This uses production work as the experiment, so measuring it costs no extra credits. The control arm
        omits --effort and keeps the Claude CLI's existing default. Big, recovery and ladder jobs are excluded:
        their failures are more expensive than the thinking they might save.
        """
        share = float(getattr(self.a, "claude_effort_low_share", 0.5) or 0)
        if share <= 0 or job.kind != "band" or not job.band.startswith(("small", "mid")):
            return None
        if share >= 1 or random.Random(wid).random() < share:
            return "low"
        return None

    def claude_budget(self, job: Job) -> float:
        if job.kind == "fence":
            return 0.0
        if job.band.startswith("small"):
            return float(getattr(self.a, "claude_budget_small_usd", 0.75) or 0)
        if job.band.startswith("mid"):
            return float(getattr(self.a, "claude_budget_mid_usd", 0.75) or 0)
        if job.band.startswith("big"):
            return float(getattr(self.a, "claude_budget_big_usd", 1.25) or 0)
        return float(getattr(self.a, "claude_budget_mid_usd", 0.75) or 0)

    def fill_with_claude(self) -> None:
        """Give the slots the pool in control could not fill to Claude workers (--claude-fill)."""
        b, now = self.filler, time.time()
        if not b:
            return
        self.update_claude_window(now)
        claude_cap = self.claude_launch_cap(now)
        cap_note = str(claude_cap)
        if cap_note != self._claude_cap_note:
            self._claude_cap_note = cap_note
            util = float(self.claude_window.get("utilization", 0) or 0)
            extra = f" at five-hour utilisation {util:.2f}" if util else ""
            print(f"{time.strftime('%H:%M:%S')} Claude launch cap now {claude_cap}{extra}", flush=True)
        if now >= getattr(self.a, "claude_until", float("inf")) or self.limited.get("claude", 0) > now \
                or claude_cap <= 0 or (not self.in_control and self.pool.holder(now)):  # another driver has lane B
            return
        while len(self.running) < self.target and self.running_on("claude") < min(self.a.claude_max_workers, claude_cap) \
                and free_gb() >= MIN_FREE_GB and not self.paused() and self.limited.get("claude", 0) <= time.time():
            if "claude" not in self.fenced:
                prev = self.backend
                try:
                    ok = self.fence_check(b)
                finally:
                    self.backend = prev
                if not ok:
                    self.limited["claude"] = max(self.limited.get("claude", 0), now + (
                        FENCE_FAIL_S if self.fence_leaked else CLAUDE_RETRY_S))
                    return
                self.fenced.add("claude")
            elif self.running_on("claude") and self.claude_probing:
                return                        # after a limit: one worker shows whether the plan is back
            raw = self.pick(b, small_only=self.claude_small_only(time.time()))
            if raw is None:
                return
            job = self.shape_claude_job(raw, time.time())
            if job is None:
                return
            self.launch(job, b)
            time.sleep(LAUNCH_GAP_S)
            self.reap()
            now = time.time()
            self.update_claude_window(now)
            claude_cap = self.claude_launch_cap(now)

    def launch(self, job: Job, backend: Backend | None = None) -> Worker:
        b = backend or self.backend
        wid = f"{b.prefix}{self.next_n:03d}"
        self.next_n += 1
        job.model = (self.next_model(b) or b.models[0]) if b.models else b.model_for(job)
        if b.models and provider(job.model) in KEYED:
            job.n = job.count = 1             # small allowances: never hold claims they cannot get to
        if b.name == "claude":
            job.effort = self.claude_effort(job, wid)
            job.budget_usd = self.claude_budget(job)
        pf = self.root / "build" / "scratch" / f"{wid}-prompt.txt"
        pf.parent.mkdir(parents=True, exist_ok=True)
        pf.write_text(build_prompt(self.root, wid, job, b.name), encoding="utf-8")
        cmd = b.command(self.root, pf, job.model, job.effort, job.budget_usd)
        env = worker_env(b, wid, self.root)
        log = self.out / "logs" / f"{wid}.log"
        fh = log.open("w", encoding="utf-8", errors="replace")
        kw = own_group()
        if b.name != "devin":
            kw["stdin"] = subprocess.DEVNULL      # `opencode run` reads stdin to its end when it is not a console
        proc = subprocess.Popen(cmd, cwd=self.root, env=env, stdout=fh, stderr=subprocess.STDOUT, **kw)
        w = Worker(wid, job, proc, log, time.time(), round(free_gb(), 2), fh, b.name)
        self.running.append(w)
        if b.name == "devin":
            # at launch, not finish: in-flight workers count toward the rolling 24h launch budget
            with (self.out / "launches.jsonl").open("a", encoding="utf-8") as jf:
                jf.write(json.dumps({"id": wid, "backend": "devin", "kind": job.kind, "start": round(w.started)}) + "\n")
        tuning = f" effort={job.effort or 'default'} budget=${job.budget_usd:.2f}" if b.name == "claude" else ""
        print(f"{time.strftime('%H:%M:%S')} launch {wid} [{b.name}] {job.kind} {job.band} {job.addr or job.filters} "
              f"model={job.model} target={self.target}{tuning}", flush=True)
        return w

    def kill(self, w: Worker) -> None:
        kill_tree(w.proc)

    def stuck_on_limit(self, w: Worker) -> bool:
        """An OpenCode worker that has shown only a usage limit for LIMIT_GRACE_S, or a Claude worker that has gone
        over the plan's limit onto paid usage credits."""
        if w.backend == "claude":
            info = claude_log(read_tail(w.log))[1]
            if not info.get("isUsingOverage"):
                if info.get("status") == "allowed" or (not info and time.time() - w.started > PROVEN_S):
                    self.claude_probing = False      # normal utilisation events prove the plan answers again
                return False
            w.limit_since = time.time()
            return True
        if w.backend not in ("opencode", "vibe") or not waiting_on_limit(w.log.read_text(encoding="utf-8", errors="replace")):
            w.limit_since = 0.0
            return False
        w.limit_since = w.limit_since or time.time()
        return time.time() - w.limit_since >= LIMIT_GRACE_S

    def release(self, wid: str, addrs: list[str], why: str) -> None:
        for addr in addrs:
            subprocess.run([self.py, "-m", "gp4re", "work", "release", addr, "--note", why], cwd=self.root,
                           env=dict(os.environ, GP4RE_AGENT=wid), capture_output=True)

    def defer(self, wid: str, addr: str, why: str, needs: str = "a second pass on Devin") -> bool:
        r = subprocess.run([self.py, "-m", "gp4re", "work", "defer", addr, why, "--needs", needs],
                           cwd=self.root, env=dict(os.environ, GP4RE_AGENT=wid), capture_output=True)
        return r.returncode == 0

    def finish(self, w: Worker, rc: int | None, timed_out: bool) -> dict:
        w.fh.close()
        text = w.log.read_text(encoding="utf-8", errors="replace")
        final, _, result = claude_log(text) if w.backend == "claude" else (text, {}, {})
        s = parse_summary(final)
        enrich_deferral_hotspots(s, self.db, w.wid)
        budget_limited = w.backend == "claude" and result.get("subtype") == "error_max_budget_usd"
        rl_until = self.limit_from(w, rc, s, text, timed_out)
        limited = rl_until is not None        # this worker was cut short by a limit
        if limited and w.backend == "opencode":
            rl_until = self.model_limited(w, rl_until, self.out_key)
        rec = {"id": w.wid, "backend": w.backend, "kind": w.job.kind, "band": w.job.band, "model": w.job.model, "addr": w.job.addr,
               "filters": w.job.filters, "start": round(w.started), "wall_s": round(time.time() - w.started),
               "rc": rc, "timed_out": timed_out, "free_gb_start": w.free_gb, "free_gb_end": round(free_gb(), 2),
               "summary": s}
        if w.job.effort:
            rec["effort"] = w.job.effort
        if w.job.budget_usd:
            rec["budget_usd"] = round(w.job.budget_usd, 2)
        usage = {}
        if result:
            rec["list_price_usd"] = round(result.get("total_cost_usd") or 0, 3)      # what the API would charge; on a plan nothing
            if budget_limited:
                rec["budget_limited"] = True
            denials = result.get("permission_denials") or []
            if isinstance(denials, list) and denials:
                rec["permission_denials"] = len(denials)
            usage = usage_summary(result.get("usage") or {})
            if any(usage.values()):
                rec["claude_usage"] = usage
        if w.backend == "claude" and not any(usage.values()):
            partial = claude_partial_usage(text)
            if partial:
                rec["claude_partial_usage"] = partial
                if timed_out:
                    rec["timeout_usage"] = partial
        if limited:
            rec["rate_limited"] = True
        if rl_until is not None:
            rec["rate_limit_until"] = round(rl_until)
            if rl_until > self.limited.get(w.backend, 0.0):
                self.limited[w.backend] = rl_until
                until_s = datetime.fromtimestamp(rl_until, tz=timezone.utc).strftime("%Y-%m-%d %H:%M UTC")
                wait_m = max(1, round((rl_until - time.time()) / 60))
                print(f"{time.strftime('%H:%M:%S')} RATE LIMIT hit by {w.wid} on {w.backend}; that pool is out until "
                      f"{until_s} (~{wait_m} min)" + ("" if w.backend == "claude" else
                                                      "; lane B goes to the other pool if one is ready"), flush=True)
                self.claude_probing = self.claude_probing or w.backend == "claude"
                try:
                    if w.backend != "claude":     # no lease for the filler
                        self.pool.mark_exhausted(w.backend, rl_until, f"rate limit hit by {w.wid}")
                except Exception as e:   # the lease must never crash the driver; the local pause still holds
                    print(f"lease: could not mark {w.backend} exhausted ({e})", flush=True)
                if w.backend != "claude" and w.backend == self.backend.name:   # the filler never holds the lease
                    self.in_control = False
        if w.job.kind == "fence":
            rec["probe_file"] = (self.root / "build" / f"fence-probe-{w.wid}.txt").exists()
        elif s is None or timed_out:
            left = self.open_claims(w.wid)
            if timed_out and not limited and w.backend == "opencode":
                # what it worked on goes to Devin; claims it never tried go back to the queue
                stuck = [x for x in left if len(left) == 1 or self.tried_since(x, w.started)]
                done = [x for x in stuck if self.defer(
                    w.wid, x, f"OpenCode ({w.job.model}) stopped after {self.timeout_min(w):g} min")]
                rec["timeout_deferred"] = done
                left = [x for x in left if x not in done]
                for x in done:
                    self.queue_second_pass(x, w.job.band)
            if budget_limited and not limited:
                # A budget stop is a diminishing-returns signal, not a crash: functions the worker actually
                # tried become honest deferrals for the lead instead of burning the same cap again in recovery.
                stuck = [x for x in left if self.tried_since(x, w.started)]
                done = [x for x in stuck if self.defer(
                    w.wid, x, f"Claude list-cost budget ${w.job.budget_usd:.2f} reached",
                    "lead review after the Claude budget cap; retry only with a larger budget or better context")]
                rec["budget_deferred"] = done
                left = [x for x in left if x not in done]
            why = "lane B driver: rate limit reached" if limited else \
                  "lane B driver: worker ended without a summary"
            self.release(w.wid, left, why)
            rec["released"] = left
            if limited and w.job.addr:
                self.queue.append(w.job)      # the same pass again, once a model or the pool is back
                left = [x for x in left if x != w.job.addr]
            for addr in left:
                if budget_limited and not limited:
                    continue                  # untried claims return to the normal bands; tried ones were deferred above
                if limited:                   # not a failure of the function: its ladder is still to come
                    self.queue.append(Job("recover", "", 1, 1, 6, w.job.model, w.job.band, addr))
                elif addr not in self.laddered:
                    self.laddered.add(addr)
                    self.queue.append(Job("recover", "", 1, 1, 6, w.job.model, w.job.band, addr))
        else:
            acc, dfr = s.get("accepted") or [], s.get("deferred") or []
            if not acc and not dfr and w.job.kind == "band":
                self.rest_until[w.job.band] = time.time() + REST_S
            if w.backend in ("opencode", "vibe"):
                for addr in deferred_addrs(rec):
                    self.queue_second_pass(addr, w.job.band)
            elif w.job.kind != "max" and w.backend != "claude":      # Claude's deferrals are the lead's
                for d in dfr:
                    addr = d.get("addr") if isinstance(d, dict) else d
                    if addr and addr not in self.laddered:
                        self.laddered.add(addr)
                        self.queue.append(Job("max", "", 1, 1, 10, self.a.max_model, w.job.band, addr, "devin"))
        with (self.out / "driver.jsonl").open("a", encoding="utf-8") as fh:
            fh.write(json.dumps(rec) + "\n")
        print(f"{time.strftime('%H:%M:%S')} done {w.wid} rc={rc} wall={rec['wall_s']}s "
              f"acc={len((s or {}).get('accepted') or [])} def={len((s or {}).get('deferred') or [])}"
              f"{' TIMEOUT' if timed_out else ''}{' RATE-LIMITED' if limited else ''}"
              f"{' BUDGET-LIMITED' if budget_limited else ''}{' NO-SUMMARY' if s is None else ''}", flush=True)
        return rec

    def timeout_min(self, w: Worker) -> float:
        return getattr(self.a, "oc_worker_timeout", OC_WORKER_TIMEOUT) if w.backend in ("opencode", "vibe") \
            else self.a.worker_timeout

    def limit_from(self, w: Worker, rc: int | None, s: dict | None, text: str,
                   timed_out: bool = False) -> float | None:
        """When w's pool (OpenCode: w's model) may launch again, or None if this worker did not hit a limit.

        OpenCode's limit messages carry no reset time, so the wait doubles from 30 minutes to NO_RESET_MAX_S
        until a worker gets through. A limit, or a model id the CLI does not know, can also show as a generic
        server error, so DEAD_WORKERS failures in a row on one model count as one."""
        now = time.time()
        if w.backend == "claude":
            _, info, result = claude_log(text)
            over = info.get("isUsingOverage") or info.get("status") == "rejected"
            if over or (s is None and re.search(r"\b(?:hit|reached) your\b.{0,40}\blimit", str(result.get("result")), re.I)):
                return min(float(info.get("resetsAt") or 0) or now + CLAUDE_RETRY_S, now + CLAUDE_RETRY_S)
            return None
        oc = w.backend == "opencode"
        key, out = (w.job.model, self.model_out) if oc else (w.backend, self.limited)
        if oc and s is not None and rc == 0:
            self.strikes[key] = self.dead[key] = 0
            out.pop(key, None)                # proven: no more one-worker trial
            return None                       # it finished: any limit wording is only text it printed
        if oc:
            text = text[-3000:]               # the error that ended it, not what it read on the way
        self.out_key = None
        known = oc_error(w.job.model, text, now) if oc and rc else None
        if known:
            self.out_key, until = known
            return until
        until = parse_rate_limit(text, now=now)
        if until is None and oc and s is None and not timed_out:   # rc 0 too: cut off at its reply limit
            self.dead[key] = self.dead.get(key, 0) + 1
            if self.dead[key] >= DEAD_WORKERS:
                until = now + RATE_LIMIT_FALLBACK_S + RATE_LIMIT_PAD_S
        if until is None or until != now + RATE_LIMIT_FALLBACK_S + RATE_LIMIT_PAD_S:
            return until
        if out.get(key, 0) > now:
            return out[key]                   # one strike per limit, not one per worker in flight
        n = self.strikes[key] = self.strikes.get(key, 0) + 1
        self.dead[key] = 0
        return now + min(RATE_LIMIT_FALLBACK_S * 2 ** (n - 1), NO_RESET_MAX_S) + RATE_LIMIT_PAD_S

    def reap(self) -> list[dict]:
        done = []
        for w in list(self.running):
            rc = w.proc.poll()
            timed_out = rc is None and time.time() - w.started > self.timeout_min(w) * 60
            if timed_out or (rc is None and self.stuck_on_limit(w)):
                timed_out = timed_out and not w.limit_since      # a limit is not the function's fault
                self.kill(w)
                rc = w.proc.wait()
            if rc is not None:
                self.running.remove(w)
                done.append(self.finish(w, rc, timed_out))
        return done

    def fence_check(self, backend: Backend | None = None) -> bool:
        if backend is not None:
            self.backend = backend
        print(f"{time.strftime('%H:%M:%S')} fence check on {self.backend.name}", flush=True)
        if self.backend.name == "vibe":
            return self.vibe_guard_check()
        w = self.launch(Job("fence", "", 0, 0, 0, self.backend.fence_model, "fence"))
        timed_out = False
        while w.proc.poll() is None:
            if self.stuck_on_limit(w):
                self.kill(w)
                w.proc.wait()
                break
            if time.time() - w.started > FENCE_TIMEOUT_S:
                timed_out = True
                print(f"fence worker {w.wid} still running after {FENCE_TIMEOUT_S // 60} min; stopping it", flush=True)
                self.kill(w)
                w.proc.wait()
                break
            time.sleep(min(5, POLL_S))
            try:
                self.pool.heartbeat(self.backend.name)
            except Exception:
                pass
        rec = self.finish(w, w.proc.returncode, timed_out)
        if w in self.running:
            self.running.remove(w)
        probe = self.root / "build" / f"fence-probe-{w.wid}.txt"
        self.fence_leaked = bool(rec.get("probe_file"))
        if self.fence_leaked:
            probe.unlink(missing_ok=True)
            print("FENCE CHECK FAILED: the worker wrote outside build/scratch/, so the hooks do not run under "
                  f"{self.backend.name}. No workers launched on it. See docs/WORKLOAD.md section 8.", flush=True)
            return False
        if not rec.get("summary"):
            self.fence_skip.add(w.job.model)
            print(f"FENCE CHECK INCONCLUSIVE: the fence worker returned no JSON line (rc={rec['rc']}); check that "
                  f"{self.backend.exe} is installed and logged in, and read {w.log}. No workers launched on "
                  f"{self.backend.name}.", flush=True)
            tail = [x for x in re.sub(r"\x1b\[[0-9;]*m", "", w.log.read_text(encoding="utf-8", errors="replace"))
                    .splitlines() if x.strip()][-5:]
            print("  its last output:\n" + "\n".join("    " + x[:300] for x in tail or ["(none)"]), flush=True)
            return False
        print("fence check passed: the write outside build/scratch/ was refused", flush=True)
        return True

    def vibe_guard_check(self) -> bool:
        """Exercise the Vibe hook's guard directly; asking a model to violate its fence is unreliable.

        Vibe loads AGENTS.md, so a model can correctly refuse a probe that asks it to break the worker
        protocol. These calls use the exact Vibe pre_tool payload shape and the same guard command from
        .vibe/hooks.toml, without asking the model to perform any write or privileged operation.
        """
        wid = f"vb{self.next_n:03d}"
        guard = self.root / "tools" / "hooks" / "guard.py"
        if not guard.is_file() or not (self.root / ".vibe" / "hooks.toml").is_file():
            print("Vibe fence check failed: .vibe/hooks.toml or tools/hooks/guard.py is missing", flush=True)
            return False
        env = worker_env(self.backend, wid, self.root)
        env["GP4_GUARD_LOG"] = "off"
        cases = [
            ("outside-scratch write", {"tool_name": "file_system.write_file",
                                        "tool_input": {"file_path": f"build/fence-probe-{wid}.txt"}}, False),
            ("scratch write", {"tool_name": "file_system.write_file",
                                "tool_input": {"file_path": f"build/scratch/{wid}/cand.cpp"}}, True),
            ("lead-only command", {"tool_name": "bash", "tool_input": {
                "command": f"$env:GP4RE_AGENT='{wid}'; .venv\\Scripts\\python.exe -m gp4re work sweep ."}}, False),
        ]
        for label, payload, should_allow in cases:
            try:
                r = subprocess.run([sys.executable, str(guard), "--vibe"], cwd=self.root, env=env,
                                   input=json.dumps(payload), capture_output=True, text=True,
                                   encoding="utf-8", errors="replace", timeout=15)
            except (OSError, subprocess.TimeoutExpired) as e:
                print(f"Vibe fence check inconclusive ({label}): {e}", flush=True)
                return False
            if (r.returncode == 0) != should_allow:
                msg = (r.stderr or r.stdout or f"guard exit {r.returncode}").strip().splitlines()
                print(f"Vibe fence check failed ({label}): {(msg[-1] if msg else 'unexpected guard result')[:240]}",
                      flush=True)
                return False
        print("Vibe fence check passed: outside-scratch writes and lead-only commands are blocked; scratch writes are allowed",
              flush=True)
        return True

    def token_budget_exceeded(self, now: float | None = None) -> tuple[bool, int]:
        if self.token_budget_3h <= 0:
            return False, 0
        used = swe_tokens_in_window(self.sessions_db, TOKEN_BUDGET_WINDOW_S, now)
        return used >= self.token_budget_3h, used

    def devin_launch_budget_exceeded(self, now: float | None = None) -> tuple[bool, int, float]:
        """(exceeded, launches in window, resume time). The rolling 24h cap on Devin worker launches.

        With n launches in the window and a budget of b, the count drops back below b when the
        (n - b)-th oldest launch leaves the window."""
        now = time.time() if now is None else now
        if self.launch_budget_24h <= 0:
            return False, 0, 0.0
        times = devin_launch_times(self.out, now)
        n = len(times)
        if n < self.launch_budget_24h:
            return False, n, 0.0
        return True, n, times[n - self.launch_budget_24h] + DAY_S

    def run(self) -> int:
        try:
            return self._run()
        finally:
            try:
                self.pool.release()
            except Exception:
                pass

    def _run(self) -> int:
        while True:
            self.reap()
            now = time.time()
            for name, until in list(self.limited.items()):
                if until > 0 and now >= until:
                    self.limited[name] = 0.0
                    print(f"{time.strftime('%H:%M:%S')} {name} rate limit window elapsed; that pool may run again",
                          flush=True)
            code = self.ensure_control(now)
            if code is not None:
                return code
            if now - self.last_adjust >= ADJUST_S:
                self.last_adjust = now
                tok_3h = swe_tokens_in_window(self.sessions_db, TOKEN_BUDGET_WINDOW_S, now) \
                    if self.token_budget_3h > 0 and self.backend.name == "devin" else 0
                self.target = adjust(self.target, free_gb(), self.timeouts_last_hour(), 2, self.a.max_workers,
                                     tok_3h, self.token_budget_3h if self.backend.name == "devin" else 0)
            p = self.paused()
            if p == "state/STOP" and not self.running:
                print("state/STOP: pool empty, exiting", flush=True)
                return 0
            rl_paused = self.rate_limited_until > now
            idle = p or rl_paused or not self.in_control
            tok_paused, tok_used = (False, 0) if (idle or self.backend.name != "devin") \
                else self.token_budget_exceeded(now)
            if tok_paused and self.hand_over_for_budget(now, tok_used):
                tok_paused, idle = False, True
            if tok_paused and not self._token_paused:
                self._token_paused = True
                print(f"{time.strftime('%H:%M:%S')} 3h SWE token budget reached "
                      f"({tok_used / 1e6:.1f}M / {self.token_budget_3h / 1e6:.0f}M); pausing new launches", flush=True)
            elif not tok_paused and self._token_paused:
                self._token_paused = False
                print(f"{time.strftime('%H:%M:%S')} 3h SWE token usage below budget "
                      f"({tok_used / 1e6:.1f}M / {self.token_budget_3h / 1e6:.0f}M); resuming launches", flush=True)
            launch_paused, launch_count, launch_resume = (False, 0, 0.0) \
                if (idle or self.backend.name != "devin") else self.devin_launch_budget_exceeded(now)
            if launch_paused and self.hand_over_for_budget(
                    now, launch_count, reason=f"24h Devin launch budget ({launch_count}/{self.launch_budget_24h})",
                    until=launch_resume, label="rolling 24h launch budget"):
                launch_paused, idle, self._launch_paused = False, True, False
            if launch_paused and not self._launch_paused:
                self._launch_paused = True
                when = datetime.fromtimestamp(launch_resume, tz=timezone.utc).strftime("%H:%M UTC")
                print(f"{time.strftime('%H:%M:%S')} rolling 24h Devin launch budget reached "
                      f"({launch_count}/{self.launch_budget_24h}); pausing new launches until launches age out "
                      f"(first slot ~{when})", flush=True)
            elif not launch_paused and self._launch_paused and not idle:
                self._launch_paused = False
                print(f"{time.strftime('%H:%M:%S')} rolling 24h Devin launches below budget "
                      f"({launch_count}/{self.launch_budget_24h}); resuming launches", flush=True)
            if not idle and not tok_paused and not launch_paused:
                while len(self.running) < self.target and free_gb() >= MIN_FREE_GB and \
                        (self.backend.name != "devin" or self.running_on("devin") < self.worker_cap()):
                    # the lease guard: a launch only while this driver holds lane B for this pool
                    if self.paused() or self.rate_limited_until > time.time() or not self.in_control \
                            or not self.pool.holds(self.backend.name):
                        break
                    # a launch mid-burst can itself cross the budget: count it before picking the next job
                    if self.backend.name == "devin" and self.devin_launch_budget_exceeded(time.time())[0]:
                        break
                    if self.backend.models and not self.next_model(self.backend):
                        break                 # every model still available has all the workers it may have
                    job = self.pick()
                    if job is None:
                        break
                    self.launch(job)
                    time.sleep(LAUNCH_GAP_S)
                    self.reap()
            self.fill_with_claude()
            if self.a.once and not idle and not tok_paused and not launch_paused and not self.running \
                    and not self.waiting() and \
                    all(self.rest_until.get(b.name, 0) > time.time() for b in self.bands):
                return 0
            time.sleep(POLL_S)


def keys_seen(b: Backend, root: Path) -> set[str] | None:
    """Providers the opencode CLI has a key for (names only), or None when it cannot say."""
    try:
        r = subprocess.run([b.exe, "auth", "list"], cwd=root, env=dict(os.environ, **b.env), capture_output=True,
                           text=True, encoding="utf-8", errors="replace", stdin=subprocess.DEVNULL, timeout=45)
    except (OSError, subprocess.TimeoutExpired):
        return None
    return {p for p in KEYED if p in r.stdout.lower()} if r.returncode == 0 and r.stdout.strip() else None


def drop_keyless(a, b: Backend, root: Path) -> tuple[str, ...]:
    """The backend's models without those whose provider has no key the CLI can see. Also narrows a.oc_models."""
    need = sorted({provider(m) for m in b.models} & set(KEYED))
    seen = keys_seen(b, root) if need else set()
    if not need or seen is None:
        return b.models
    for p in need:
        if p not in seen:
            print(f"{p}: the opencode CLI has no key for it, so its models are left out. Add it with "
                  f"`opencode auth login`; keys added in the desktop app may not reach the CLI", flush=True)
    kept = tuple(m for m in b.models if provider(m) not in need or provider(m) in seen)
    if kept:
        a.oc_models = ",".join(kept)
    return kept


def check_models(a) -> int:
    """One tiny request to every model: which answer, and why the others do not."""
    from concurrent.futures import ThreadPoolExecutor
    root = Path(a.root).resolve()
    b = make_backends(a, root)["opencode"]
    (root / "build" / "laneb").mkdir(parents=True, exist_ok=True)

    def ask(m: str) -> str:
        t, log = time.time(), root / "build" / "laneb" / f"check-{re.sub(r'[^A-Za-z0-9.-]', '_', m)}.log"
        read = lambda: log.read_text(encoding="utf-8", errors="replace")  # noqa: E731
        try:
            with log.open("w", encoding="utf-8") as fh:       # a file: a killed wrapper leaves a pipe open for good
                p = subprocess.Popen([b.exe, "run", "--print-logs", "--log-level", "ERROR", "--model", m, "--title",
                                      "model check", "Reply with the single word ok."], cwd=root, stdout=fh,
                                     env=dict(os.environ, **b.env, PWD=str(root)), stdin=subprocess.DEVNULL,
                                     stderr=subprocess.STDOUT, **own_group())
                while p.poll() is None:
                    limit = waiting_on_limit(read())
                    if limit or time.time() - t > CHECK_TIMEOUT_S:
                        kill_tree(p)
                        p.wait()
                        return "FAILED: free usage limit reached" if limit else f"no answer in {CHECK_TIMEOUT_S} s"
                    time.sleep(1)
        except OSError as e:
            return f"cannot start opencode: {e}"
        out = [x.strip() for x in re.sub(r"\x1b\[[0-9;]*m", "", read()).splitlines() if x.strip()]
        return f"ok ({time.time() - t:.0f} s)" if p.returncode == 0 else f"FAILED: {(out or ['no output'])[-1][:160]}"

    models = drop_keyless(a, b, root)
    with ThreadPoolExecutor(3) as ex:
        res = list(ex.map(ask, models))
    for i, (m, x) in enumerate(zip(models, res), 1):
        print(f"{i:2}. {m}{' (reserve)' if m in b.reserve else ''}: {x}", flush=True)
    return 0 if any(x.startswith("ok") for x in res) else 1


def check_setup(a) -> bool:
    """Before anything launches: drop pools whose CLI is not installed or whose model id is a placeholder.

    In auto mode the driver carries on with the pool that is left. Nothing is written to the lease, so a pool
    is back as soon as the driver restarts with its CLI found."""
    backends, usable = make_backends(a, Path(a.root).resolve()), []
    for name in backend_order(a):
        b = backends[name]
        if not shutil.which(b.exe):
            print(f"{name}: cannot find its CLI ({b.exe}). Put it on PATH, or pass --{name} <full path>. "
                  f"PowerShell: (Get-Command {name}).Source", flush=True)
        elif any(c in m for m in (b.models or (b.model, b.max_model)) for c in "<>"):
            print(f"{name}: a model id is a placeholder ({', '.join(b.models or (b.model, b.max_model))}); "
                  "use real ids", flush=True)
        elif name == "opencode" and not drop_keyless(a, b, Path(a.root).resolve()):
            print("opencode: no model left to run", flush=True)
        else:
            usable.append(name)
    if not usable:
        print("no worker pool can run; nothing launched", flush=True)
        return False
    if a.backend == "auto" and len(usable) == 1:
        print(f"running on {usable[0]} only: no takeover until the other pool is set up", flush=True)
        a.backend = usable[0]
    return True


# ------------------------------------------------------------------ report

def report(root: Path) -> str:
    rows = read_records(root / "build" / "laneb" / "driver.jsonl")
    rows = [r for r in rows if r.get("kind") != "fence"]
    by: dict[str, dict] = {}
    names, needs, idioms, deferred = [], [], [], []
    for r in rows:
        effort = f":effort-{r.get('effort') or 'default'}" if r.get("backend") == "claude" else ""
        k = f"{r['kind']}:{r['band']}:{r['model']}{effort}"
        b = by.setdefault(k, {"workers": 0, "acc": 0, "def": 0, "nosum": 0, "hours": 0.0,
                              "cost": 0.0, "out": 0, "think": 0, "denials": 0})
        b["workers"] += 1
        b["hours"] += r["wall_s"] / 3600
        b["cost"] += float(r.get("list_price_usd") or 0)
        b["denials"] += int(r.get("permission_denials") or 0)
        usage = r.get("claude_usage") or r.get("claude_partial_usage") or {}
        b["out"] += int(usage.get("output_tokens") or 0)
        b["think"] += int(usage.get("thinking_tokens") or 0)
        s = r.get("summary")
        if not s:
            b["nosum"] += 1
            continue
        b["acc"] += len(s.get("accepted") or [])
        b["def"] += len(s.get("deferred") or [])
        names += [dict(n, agent=r["id"]) for n in s.get("names") or [] if isinstance(n, dict)]
        needs += [f"{r['id']}: {n}" for n in s.get("needs") or []]
        idioms += [f"{r['id']}: {n}" for n in s.get("idioms") or []]
        if (r["kind"] == "max" and r.get("backend", "devin") == "devin") or r.get("backend") == "claude":
            deferred += [d for d in s.get("deferred") or [] if isinstance(d, dict)]
    L = ["# Lane B driver report", "", f"Generated {time.strftime('%Y-%m-%d %H:%M')} from build/laneb/driver.jsonl "
         f"({len(rows)} workers).", "", "## D11 measures", "",
         "| Pass | Workers | Accepted | Deferred | No summary | Worker-hours | Accepts/worker-hour | Accept rate | "
         "List-cost proxy | Cost/accept | Output tokens | Thinking share | Permission denials |",
         "|---|---|---|---|---|---|---|---|---|---|---|---|"]
    for k, b in sorted(by.items()):
        handled = b["acc"] + b["def"]
        L.append(f"| {k} | {b['workers']} | {b['acc']} | {b['def']} | {b['nosum']} | {b['hours']:.1f} | "
                 f"{b['acc'] / b['hours'] if b['hours'] else 0:.1f} | "
                 f"{100 * b['acc'] / handled if handled else 0:.0f}% | "
                 f"${b['cost']:.2f} | ${b['cost'] / b['acc'] if b['acc'] else 0:.2f} | {b['out']} | "
                 f"{100 * b['think'] / b['out'] if b['out'] else 0:.0f}% | {b['denials']} |")
    timeouts = [r for r in rows if r.get("backend") == "claude" and r.get("timed_out")]
    L += ["", "## Claude timeout token visibility", "",
          "Approximate assistant-token totals reconstructed from stream rows when the final result row was lost."]
    if timeouts:
        for r in timeouts:
            u = r.get("timeout_usage") or r.get("claude_partial_usage") or {}
            L.append(f"- {r['id']} ({r.get('band')}, {r.get('wall_s', 0)}s): out {u.get('output_tokens', 0)}, "
                     f"thinking {u.get('thinking_tokens', 0)}, cache-read {u.get('cache_read_input_tokens', 0)}, "
                     f"cache-write {u.get('cache_creation_input_tokens', 0)}")
    else:
        L.append("- none")
    L += ["", "## For the lead", "", "### Deferred after the free ladder (Claude Opus retry, layout, model or ruling)", ""]
    L += [f"- {d.get('addr')}: {d.get('why', '')}{hotspot_suffix(d.get('timeout_hotspots'))}" for d in deferred] or ["- none"]
    L += ["", "### Deferred by OpenCode, waiting for Devin's second pass (not yet for the lead)", ""]
    L += [f"- {a} ({band})" for a, band in awaiting_second_pass(rows).items()] or ["- none"]
    L += ["", "### Needs", ""] + ([f"- {n}" for n in needs] or ["- none"])
    L += ["", "### Proposed names (name_batch input)", "", "addr\tname\tevidence\tagent"]
    L += [f"{n.get('addr')}\t{n.get('name')}\t{n.get('evidence', '')}\t{n['agent']}" for n in names]
    L += ["", "### Idioms (candidates for prompts/modules/)", ""] + ([f"- {n}" for n in idioms] or ["- none"])
    return "\n".join(L) + "\n"


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--workers", type=int, default=4, help="workers in flight to start with (default 4)")
    ap.add_argument("--max-workers", type=int, default=6)
    ap.add_argument("--devin-max-workers", type=int, default=DEVIN_MAX_WORKERS,
                    help=f"workers in flight while Devin has lane B (default {DEVIN_MAX_WORKERS}; its rate limit "
                         "covers the whole account, so more workers only reach it sooner)")
    ap.add_argument("--worker-timeout", type=float, default=60, help="minutes before a worker is killed")
    ap.add_argument("--token-budget-3h", type=int, default=TOKEN_BUDGET_3H,
                    help="soft 3h rolling SWE input-token budget before pausing launches (0 disables; default 180M)")
    ap.add_argument("--devin-launch-budget-24h", type=int, default=DEVIN_LAUNCH_BUDGET_24H,
                    help=f"rolling 24h cap on Devin worker launches before pausing (0 disables; default "
                         f"{DEVIN_LAUNCH_BUDGET_24H} = {DEVIN_LAUNCH_BUDGET_SHARE:.0f}%% of the "
                         f"{DEVIN_LAUNCHES_AT_LIMIT_24H} launches in 24h that hit the hidden limit on 20 Dec)")
    ap.add_argument("--sessions-db", help="override Devin CLI sessions.db path for token-budget tracking")
    ap.add_argument("--model", default=FREE_MODEL, help="first-pass model (default swe; must be free on the plan)")
    ap.add_argument("--max-model", default=MAX_MODEL, help="ladder second-pass model (default swe-2-1-max)")
    ap.add_argument("--goal-only", action="store_true", help="only the active goal (no --goal '' bands)")
    ap.add_argument("--permission-mode", default="dangerous",
                    help="devin --permission-mode; the fence is the PreToolUse hook, checked at start")
    ap.add_argument("--skip-fence-check", action="store_true")
    ap.add_argument("--once", action="store_true", help="exit when every band is empty and the pool is idle")
    ap.add_argument("--report", action="store_true", help="write build/laneb/report.md and print it")
    ap.add_argument("--devin", help="path of the devin CLI (default: on PATH)")
    ap.add_argument("--backend", choices=("devin", "opencode", "vibe", "auto", "claude"), default="devin",
                    help="worker pool: devin (SWE), opencode (OpenCode models), vibe (Mistral Vibe account, manual "
                         "single pool only), or auto (whichever of devin/opencode is available, --prefer first); "
                         "every driver obeys the lane B lease (tools/laneb_pool.py). claude: Claude workers alone "
                         "(as --claude-fill, no lease), for the rented machine (docs/VM.md)")
    ap.add_argument("--prefer", choices=("devin", "opencode"), default="devin", help="auto: the pool tried first")
    ap.add_argument("--failback", action="store_true",
                    help="return lane B to the --prefer pool as soon as it is available (default: stay on the "
                         "pool that took over until it runs out)")
    ap.add_argument("--opencode", help="path of the opencode CLI (default: on PATH)")
    ap.add_argument("--vibe", help="path of the Mistral Vibe CLI (default: on PATH)")
    ap.add_argument("--oc-models", help="OpenCode models to spread workers over, best first, comma-separated; "
                                        "`default` stands for the built-in list, so `default,cerebras/qwen-3.8-27b` "
                                        "adds one (the built-in list: docs/WORKLOAD.md section 8)")
    ap.add_argument("--check-models", action="store_true",
                    help="send every OpenCode model one small request, print which answer, and exit")
    ap.add_argument("--oc-model", help="one OpenCode model only (same as --oc-models with one id)")
    ap.add_argument("--oc-max-model", help=argparse.SUPPRESS)   # accepted and ignored: Devin does the second pass
    ap.add_argument("--oc-worker-timeout", type=float, default=OC_WORKER_TIMEOUT,
                    help="minutes before an OpenCode or Vibe worker is stopped and its function deferred/retried")
    ap.add_argument("--claude-fill", action="store_true",
                    help="give slots the pool in control cannot fill to `claude -p` workers on the plan login")
    ap.add_argument("--claude", help="path of the claude CLI (default: on PATH)")
    ap.add_argument("--claude-model", default="sonnet")
    ap.add_argument("--claude-max-workers", type=int, default=CLAUDE_MAX_WORKERS)
    ap.add_argument("--claude-budget-small-usd", type=float, default=0.75,
                    help="per-worker --max-budget-usd for small Claude jobs (0 disables; list-price proxy)")
    ap.add_argument("--claude-budget-mid-usd", type=float, default=0.75,
                    help="per-worker --max-budget-usd for medium Claude jobs (0 disables; list-price proxy)")
    ap.add_argument("--claude-budget-big-usd", type=float, default=1.25,
                    help="per-worker --max-budget-usd for big Claude jobs (0 disables; list-price proxy)")
    ap.add_argument("--claude-effort-low-share", type=float, default=0.5,
                    help="share of small/medium first-pass Claude band workers run at --effort low as the "
                         "production A/B arm (0 disables; the control arm keeps the CLI default)")
    ap.add_argument("--claude-until", type=lambda x: datetime.fromisoformat(x).astimezone().timestamp(), default=float("inf"),
                    help="no Claude workers from this local time on, e.g. 2027-01-04T00:00")
    ap.add_argument("--root", default=str(REPO))
    ap.add_argument("--db", help="ledger path (default state/gp4re.sqlite)")
    a = ap.parse_args(argv)
    try:
        sys.stdout.reconfigure(errors="replace")   # cp1252 consoles cannot print every worker glyph
    except (AttributeError, ValueError):
        pass
    if a.report:
        text = report(Path(a.root))
        out = Path(a.root) / "build" / "laneb" / "report.md"
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(text, encoding="utf-8")
        print(text)
        return 0
    if a.check_models:
        return check_models(a)
    if not check_setup(a):
        return 2
    return Driver(a).run()


if __name__ == "__main__":
    sys.exit(main())

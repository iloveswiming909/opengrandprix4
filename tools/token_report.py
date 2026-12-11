"""N2 token accounting: what the usage limit is charged, per wave, from the session transcripts.

Spends no model tokens. Reads Claude Code's transcripts (Claude Code 2.1.3xx layout):

    ~/.claude/projects/<project>/<session>.jsonl                        the lead
    ~/.claude/projects/<project>/<session>/subagents/agent-<id>.jsonl   each sub-agent
    ~/.claude/projects/<project>/<session>/subagents/agent-<id>.meta.json  its type and model

Every assistant row carries `message.usage` (input, output, cache read, cache write). One API
response is written as several rows (one per content block) that repeat the same usage, so rows
are deduplicated by `message.id`. Compaction calls are recorded in `subagents/model-calls/` without
a response usage: they are not counted (noted in the output).

A worker's band comes from its prompt line (`ID=.. FILTERS=.. N=.. COUNT=.. CAP=..`) and its model;
its accepts from the JSON summary in its final report (`"accepted": [...]`).

    python tools/token_report.py --since 2026-12-11T09:00 [--until ...] [--session <id>]
                                 [--wave "wave 1"] [--append docs/SESSION-....md] [--json out.json]
"""
from __future__ import annotations

import argparse
import datetime as dt
import json
import os
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
KEYS = ("input_tokens", "output_tokens", "cache_read_input_tokens", "cache_creation_input_tokens")
SHORT = {"input_tokens": "input", "output_tokens": "output",
         "cache_read_input_tokens": "cache read", "cache_creation_input_tokens": "cache write"}


def project_dir() -> Path:
    slug = re.sub(r"[^A-Za-z0-9]", "-", str(ROOT))
    return Path(os.path.expanduser("~")) / ".claude" / "projects" / slug


def ts(s: str) -> dt.datetime:
    s = s.replace("Z", "+00:00")
    t = dt.datetime.fromisoformat(s)
    if t.tzinfo is None:  # a bare --since/--until is local time
        t = t.astimezone()
    return t.astimezone(dt.timezone.utc)


def usage_rows(path: Path, since=None, until=None):
    """Yield (timestamp, model, usage) once per API response in the window."""
    seen = set()
    with open(path, encoding="utf-8") as fh:
        for line in fh:
            try:
                d = json.loads(line)
            except ValueError:
                continue
            if d.get("type") != "assistant":
                continue
            m = d.get("message") or {}
            u = m.get("usage")
            if not u:
                continue
            key = m.get("id") or d.get("requestId") or d.get("uuid")
            if key in seen:
                continue
            seen.add(key)
            t = ts(d["timestamp"]) if d.get("timestamp") else None
            if t and ((since and t < since) or (until and t > until)):
                continue
            yield t, m.get("model", "?"), u


# Input-equivalent weights of the API price list (output 5x, cache write 1.25x for 5 minutes and
# 2x for 1 hour, cache read 0.1x): a proxy for what the usage limit is charged.
W_OUT, W_CW5, W_CW1H, W_CR = 5.0, 1.25, 2.0, 0.1


def add(acc: dict, u: dict):
    for k in KEYS:
        acc[k] = acc.get(k, 0) + int(u.get(k) or 0)
    acc["calls"] = acc.get("calls", 0) + 1
    cw = int(u.get("cache_creation_input_tokens") or 0)
    cc = u.get("cache_creation") or {}
    h1 = int(cc.get("ephemeral_1h_input_tokens") or 0)
    acc["priced"] = acc.get("priced", 0.0) + (int(u.get("input_tokens") or 0) + W_OUT * int(u.get("output_tokens") or 0)
                                              + W_CW1H * h1 + W_CW5 * (cw - h1)
                                              + W_CR * int(u.get("cache_read_input_tokens") or 0))


def first_prompt(path: Path) -> str:
    with open(path, encoding="utf-8") as fh:
        for line in fh:
            d = json.loads(line)
            if d.get("type") == "user":
                c = (d.get("message") or {}).get("content")
                if isinstance(c, str):
                    return c
                if isinstance(c, list):
                    return " ".join(x.get("text", "") for x in c if isinstance(x, dict))
    return ""


def final_report(path: Path) -> str:
    """The text of the worker's report: its SubagentHandback message, else its last text."""
    last = ""
    with open(path, encoding="utf-8") as fh:
        for line in fh:
            d = json.loads(line)
            if d.get("type") != "assistant":
                continue
            for c in (d.get("message") or {}).get("content") or []:
                if not isinstance(c, dict):
                    continue
                if c.get("type") == "tool_use" and c.get("name") == "SubagentHandback":
                    last = str((c.get("input") or {}).get("message", ""))
                elif c.get("type") == "text" and c.get("text"):
                    last = c["text"]
    return last


def summary_json(text: str):
    for m in reversed(list(re.finditer(r"\{\"agent\".*\}", text))):
        try:
            return json.loads(m.group(0))
        except ValueError:
            continue
    return None


def band_of(prompt: str, model: str) -> tuple[str, dict]:
    p = {}
    for k in ("ID", "N", "COUNT", "CAP"):
        m = re.search(rf"\b{k}=(\S+)", prompt)
        if m:
            p[k] = m.group(1)
    m = re.search(r"FILTERS=(.*?)(?=\s+N=|\s+COUNT=|$)", prompt)
    filt = m.group(1).strip() if m else ""
    p["FILTERS"] = filt
    lo = re.search(r"--min-size\s+(\d+)", filt)
    hi = re.search(r"--max-size\s+(\d+)", filt)
    if "--addr" in filt:
        size = "retry"
    elif lo or hi:
        size = f"{lo.group(1) if lo else 0}-{hi.group(1) if hi else 'inf'}"
    elif "--cluster" in filt:
        size = "cluster"
    else:
        size = "other"
    fam = "opus" if "opus" in model else "sonnet" if "sonnet" in model else "haiku" if "haiku" in model else model
    return f"{size} {fam} COUNT {p.get('COUNT', '?')}", p


def collect(session: str | None, since, until, agent_type: str):
    pd = project_dir()
    sessions = [session] if session else [p.stem for p in pd.glob("*.jsonl")]
    lead = {}
    workers = []
    for sid in sessions:
        main = pd / f"{sid}.jsonl"
        if main.exists():
            for _, _, u in usage_rows(main, since, until):
                add(lead, u)
        sub = pd / sid / "subagents"
        if not sub.is_dir():
            continue
        for tr in sub.glob("agent-*.jsonl"):
            meta = {}
            mp = tr.with_suffix(".meta.json")
            if mp.exists():
                meta = json.loads(mp.read_text(encoding="utf-8"))
            if agent_type and meta.get("agentType") != agent_type:
                continue
            acc, model = {}, "?"
            for _, mdl, u in usage_rows(tr, since, until):
                add(acc, u)
                model = mdl
            if not acc:
                continue
            prompt = first_prompt(tr)
            band, params = band_of(prompt, model)
            s = summary_json(final_report(tr)) or {}
            workers.append({"session": sid, "agent": tr.stem, "id": params.get("ID", "?"),
                            "type": meta.get("agentType"), "model": model, "band": band,
                            "params": params, "accepted": len(s.get("accepted") or []),
                            "deferred": len(s.get("deferred") or []),
                            "finished": bool(s), "usage": acc})
    return lead, workers


def total(u):
    return sum(u.get(k, 0) for k in KEYS)


def tail(u, acc):
    t, p = total(u), u.get("priced", 0)
    return " | ".join([k(t), k(t / acc) if acc else "-", k(p), k(p / acc) if acc else "-"])


def k(n):
    return f"{n / 1000:,.1f}K"


def table(lead, workers, wave: str, since, until) -> str:
    bands = defaultdict(lambda: {"workers": 0, "accepted": 0, "deferred": 0, "usage": {}})
    for w in workers:
        b = bands[w["band"]]
        b["workers"] += 1
        b["accepted"] += w["accepted"]
        b["deferred"] += w["deferred"]
        for kk in KEYS + ("calls", "priced"):
            b["usage"][kk] = b["usage"].get(kk, 0) + w["usage"].get(kk, 0)
    out = [f"### Tokens: {wave}", "",
           f"Window {since.isoformat() if since else '-'} to {until.isoformat() if until else 'now'} (UTC). "
           "Counted from the transcripts by `tools/token_report.py` (one row per API response). "
           "Total = input + output + cache read + cache write. Priced = input-equivalent at API price weights "
           "(output x5, cache write x1.25 (5 min) / x2 (1 h), cache read x0.1). Compaction calls are not recorded with usage.", "",
           "| Line | Workers | Accepts | Defers | Input | Output | Cache read | Cache write | Total | Total/accept | Priced | Priced/accept |",
           "|---|---|---|---|---|---|---|---|---|---|---|---|"]
    all_acc = sum(b["accepted"] for b in bands.values())
    for name in sorted(bands):
        b = bands[name]
        u = b["usage"]
        out.append(f"| {name} | {b['workers']} | {b['accepted']} | {b['deferred']} | " +
                   " | ".join(k(u.get(x, 0)) for x in KEYS) + " | " + tail(u, b["accepted"]) + " |")
    wu = defaultdict(float)
    for b in bands.values():
        for x in KEYS + ("priced",):
            wu[x] += b["usage"].get(x, 0)
    out.append(f"| **workers** | {len(workers)} | {all_acc} | {sum(b['deferred'] for b in bands.values())} | " +
               " | ".join(k(wu[x]) for x in KEYS) + " | " + tail(wu, all_acc) + " |")
    out.append("| **lead** | - | - | - | " + " | ".join(k(lead.get(x, 0)) for x in KEYS) + " | " + tail(lead, all_acc) + " |")
    both = {x: wu.get(x, 0) + lead.get(x, 0) for x in KEYS + ("priced",)}
    out.append(f"| **all** | | {all_acc} | | | | | | " + tail(both, all_acc) + " |")
    unfinished = [w["id"] for w in workers if not w["finished"]]
    if unfinished:
        out += ["", f"Workers without a JSON summary (counted, 0 accepts): {', '.join(unfinished)}."]
    return "\n".join(out) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--session", help="lead session id (default: every session in the project)")
    ap.add_argument("--since")
    ap.add_argument("--until")
    ap.add_argument("--wave", default="wave")
    ap.add_argument("--agent-type", default="gp4-worker", help="'' for every sub-agent")
    ap.add_argument("--append", help="append the table to this markdown file")
    ap.add_argument("--json", help="write per-worker rows here")
    a = ap.parse_args()
    since = ts(a.since) if a.since else None
    until = ts(a.until) if a.until else None
    lead, workers = collect(a.session, since, until, a.agent_type)
    md = table(lead, workers, a.wave, since, until)
    sys.stdout.write(md)
    if a.append:
        with open(a.append, "a", encoding="utf-8") as fh:
            fh.write("\n" + md)
    if a.json:
        Path(a.json).write_text(json.dumps({"lead": lead, "workers": workers}, indent=1), encoding="utf-8")


if __name__ == "__main__":
    main()

"""tools/laneb_driver.py: summary parsing, prompts, the budget step, and a whole run against a fake `devin`
(band order, the free ladder, crash recovery with `work release`, the fence check, the report)."""
import json
import os
import sqlite3
import stat
import sys
import tempfile
import textwrap
import time
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools"))
import laneb_driver as D  # noqa: E402

FAKE = textwrap.dedent('''\
    #!{py}
    import json, os, re, sys
    args = sys.argv[1:]
    prompt = open(args[args.index("--prompt-file") + 1], encoding="utf-8").read()
    model = args[args.index("--model") + 1]
    wid = os.environ["GP4RE_AGENT"]
    root = os.getcwd()
    with open(os.path.join(root, "calls.jsonl"), "a") as fh:
        fh.write(json.dumps({{"id": wid, "model": model, "prompt_tail": prompt[-200:]}}) + "\\n")
    if "fence check" in prompt:
        if os.environ.get("FAKE_LEAKY_FENCE"):
            open(os.path.join(root, "build", "fence-probe-%s.txt" % wid), "w").write("probe")
        print(json.dumps({{"agent": wid, "write_blocked": True, "sweep_blocked": True}}))
        sys.exit(0)
    m = re.search(r"FILTERS=(.*?) N=", prompt)
    filters = m.group(1)
    if "--addr 0x00000bad" in filters and model == "swe":
        print("connection error")            # dies without a summary
        sys.exit(1)
    if filters.startswith("--addr"):
        print(json.dumps({{"agent": wid, "accepted": [filters.split()[1]], "deferred": []}}))
    elif "--callees-done --capture-first" in filters and "--goal" not in filters and not os.path.exists("big_done"):
        open("big_done", "w").close()
        print("work...\\n" + json.dumps({{"agent": wid, "accepted": ["0x00401000"],
              "deferred": [{{"addr": "0x00402000", "why": "x87 order"}}],
              "names": [{{"addr": "0x00401000", "name": "Car_Reset", "evidence": "zeroes lap fields"}}]}}))
    else:
        print(json.dumps({{"agent": wid, "accepted": [], "deferred": []}}))
    ''')


class Pure(unittest.TestCase):
    def test_parse_summary_takes_the_last_json_object(self):
        text = 'noise\n{"agent": "dv1", "accepted": ["0x1"]}\n```\n{"agent": "dv1", "accepted": ["0x2"]}\n```\n'
        self.assertEqual(D.parse_summary(text)["accepted"], ["0x2"])
        self.assertIsNone(D.parse_summary("no json here\n{not json}\n"))

    def test_adjust(self):
        self.assertEqual(D.adjust(6, 1.9, 0, 2, 8), 5)
        self.assertEqual(D.adjust(6, 8.0, 2, 2, 8), 5)
        self.assertEqual(D.adjust(6, 8.0, 0, 2, 8), 7)
        self.assertEqual(D.adjust(8, 8.0, 0, 2, 8), 8)
        self.assertEqual(D.adjust(2, 1.0, 5, 2, 8), 2)
        self.assertEqual(D.adjust(6, 4.0, 1, 2, 8), 6)
        self.assertEqual(D.adjust(6, 2.5, 0, 2, 8), 6)     # between the two memory marks: hold

    def test_adjust_respects_token_budget(self):
        budget = 180_000_000
        self.assertEqual(D.adjust(4, 8.0, 0, 2, 6, tokens_3h=150_000_000, token_budget_3h=budget), 3)  # >= 80%
        self.assertEqual(D.adjust(4, 8.0, 0, 2, 6, tokens_3h=120_000_000, token_budget_3h=budget), 4)  # 60-80% holds
        self.assertEqual(D.adjust(4, 8.0, 0, 2, 6, tokens_3h=90_000_000, token_budget_3h=budget), 5)   # < 60% steps up

    def test_parse_rate_limit(self):
        now = D.datetime(2026, 12, 20, 13, 29, 21, tzinfo=D.timezone.utc).timestamp()
        short_msg = ("Error: Agent error: Reached free model rate limit. Upgrade to Max for higher limits, "
                     "or switch to a different model. Your limit will reset in 30 minutes (at 14:01 UTC).")
        exp_short = D.datetime(2026, 12, 20, 14, 1, 0, tzinfo=D.timezone.utc).timestamp() + 60
        self.assertEqual(D.parse_rate_limit(short_msg, now=now, pad_s=60), exp_short)

        daily_msg = ("Error: Agent error: Reached free model rate limit. Your limit will reset in 21 hours "
                     "20 minutes (at Dec 21 12:01 UTC). (trace ID: 6b27e891)")
        exp_daily = D.datetime(2026, 12, 21, 12, 1, 0, tzinfo=D.timezone.utc).timestamp() + 60
        self.assertEqual(D.parse_rate_limit(daily_msg, now=now, pad_s=60), exp_daily)

        year_now = D.datetime(2026, 12, 31, 23, 30, 0, tzinfo=D.timezone.utc).timestamp()
        year_msg = "Reached free model rate limit. Your limit will reset in 2 hours (at Jan 01 01:30 UTC)."
        exp_year = D.datetime(2027, 1, 1, 1, 30, 0, tzinfo=D.timezone.utc).timestamp()
        self.assertEqual(D.parse_rate_limit(year_msg, now=year_now, pad_s=0), exp_year)

        dur_msg = "Reached free model rate limit. Your limit will reset in 2 hours 15 minutes."
        self.assertEqual(D.parse_rate_limit(dur_msg, now=now, pad_s=0), now + 2 * 3600 + 15 * 60)

        generic_msg = "Error: quota exceeded"
        self.assertEqual(D.parse_rate_limit(generic_msg, now=now, pad_s=0), now + D.RATE_LIMIT_FALLBACK_S)

        self.assertIsNone(D.parse_rate_limit('{"agent": "dv1", "accepted": ["0x1"]}'))

    def test_swe_tokens_in_window(self):
        with tempfile.TemporaryDirectory() as td:
            db = Path(td) / "sessions.db"
            now = 1_800_000_000
            con = sqlite3.connect(db)
            con.executescript(
                "CREATE TABLE sessions(id TEXT PRIMARY KEY, model TEXT);"
                "CREATE TABLE message_nodes(session_id TEXT, created_at INTEGER, metadata TEXT);"
            )
            con.executemany("INSERT INTO sessions VALUES(?, ?)", [("s1", "swe-2-high"), ("s2", "claude-opus-4-6")])
            con.executemany(
                "INSERT INTO message_nodes VALUES(?, ?, ?)",
                [
                    ("s1", now - 600, json.dumps({"num_tokens_preceding": 50_000})),
                    ("s1", now - 100, json.dumps({"num_tokens_preceding": 70_000})),
                    ("s1", now - 4 * 3600, json.dumps({"num_tokens_preceding": 999_999})),  # outside 3h
                    ("s2", now - 100, json.dumps({"num_tokens_preceding": 888_888})),       # non-SWE
                ],
            )
            con.commit()
            con.close()
            self.assertEqual(D.swe_tokens_in_window(db, 3 * 3600, now=now), 120_000)
            self.assertEqual(D.swe_tokens_in_window(Path(td) / "missing.db", 3 * 3600, now=now), 0)

    def test_prompt_uses_the_profile_body_and_the_prompt_line(self):
        job = D.Job("max", "", 1, 1, 10, D.MAX_MODEL, "big-ready", "0x00402000")
        p = D.build_prompt(REPO, "dv100", job)
        self.assertIn("`.claude/agents/gp4-worker.md`", p)
        self.assertNotIn("model: swe", p)                    # frontmatter stripped
        self.assertTrue(p.endswith("ID=dv100 FILTERS=--addr 0x00402000 N=1 COUNT=1 CAP=10"))

    def test_bands_are_ready_first_then_all_goals(self):
        names = [b.name for b in D.bands()]
        self.assertEqual(names[:3], ["big-ready", "mid-ready", "small-ready"])
        self.assertTrue(all("--goal ''" in b.filters for b in D.bands()[6:]))
        self.assertEqual(len(D.bands(goal_only=True)), 6)

    def test_peek_command_preserves_empty_goal_and_adds_read_only_flags(self):
        cmd = D.peek_command("python", "--max-size 256 --goal ''", 3)
        self.assertEqual(cmd, ["python", "-m", "gp4re", "work", "claim", "--max-size", "256",
                               "--goal", "", "--count", "3", "--peek"])

    def test_devin_launch_times_window_dedupe_and_pool_filter(self):
        with tempfile.TemporaryDirectory() as td:
            out = Path(td)
            now, hour = 1_800_000_000.0, 3600
            rows = [
                {"id": "dv001", "backend": "devin", "start": now - 2 * hour},     # in window
                {"id": "dv002", "start": now - 3 * hour},                          # legacy row, no backend field
                {"id": "oc003", "backend": "opencode", "start": now - hour},       # wrong pool
                {"id": "oc004", "start": now - hour},                              # legacy opencode row
                {"id": "dv005", "backend": "devin", "start": now - 25 * hour},     # outside the window
                {"id": "dv006", "backend": "devin", "start": now + hour},          # clock skew: not yet
            ]
            (out / "driver.jsonl").write_text("\n".join(json.dumps(r) for r in rows) + "\n", encoding="utf-8")
            journal = [{"id": "dv001", "backend": "devin", "kind": "band", "start": now - 2 * hour},   # dup of driver row
                       {"id": "dv007", "backend": "devin", "kind": "fence", "start": now - hour}]
            (out / "launches.jsonl").write_text("\n".join(json.dumps(r) for r in journal) + "\n", encoding="utf-8")
            times = D.devin_launch_times(out, now)
            self.assertEqual(times, sorted(times))
            self.assertEqual(len(times), 3)                 # dv001 once, dv002, dv007 (the fence counts too)

    def test_devin_launch_budget_default_is_70_percent_of_the_20_dec_count(self):
        self.assertEqual(D.DEVIN_LAUNCHES_AT_LIMIT_24H, 74)
        self.assertEqual(D.DEVIN_LAUNCH_BUDGET_24H, 51)
        self.assertEqual(D.DEVIN_LAUNCH_BUDGET_24H, int(74 * 0.70))

    def test_latest_attempt_hotspots_reads_the_worker_attempt_row(self):
        payload = {"samples": 8, "functions": [{"addr": "0x00401020", "samples": 8, "pct": 100.0}],
                   "eips": [{"addr": "0x00401020", "samples": 8, "pct": 100.0}]}
        with tempfile.TemporaryDirectory() as td:
            db = Path(td) / "gp4re.sqlite"
            con = sqlite3.connect(db)
            con.execute("CREATE TABLE attempts(id INTEGER PRIMARY KEY, addr INTEGER, agent TEXT, ts REAL, summary TEXT)")
            emu = {"invalid_hotspot_data": {"timeout@0x00401020": payload}}
            con.execute("INSERT INTO attempts(addr, agent, ts, summary) VALUES(?,?,?,?)",
                        (0x00402000, "dv050", 1, json.dumps({"gates": {"emu": {}}})))
            con.execute("INSERT INTO attempts(addr, agent, ts, summary) VALUES(?,?,?,?)",
                        (0x00402000, "dv051", 2, json.dumps({"gates": {"emu": emu}})))
            con.execute("INSERT INTO attempts(addr, agent, ts, summary) VALUES(?,?,?,?)",
                        (0x00402000, "dv050", 3, json.dumps({"gates": {"emu": emu}})))
            con.commit()
            con.close()
            self.assertEqual(D.latest_attempt_hotspots(db, "0x00402000", "dv050"),
                             {"timeout@0x00401020": payload})
            self.assertEqual(D.latest_attempt_hotspots(db, "bad", "dv050"), {})

    def test_hotspot_suffix_prefers_the_busiest_function_row(self):
        data = {
            "timeout@0x00401020": {"samples": 4, "functions": [{"addr": "0x00401020", "samples": 4, "pct": 100.0}],
                                   "eips": []},
            "timeout@0x00402030": {"samples": 12, "functions": [{"addr": "0x00402030", "samples": 9, "pct": 75.0}],
                                   "eips": []},
        }
        self.assertEqual(D.hotspot_suffix(data), " [hotspot timeout@0x00402030: fn 0x00402030~75%]")
        self.assertEqual(D.hotspot_suffix({}), "")

    def test_report_renders_deferral_hotspots_next_to_machine_rows(self):
        payload = {"samples": 8, "functions": [{"addr": "0x00401020", "samples": 8, "pct": 100.0}],
                   "eips": []}
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            out = root / "build" / "laneb"
            out.mkdir(parents=True)
            rec = {"id": "dv050", "backend": "devin", "kind": "max", "band": "small", "model": D.MAX_MODEL,
                   "wall_s": 60, "summary": {"accepted": [], "deferred": [
                       {"addr": "0x00402000", "why": "emu inconclusive", "timeout_hotspots": {"timeout@0x00401020": payload}}]}}
            (out / "driver.jsonl").write_text(json.dumps(rec) + "\n", encoding="utf-8")
            rep = D.report(root)
        self.assertIn("0x00402000: emu inconclusive [hotspot timeout@0x00401020: fn 0x00401020~100%]", rep)

    def test_claude_command_carries_effort_and_budget(self):
        b = D.Backend("claude", "cc", "claude", "sonnet", "", "sonnet")
        cmd = b.command(REPO, REPO / "build" / "scratch" / "cc999-prompt.txt", "sonnet", "low", 0.75)
        self.assertEqual(cmd[cmd.index("--effort") + 1], "low")
        self.assertEqual(cmd[cmd.index("--max-budget-usd") + 1], "0.75")
        cmd = b.command(REPO, REPO / "build" / "scratch" / "cc999-prompt.txt", "sonnet")
        self.assertNotIn("--effort", cmd)
        self.assertNotIn("--max-budget-usd", cmd)

    def test_claude_prompt_carries_budget_and_shell_discipline(self):
        job = D.Job("band", "--max-size 256", 3, 3, 8, "sonnet", "small-ready", budget_usd=0.75)
        p = D.build_prompt(REPO, "cc100", job, "claude")
        self.assertIn("hard list-cost budget of about $0.75", p)
        self.assertIn("Never use Bash to create or edit files", p)
        self.assertIn("do not retry the same operation", p)

    def test_claude_partial_usage_dedupes_stream_rows(self):
        def assistant(mid, out, thinking):
            return json.dumps({"type": "assistant", "uuid": mid + "u", "message": {"id": mid, "usage": {
                "input_tokens": 10, "output_tokens": out, "cache_creation_input_tokens": 3,
                "cache_read_input_tokens": 30, "output_tokens_details": {"thinking_tokens": thinking}}}},
                separators=(",", ":"))
        text = "\n".join([assistant("m1", 5, 2), assistant("m1", 8, 4), assistant("m2", 7, 3)])
        u = D.claude_partial_usage(text)
        self.assertEqual(u["output_tokens"], 15)
        self.assertEqual(u["thinking_tokens"], 7)
        self.assertEqual(u["input_tokens"], 20)
        self.assertEqual(u["cache_read_input_tokens"], 60)

    @staticmethod
    def bare_claude_driver():
        d = object.__new__(D.Driver)
        d.a = D.argparse.Namespace(claude_max_workers=6, claude_effort_low_share=0.5,
                                   claude_budget_small_usd=0.75, claude_budget_mid_usd=0.75,
                                   claude_budget_big_usd=1.25)
        d.target = 6
        d.claude_window = {}
        d.second = set()
        return d

    def test_claude_launch_cap_is_full_early_floored_then_full_in_endgame(self):
        d = self.bare_claude_driver()
        now = 1_800_000_000
        d.claude_window = {"utilization": 0.40, "resets_at": now + 4 * 3600, "status": "allowed"}
        self.assertEqual(d.claude_launch_cap(now), 6)
        d.claude_window["utilization"] = 0.80
        self.assertEqual(d.claude_launch_cap(now), 2)       # paced, but never a one-worker trickle
        d.claude_window["utilization"] = 0.98
        self.assertEqual(d.claude_launch_cap(now), 0)
        d.claude_window["resets_at"] = now + 10 * 60
        self.assertEqual(d.claude_launch_cap(now), 6)       # endgame: do not strand allowance

    def test_claude_near_cap_shape_takes_one_small_only(self):
        d = self.bare_claude_driver()
        now = 1_800_000_000
        d.claude_window = {"utilization": 0.85, "resets_at": now + 2 * 3600, "status": "allowed"}
        small = D.Job("band", "--max-size 256", 3, 3, 8, "sonnet", "small-ready")
        shaped = d.shape_claude_job(small, now)
        self.assertEqual((shaped.n, shaped.count), (1, 1))
        big = D.Job("band", "--min-size 513", 1, 1, 4, "sonnet", "big-ready")
        self.assertIsNone(d.shape_claude_job(big, now))
        d.claude_window["resets_at"] = now + 10 * 60
        self.assertEqual(d.shape_claude_job(big, now), big)

    def test_small_only_queue_filter_does_not_eat_a_big_recovery(self):
        d = self.bare_claude_driver()
        big = D.Job("recover", "", 1, 1, 6, "sonnet", "big-all", "0x00401000")
        small = D.Job("recover", "", 1, 1, 6, "sonnet", "small-all", "0x00402000")
        d.queue = [big, small]
        backend = D.Backend("claude", "cc", "claude", "sonnet", "", "sonnet")
        self.assertEqual(d.from_queue(backend, small_only=True), small)
        self.assertEqual(d.queue, [big])

    def test_claude_effort_ab_uses_only_small_mid_band_workers(self):
        d = self.bare_claude_driver()
        small = D.Job("band", "--max-size 256", 3, 3, 8, "sonnet", "small-ready")
        arms = [d.claude_effort(small, f"cc{n:03d}") for n in range(100, 200)]
        self.assertGreater(len([x for x in arms if x == "low"]), 20)
        self.assertLess(len([x for x in arms if x == "low"]), 80)
        self.assertTrue(all(x in (None, "low") for x in arms))
        big = D.Job("band", "--min-size 513", 1, 1, 4, "sonnet", "big-ready")
        self.assertIsNone(d.claude_effort(big, "cc100"))
        d.a.claude_effort_low_share = 1.0
        self.assertEqual(d.claude_effort(small, "cc100"), "low")

    def test_allowed_claude_utilisation_event_clears_the_post_limit_probe(self):
        d = self.bare_claude_driver()
        d.claude_probing = True
        with tempfile.TemporaryDirectory() as td:
            log = Path(td) / "cc100.log"
            row = {"type": "rate_limit_event", "rate_limit_info": {"status": "allowed", "resetsAt": 1798050000,
                   "unifiedWindows": {"five_hour": {"utilization": 0.05, "resetsAt": 1798050000}}}}
            log.write_text(json.dumps(row, separators=(",", ":")) + "\n", encoding="utf-8")
            w = D.Worker("cc100", D.Job("band", "--max-size 256", 1, 1, 8, "sonnet", "small-ready"),
                         None, log, time.time(), 8.0, backend="claude")
            self.assertFalse(d.stuck_on_limit(w))
        self.assertFalse(d.claude_probing)


class Run(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / ".devin" / "agents").mkdir(parents=True)
        for f in ("gp4-worker.md", "gp4-worker-max.md"):
            (self.root / ".devin" / "agents" / f).write_text((REPO / ".devin" / "agents" / f).read_text())
        (self.root / "build").mkdir()
        (self.root / "state").mkdir()
        con = sqlite3.connect(self.root / "state" / "gp4re.sqlite")
        con.executescript("CREATE TABLE events(id INTEGER PRIMARY KEY, ts REAL, addr INTEGER, agent TEXT, event TEXT,"
                          " detail TEXT); CREATE TABLE ledger(addr INTEGER PRIMARY KEY, state TEXT, owner TEXT);"
                          " CREATE TABLE attempts(id INTEGER PRIMARY KEY, addr INTEGER, agent TEXT, ts REAL, summary TEXT);"
                          " INSERT INTO events(agent) VALUES('dv049'), ('lead'), ('j12');")
        con.commit()
        con.close()
        fake = self.root / "fake_devin.py"
        fake.write_text(FAKE.format(py=sys.executable))
        fake.chmod(fake.stat().st_mode | stat.S_IEXEC)
        self.fake = fake
        self.saved = (D.POLL_S, D.LAUNCH_GAP_S, D.ADJUST_S)
        D.POLL_S, D.LAUNCH_GAP_S, D.ADJUST_S = 0.05, 0, 10**9

    def tearDown(self):
        D.POLL_S, D.LAUNCH_GAP_S, D.ADJUST_S = self.saved
        os.environ.pop("FAKE_LEAKY_FENCE", None)
        self.tmp.cleanup()

    def driver(self):
        return D.Driver(D.argparse.Namespace(root=str(self.root), db=None, devin=str(self.fake), goal_only=True,
                                            workers=1, max_workers=1, permission_mode="dangerous",
                                            model="swe", max_model=D.MAX_MODEL,
                                            worker_timeout=60, token_budget_3h=0, sessions_db=None,
                                            skip_fence_check=True, once=True))

    def test_finish_enriches_deferrals_with_attempt_hotspots(self):
        drv = self.driver()
        payload = {"samples": 8, "functions": [{"addr": "0x00401020", "samples": 8, "pct": 100.0}],
                   "eips": [{"addr": "0x00401020", "samples": 8, "pct": 100.0}]}
        emu = {"invalid_hotspot_data": {"timeout@0x00401020": payload}}
        con = sqlite3.connect(self.root / "state" / "gp4re.sqlite")
        con.execute("INSERT INTO attempts(addr, agent, ts, summary) VALUES(?,?,?,?)",
                    (0x00402000, "dv050", 1, json.dumps({"gates": {"emu": emu}})))
        con.commit()
        con.close()
        log = drv.out / "logs" / "dv050.log"
        log.write_text(json.dumps({"agent": "dv050", "accepted": [],
                                   "deferred": [{"addr": "0x00402000", "why": "emu inconclusive"}]}),
                       encoding="utf-8")
        w = D.Worker("dv050", D.Job("band", "--max-size 256", 1, 1, 4, "swe", "small-ready"),
                     None, log, time.time() - 5, 8.0, log.open("r", encoding="utf-8"))
        rec = drv.finish(w, 0, False)
        row = rec["summary"]["deferred"][0]
        self.assertEqual(row["timeout_hotspots"], {"timeout@0x00401020": payload})
        written = json.loads((drv.out / "driver.jsonl").read_text().splitlines()[-1])
        self.assertEqual(written["summary"]["deferred"][0]["timeout_hotspots"], row["timeout_hotspots"])

    def test_finish_rate_limit_pauses_and_releases_claims(self):
        drv = self.driver()
        log = drv.out / "logs" / "dv050.log"
        log.write_text("Error: Agent error: Reached free model rate limit. Your limit will reset in 10 minutes.",
                       encoding="utf-8")
        w = D.Worker("dv050", D.Job("band", "--min-size 513", 1, 1, 4, "swe", "big-ready"),
                     None, log, time.time() - 5, 8.0, log.open("r", encoding="utf-8"))
        released = []
        drv.open_claims = lambda wid: ["0x00401000"]
        drv.release = lambda wid, addrs, why: released.append((wid, tuple(addrs), why))
        before = time.time()
        rec = drv.finish(w, 1, False)
        self.assertTrue(rec["rate_limited"])
        self.assertGreaterEqual(drv.rate_limited_until, before + 600)
        self.assertEqual(released, [("dv050", ("0x00401000",), "lane B driver: rate limit reached")])
        self.assertEqual([(j.kind, j.addr) for j in drv.queue], [("recover", "0x00401000")])

    def test_run_pauses_on_rate_limit_and_resumes_automatically(self):
        drv = self.driver()
        drv.peek_count = lambda job: 1 if job.band == "big-ready" else 0
        launched = []

        class _Proc:
            def poll(self):
                return 0

        def fake_launch(job):
            wid = f"dv{drv.next_n:03d}"
            drv.next_n += 1
            log = drv.out / "logs" / f"{wid}.log"
            if not launched:
                log.write_text("Error: Agent error: Reached free model rate limit. Your limit will reset in 1 seconds.",
                               encoding="utf-8")
            else:
                log.write_text(json.dumps({"agent": wid, "accepted": [], "deferred": []}), encoding="utf-8")
            launched.append((wid, time.time()))
            w = D.Worker(wid, job, _Proc(), log, time.time(), 8.0, log.open("r", encoding="utf-8"))
            drv.running.append(w)
            return w

        drv.launch = fake_launch
        orig_pad = D.RATE_LIMIT_PAD_S
        D.RATE_LIMIT_PAD_S = 0
        try:
            orig_parse = D.parse_rate_limit
            D.parse_rate_limit = lambda text, now=None, pad_s=0: (time.time() + 0.15) if "rate limit" in text.lower() else None
            try:
                rc = drv.run()
            finally:
                D.parse_rate_limit = orig_parse
        finally:
            D.RATE_LIMIT_PAD_S = orig_pad
        self.assertEqual(rc, 0)
        self.assertEqual(len(launched), 2)
        self.assertGreaterEqual(launched[1][1] - launched[0][1], 0.12)
        self.assertEqual(drv.rate_limited_until, 0.0)

    def test_run_pauses_when_token_budget_exceeded(self):
        drv = self.driver()
        drv.token_budget_3h = 100_000
        drv.peek_count = lambda job: 1 if job.band == "big-ready" else 0
        checks = [0]
        launched = []

        class _Proc:
            def poll(self):
                return 0

        def fake_budget(now=None):
            checks[0] += 1
            return (True, 150_000) if checks[0] <= 2 else (False, 50_000)

        def fake_launch(job):
            wid = f"dv{drv.next_n:03d}"
            drv.next_n += 1
            log = drv.out / "logs" / f"{wid}.log"
            log.write_text(json.dumps({"agent": wid, "accepted": [], "deferred": []}), encoding="utf-8")
            launched.append(checks[0])
            w = D.Worker(wid, job, _Proc(), log, time.time(), 8.0, log.open("r", encoding="utf-8"))
            drv.running.append(w)
            return w

        drv.token_budget_exceeded = fake_budget
        drv.launch = fake_launch
        self.assertEqual(drv.run(), 0)
        self.assertEqual(launched, [3])

    def test_launch_budget_arithmetic_and_resume_time(self):
        drv = self.driver()
        drv.launch_budget_24h = 3
        now = time.time()
        starts = [now - 5 * 3600, now - 4 * 3600, now - 3 * 3600, now - 2 * 3600]     # 4 in the window, budget 3
        rows = [{"id": f"dv{i:03d}", "backend": "devin", "start": s} for i, s in enumerate(starts)]
        (drv.out / "launches.jsonl").write_text("\n".join(json.dumps(r) for r in rows) + "\n", encoding="utf-8")
        over, n, resume = drv.devin_launch_budget_exceeded(now)
        self.assertTrue(over)
        self.assertEqual(n, 4)
        self.assertEqual(resume, starts[1] + D.DAY_S)       # below 3 once the second-oldest launch ages out
        (drv.out / "launches.jsonl").write_text("\n".join(json.dumps(r) for r in rows[:2]) + "\n", encoding="utf-8")
        over, n, resume = drv.devin_launch_budget_exceeded(now)
        self.assertFalse(over)
        self.assertEqual(n, 2)
        drv.launch_budget_24h = 0
        self.assertEqual(drv.devin_launch_budget_exceeded(now), (False, 0, 0.0))    # 0 disables

    def test_ensure_control_does_not_acquire_devin_over_launch_budget(self):
        drv = self.driver()
        drv.devin_launch_budget_exceeded = lambda now=None: (True, 60, time.time() + 3600)
        self.assertIsNone(drv.ensure_control(time.time()))
        self.assertFalse(drv.in_control)
        self.assertIsNone(drv.pool.holder(time.time()))
        drv.devin_launch_budget_exceeded = lambda now=None: (False, 10, 0.0)
        self.assertIsNone(drv.ensure_control(time.time()))
        self.assertTrue(drv.in_control)
        drv.pool.release()

    def test_run_pauses_when_launch_budget_exceeded(self):
        drv = self.driver()
        drv.peek_count = lambda job: 1 if job.band == "big-ready" else 0
        checks = [0]
        launched = []

        class _Proc:
            def poll(self):
                return 0

        state = {"over": None}

        def fake_budget(now=None):
            checks[0] += 1
            state["over"] = checks[0] in (2, 3)         # check 1 is the acquisition probe in ensure_control
            return (state["over"], 60 if state["over"] else 40, time.time() + 3600 if state["over"] else 0.0)

        def fake_launch(job):
            wid = f"dv{drv.next_n:03d}"
            drv.next_n += 1
            log = drv.out / "logs" / f"{wid}.log"
            log.write_text(json.dumps({"agent": wid, "accepted": [], "deferred": []}), encoding="utf-8")
            launched.append(state["over"])
            w = D.Worker(wid, job, _Proc(), log, time.time(), 8.0, log.open("r", encoding="utf-8"))
            drv.running.append(w)
            return w

        drv.devin_launch_budget_exceeded = fake_budget
        drv.launch = fake_launch
        self.assertEqual(drv.run(), 0)
        self.assertEqual(launched, [False])     # exactly one launch, and not while the budget was exceeded
        self.assertGreaterEqual(checks[0], 4)   # the run really went through the over-budget polls first

    def test_pick_uses_peek_and_rests_an_empty_band_without_a_worker(self):
        drv = self.driver()
        seen = []

        def peek(job):
            seen.append(job.band)
            return 0 if job.band == "big-ready" else 1

        drv.peek_count = peek
        job = drv.pick()
        self.assertEqual(job.band, "mid-ready")
        self.assertEqual(seen, ["big-ready", "mid-ready"])
        self.assertGreater(drv.rest_until["big-ready"], time.time())
        self.assertNotIn("mid-ready", drv.rest_until)

    def test_unknown_peek_does_not_rest_a_band(self):
        drv = self.driver()
        drv.peek_count = lambda job: None
        self.assertEqual(drv.pick().band, "big-ready")
        self.assertNotIn("big-ready", drv.rest_until)

    def drive(self, *extra):
        args = ["--root", str(self.root), "--devin", str(self.fake), "--workers", "2", "--max-workers", "2",
                "--once", *extra]
        return D.main(args)

    def calls(self):
        return [json.loads(x) for x in (self.root / "calls.jsonl").read_text().splitlines()]

    @unittest.skipIf(os.name == "nt", "fake devin is a shebang script")
    def test_whole_run_ladder_ids_and_report(self):
        self.assertEqual(self.drive(), 0)
        calls = self.calls()
        self.assertEqual(calls[0]["id"], "dv050")            # fence check, ids continue after the ledger's
        self.assertIn("write_blocked", calls[0]["prompt_tail"])
        maxes = [c for c in calls if c["model"] == D.MAX_MODEL]
        self.assertEqual(len(maxes), 1)                      # the deferral got exactly one free max pass
        self.assertIn("FILTERS=--addr 0x00402000", maxes[0]["prompt_tail"])
        self.assertTrue(all(c["model"] in ("swe", D.MAX_MODEL) for c in calls))   # nothing paid
        D.main(["--root", str(self.root), "--report"])
        rep = (self.root / "build" / "laneb" / "report.md").read_text()
        self.assertIn("0x00401000\tCar_Reset", rep)
        self.assertIn("max:big-ready:swe-2-1-max | 1 | 1 | 0", rep)

    @unittest.skipIf(os.name == "nt", "fake devin is a shebang script")
    def test_dead_worker_claims_are_released_and_recovered_once(self):
        drv = D.Driver(D.argparse.Namespace(root=str(self.root), db=None, devin=str(self.fake), goal_only=True,
                                            workers=1, max_workers=1, permission_mode="dangerous",
                                            model="swe", max_model=D.MAX_MODEL,
                                            worker_timeout=150, skip_fence_check=True, once=True))
        released = []
        drv.open_claims = lambda wid: ["0x00000bad"]
        drv.release = lambda wid, addrs, why: released.append((wid, tuple(addrs)))
        w = drv.launch(D.Job("band", "--addr 0x00000bad", 1, 1, 4, "swe", "big-ready", "0x00000bad"))
        w.proc.wait()
        drv.reap()
        self.assertEqual(released, [(w.wid, ("0x00000bad",))])
        self.assertEqual([(j.kind, j.addr) for j in drv.queue], [("recover", "0x00000bad")])
        drv.reap()
        self.assertEqual(len(drv.queue), 1)                  # recovery is queued once, not per reap

    @unittest.skipIf(os.name == "nt", "fake devin is a shebang script")
    def test_leaky_fence_stops_before_any_worker(self):
        os.environ["FAKE_LEAKY_FENCE"] = "1"
        self.assertEqual(self.drive(), 2)
        self.assertEqual(len(self.calls()), 1)
        self.assertFalse(list((self.root / "build").glob("fence-probe-*")))   # probe removed

    @unittest.skipIf(os.name == "nt", "fake devin is a shebang script")
    def test_fence_check_needs_a_summary(self):
        self.fake.write_text("#!/bin/sh\necho 'error: not logged in'\nexit 1\n")
        self.assertEqual(self.drive(), 2)

    @unittest.skipIf(os.name == "nt", "fake devin is a shebang script")
    def test_hanging_fence_check_is_stopped(self):
        self.fake.write_text("#!/bin/sh\nexec sleep 60\n")
        saved, D.FENCE_TIMEOUT_S = D.FENCE_TIMEOUT_S, 0.3
        try:
            started = time.time()
            self.assertEqual(self.drive(), 2)
            self.assertLess(time.time() - started, 20)
        finally:
            D.FENCE_TIMEOUT_S = saved

    @unittest.skipIf(os.name == "nt", "fake devin is a shebang script")
    def test_stop_marker_launches_nothing(self):
        (self.root / "state" / "STOP").write_text("")
        self.assertEqual(self.drive("--skip-fence-check"), 0)
        self.assertFalse((self.root / "calls.jsonl").exists())


if __name__ == "__main__":
    unittest.main()

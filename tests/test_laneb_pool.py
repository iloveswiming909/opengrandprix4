"""tools/laneb_pool.py and the driver's use of it: one pool holds lane B at a time, a rate limit hands it over,
standby drivers wait, and an auto driver switches pools and back."""
import argparse
import json
import os
import sqlite3
import sys
import tempfile
import time
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools"))
import laneb_driver as D  # noqa: E402
import laneb_pool as P  # noqa: E402


class Lease(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        self.a = P.Pool(self.root, "host:1")   # a Devin driver
        self.b = P.Pool(self.root, "host:2")   # an OpenCode driver

    def tearDown(self):
        self.tmp.cleanup()

    def test_only_one_driver_holds_lane_b(self):
        now = 1000.0
        self.assertTrue(self.a.try_acquire("devin", now))
        self.assertFalse(self.b.try_acquire("opencode", now + 1))
        self.assertTrue(self.a.holds("devin", now + 1))
        self.assertFalse(self.b.holds("opencode", now + 1))

    def test_rate_limit_hands_over_and_blocks_the_pool_until_reset(self):
        now = 1000.0
        self.a.try_acquire("devin", now)
        self.b.stand_by("opencode", now)
        self.assertEqual(self.a.standby_for("devin", now), ["opencode"])
        self.a.mark_exhausted("devin", now + 7200, "rate limit", now)
        self.assertIsNone(self.a.holder(now + 1))
        self.assertFalse(self.a.heartbeat("devin", now + 1))
        self.assertTrue(self.b.try_acquire("opencode", now + 2))
        self.assertFalse(self.a.try_acquire("devin", now + 3))            # exhausted and held
        self.assertTrue(self.b.heartbeat("opencode", now + 7200))
        self.assertFalse(self.a.try_acquire("devin", now + 7201))         # reset, but opencode still holds it
        self.b.mark_exhausted("opencode", now + 9000, "free model limit", now + 7300)
        self.assertTrue(self.a.try_acquire("devin", now + 7301))          # takeover back
        log = [e["event"] for e in self.a.read(now + 7301)["log"]]
        self.assertTrue(any("devin hands lane B over" in e for e in log))
        self.assertTrue(any(e.startswith("opencode takes lane B") for e in log))

    def test_stale_holder_is_taken_over(self):
        now = 1000.0
        self.a.try_acquire("devin", now)
        self.assertFalse(self.b.try_acquire("opencode", now + P.HEARTBEAT_STALE_S - 1))
        self.assertTrue(self.b.try_acquire("opencode", now + P.HEARTBEAT_STALE_S + 1))

    def test_same_driver_can_switch_pools_and_release(self):
        now = 1000.0
        self.a.try_acquire("devin", now)
        self.assertTrue(self.a.try_acquire("opencode", now + 1))
        self.assertTrue(self.a.holds("opencode", now + 1))
        self.a.release(now + 2)
        self.assertIsNone(self.a.holder(now + 2))

    def test_shorter_mark_does_not_shorten_a_longer_one(self):
        now = 1000.0
        self.a.mark_exhausted("devin", now + 7200, "rate limit", now)
        self.a.mark_exhausted("devin", now + 60, "token budget", now)
        self.assertEqual(self.a.exhausted_until("devin", now), now + 7200)
        self.a.clear("devin", now)
        self.assertEqual(self.a.exhausted_until("devin", now), 0.0)

    def test_stale_lock_is_broken(self):
        (self.root / "state").mkdir(exist_ok=True)
        self.a.lock.write_text("crashed")
        old = time.time() - P.LOCK_STALE_S - 5
        import os
        os.utime(self.a.lock, (old, old))
        self.assertTrue(self.a.try_acquire("devin"))

    def test_status_text(self):
        self.a.try_acquire("devin", time.time())
        self.assertIn("lane B holder: devin", P.status(self.root))


class _Proc:
    def poll(self):
        return 0


class Takeover(unittest.TestCase):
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
                          " CREATE TABLE attempts(id INTEGER PRIMARY KEY, addr INTEGER, ts REAL, summary TEXT);"
                          " INSERT INTO events(agent) VALUES('dv049'), ('oc051');")
        con.commit()
        con.close()
        self.saved = (D.POLL_S, D.LAUNCH_GAP_S, D.ADJUST_S)
        D.POLL_S, D.LAUNCH_GAP_S, D.ADJUST_S = 0.02, 0, 10**9

    def tearDown(self):
        D.POLL_S, D.LAUNCH_GAP_S, D.ADJUST_S = self.saved
        self.tmp.cleanup()

    def driver(self, backend="auto", **kw):
        ns = dict(root=str(self.root), db=None, devin="devin", opencode="opencode", goal_only=True, workers=1,
                  max_workers=1, permission_mode="dangerous", model="swe", max_model=D.MAX_MODEL,
                  oc_model="opencode/free-a", oc_max_model="opencode/free-b", worker_timeout=60,
                  token_budget_3h=0, sessions_db=None, skip_fence_check=True, once=True, backend=backend,
                  prefer="devin", failback=False)
        ns.update(kw)
        return D.Driver(argparse.Namespace(**ns))

    def fake_launches(self, drv, script):
        """script(backend, n) -> log text; records (wid, backend, model) per launch."""
        launched = []

        def launch(job):
            b = drv.backend
            wid = f"{b.prefix}{drv.next_n:03d}"
            drv.next_n += 1
            job.model = b.model_for(job)
            log = drv.out / "logs" / f"{wid}.log"
            log.write_text(script(b.name, len(launched)), encoding="utf-8")
            launched.append((wid, b.name, job.model))
            w = D.Worker(wid, job, _Proc(), log, time.time(), 8.0, log.open("r", encoding="utf-8"), b.name)
            drv.running.append(w)
            return w

        drv.launch = launch
        return launched

    def test_ids_continue_after_both_prefixes(self):
        self.assertEqual(self.driver().next_n, 52)

    def test_opencode_command_and_prompt(self):
        drv = self.driver()
        b = drv.backends["opencode"]
        pf = self.root / "build" / "scratch" / "oc052-prompt.txt"
        cmd = b.command(self.root, pf, "opencode/free-a")
        self.assertEqual(cmd[:4], ["opencode", "run", "--model", "opencode/free-a"])
        self.assertEqual(cmd[4:6], ["--title", "oc052-prompt"])
        self.assertIn("--print-logs", cmd)                           # shows a silent usage limit
        self.assertIn("build/scratch/oc052-prompt.txt", cmd[-1])
        self.assertEqual(b.env["GP4_FENCE"], "1")
        self.assertEqual(Path(b.env["OPENCODE_DB"]), self.root.resolve() / "build" / "laneb" / "opencode.db")
        p = D.build_prompt(self.root, "oc052", D.Job("band", "--max-size 256", 3, 3, 8, "", "small"), "opencode")
        self.assertIn("gp4-guard.js", p)
        self.assertTrue(p.endswith("ID=oc052 FILTERS=--max-size 256 N=3 COUNT=3 CAP=8"))
        self.assertEqual(b.models, ("opencode/free-a",))

    def test_opencode_rate_limit_text_is_recognised(self):
        self.assertIsNotNone(D.parse_rate_limit("AI_APICallError: status 429 Too Many Requests"))
        self.assertIsNotNone(D.parse_rate_limit("Error: free usage limit reached for this model"))
        # the real CLI's output (opencode-ai 1.19.6 against a mock 429, 2026-12-21)
        self.assertIsNotNone(D.parse_rate_limit("\x1b[91m\x1b[1mError: \x1b[0mRate limit exceeded. Please try again later."))
        self.assertIsNotNone(D.parse_rate_limit('{"type":"FreeUsageLimitError"}'))
        self.assertIsNone(D.parse_rate_limit('{"agent": "oc1", "accepted": ["0x00429fcd"]}'))

    def test_auto_driver_switches_pool_on_rate_limit(self):
        drv = self.driver()
        drv.peek_count = lambda job: 1 if job.band == "big-ready" else 0

        def script(backend, n):
            if backend == "devin":
                return "Error: Reached free model rate limit. Your limit will reset in 2 hours."
            return json.dumps({"agent": "oc", "accepted": [], "deferred": []})

        launched = self.fake_launches(drv, script)
        self.assertEqual(drv.run(), 0)
        self.assertEqual([b for _, b, _ in launched], ["devin", "opencode"])
        self.assertEqual(launched[1][2], "opencode/free-a")
        self.assertTrue(launched[1][0].startswith("oc"))
        pool = P.Pool(self.root, "x")
        self.assertGreater(pool.exhausted_until("devin"), time.time() + 3600)
        self.assertIsNone(pool.holder())                     # released on exit

    def test_single_pool_driver_stands_by_while_the_other_holds_lane_b(self):
        other = P.Pool(self.root, "elsewhere:9")
        self.assertTrue(other.try_acquire("opencode"))
        drv = self.driver(backend="devin")
        launched = self.fake_launches(drv, lambda b, n: json.dumps({"agent": "dv", "accepted": [], "deferred": []}))
        self.assertIsNone(drv.ensure_control(time.time()))
        self.assertFalse(drv.in_control)
        self.assertIsNone(drv.pick() if drv.in_control else None)
        self.assertEqual(launched, [])
        self.assertIn("devin", {s["backend"] for s in other.read()["standby"].values()})
        other.mark_exhausted("opencode", time.time() + 600, "free model limit")
        drv.ensure_control(time.time())
        self.assertTrue(drv.in_control)                      # takes over once opencode runs out
        self.assertEqual(drv.backend.name, "devin")

    def test_token_budget_hands_over_only_to_a_ready_pool(self):
        drv = self.driver(backend="devin")
        drv.ensure_control(time.time())
        self.assertFalse(drv.hand_over_for_budget(time.time(), 190_000_000))   # nobody waiting: keep it
        self.assertTrue(drv.in_control)
        P.Pool(self.root, "elsewhere:9").stand_by("opencode")
        self.assertTrue(drv.hand_over_for_budget(time.time(), 190_000_000))
        self.assertFalse(drv.in_control)
        self.assertTrue(P.Pool(self.root, "elsewhere:9").try_acquire("opencode"))

    def test_failback_returns_to_the_preferred_pool(self):
        drv = self.driver(failback=True)
        pool = P.Pool(self.root, "x")
        pool.mark_exhausted("devin", time.time() + 0.2, "rate limit")
        drv.ensure_control(time.time())
        self.assertEqual(drv.backend.name, "opencode")
        time.sleep(0.25)
        drv.ensure_control(time.time())
        self.assertEqual(drv.backend.name, "devin")

    def test_sticky_without_failback(self):
        drv = self.driver()
        pool = P.Pool(self.root, "x")
        pool.mark_exhausted("devin", time.time() + 0.2, "rate limit")
        drv.ensure_control(time.time())
        time.sleep(0.25)
        drv.ensure_control(time.time())
        self.assertEqual(drv.backend.name, "opencode")

    def test_failed_fence_in_auto_mode_benches_that_pool(self):
        drv = self.driver(skip_fence_check=False)
        drv.fence_check = lambda b=None: b.name != "devin"
        drv.ensure_control(time.time())
        self.assertEqual(drv.backend.name, "opencode")
        self.assertGreater(P.Pool(self.root, "x").exhausted_until("devin"), time.time() + 3600)

    def test_failed_fence_on_a_single_pool_stops(self):
        drv = self.driver(backend="opencode", skip_fence_check=False)
        drv.fence_check = lambda b=None: False
        self.assertEqual(drv.ensure_control(time.time()), 2)

    def ended(self, drv, text, rc=1, backend="opencode"):
        log = drv.out / "logs" / "oc900.log"
        log.write_text(text, encoding="utf-8")
        w = D.Worker("oc900", D.Job("band", "", 1, 1, 4, "m", "big"), _Proc(), log, time.time(), 8.0,
                     log.open("r", encoding="utf-8"), backend)
        return drv.limit_from(w, rc, D.parse_summary(text), text)

    def test_wait_doubles_without_a_reset_time_and_resets_on_success(self):
        drv, msg, waits = self.driver(), "Error: Rate limit exceeded. Please try again later.", []
        for _ in range(5):
            waits.append(round((self.ended(drv, msg) - time.time() - D.RATE_LIMIT_PAD_S) / 60))
        self.assertEqual(waits, [30, 60, 120, 240, 240])
        self.assertIsNone(self.ended(drv, 'Rate limit exceeded\n\x1b[0m{"agent": "oc900", "accepted": []}', rc=0))
        self.assertEqual(drv.strikes["m"], 0)

    def test_workers_in_flight_share_one_strike(self):
        drv = self.driver()
        drv.model_out["m"] = self.ended(drv, "Rate limit exceeded")
        self.ended(drv, "Rate limit exceeded")
        self.assertEqual(drv.strikes["m"], 1)

    def test_masked_limit_is_caught_after_two_dead_workers(self):
        drv = self.driver()
        got = [self.ended(drv, "Error: Unexpected server error") for _ in range(3)]
        self.assertEqual([g is None for g in got], [True, False, True])

    def test_limit_during_the_fence_check_is_not_a_fence_failure(self):
        drv = self.driver(backend="opencode", skip_fence_check=False)

        def limited(b=None):
            drv.limited["opencode"] = time.time() + 1800
            return False

        drv.fence_check = limited
        self.assertIsNone(drv.ensure_control(time.time()))    # waits instead of stopping
        self.assertLess(P.Pool(self.root, "x").exhausted_until("opencode"), time.time() + 3600)

    # --- several OpenCode models, large functions last, Devin's second pass
    def multi(self, **kw):
        return self.driver(oc_models="m1, opencode/m2,m3,m1", **kw)

    def record(self, drv, *rows):
        with (drv.out / "driver.jsonl").open("a", encoding="utf-8") as fh:
            fh.writelines(json.dumps(r) + "\n" for r in rows)

    def worker(self, drv, model, text="", backend="opencode", kind="band", addr=None, wid="oc901"):
        log = drv.out / "logs" / f"{wid}.log"
        log.write_text(text, encoding="utf-8")
        w = D.Worker(wid, D.Job(kind, "", 1, 1, 4, model, "mid", addr), _Proc(), log, time.time(), 8.0,
                     log.open("r", encoding="utf-8"), backend)
        return w

    def test_models_are_listed_once_with_full_ids(self):
        self.assertEqual(self.multi().backends["opencode"].models, ("opencode/m1", "opencode/m2", "opencode/m3"))

    def test_workers_spread_over_models_and_skip_one_that_is_out(self):
        drv = self.multi()
        b = drv.backends["opencode"]
        picks = []
        for i in range(4):
            m = drv.next_model(b)
            drv.running.append(self.worker(drv, m, wid=f"oc91{i}"))
            picks.append(m[-2:])
        self.assertEqual(picks, ["m1", "m2", "m3", "m1"])
        drv.running = []
        drv.model_out["opencode/m2"] = time.time() + 900
        self.assertEqual(drv.next_model(b), "opencode/m1")     # the best ranked that is up

    def test_one_limited_model_keeps_the_pool_running_until_all_are_out(self):
        drv = self.multi(prefer="opencode")
        drv.ensure_control(time.time())
        drv.open_claims = lambda wid: ["0x00401000"]
        drv.release = lambda *a: None
        for i, m in enumerate(("m1", "m2", "m3")):
            self.assertTrue(drv.in_control)
            rec = drv.finish(self.worker(drv, f"opencode/{m}", "Rate limit exceeded.", wid=f"oc92{i}"), 1, False)
            self.assertTrue(rec["rate_limited"])
        self.assertFalse(drv.in_control)
        self.assertGreater(P.Pool(self.root, "x").exhausted_until("opencode"), time.time() + 1500)
        self.assertEqual(len(self.multi().model_out), 3)       # a restarted driver still knows
        self.assertIn("opencode/m2: out until", P.status(self.root))
        P.Pool(self.root, "x").clear("opencode")
        self.assertEqual(P.Pool(self.root, "x").models_out(), {})
        drv.ensure_control(time.time())
        self.assertEqual(drv.backend.name, "devin")

    def test_opencode_takes_large_functions_last(self):
        names = [b.name for b in D.bands_for("opencode", D.bands())]
        self.assertEqual(names[:2], ["mid-ready", "small-ready"])
        self.assertTrue(all(n.startswith("big") for n in names[-4:]))
        self.assertEqual(D.bands_for("devin", D.bands())[0].name, "big-ready")

    def test_opencode_deferral_waits_for_devin_and_survives_a_restart(self):
        drv = self.multi(prefer="opencode")
        drv.ensure_control(time.time())
        text = json.dumps({"agent": "oc901", "accepted": [], "deferred": [{"addr": "0x00402000", "why": "x"}]})
        drv.finish(self.worker(drv, "opencode/m1", text), 0, False)
        self.assertEqual([(j.kind, j.addr, j.pool) for j in drv.queue], [("max", "0x00402000", "devin")])
        self.assertIsNone(drv.from_queue())                    # not on OpenCode
        self.assertIn("0x00402000 (mid)", D.report(self.root))
        drv.pool.release()
        again = self.driver(prefer="devin")
        again.ensure_control(time.time())
        self.assertEqual(again.from_queue().addr, "0x00402000")
        self.record(again, {"id": "dv902", "backend": "devin", "kind": "max", "addr": "0x00402000", "band": "mid",
                            "summary": {"agent": "dv902"}, "model": "x", "wall_s": 1})
        self.assertEqual(D.awaiting_second_pass(D.read_records(drv.out / "driver.jsonl")), {})

    def test_second_pass_is_dropped_once_the_function_is_no_longer_deferred(self):
        drv = self.driver()
        drv.ensure_control(time.time())
        con = sqlite3.connect(self.root / "state" / "gp4re.sqlite")
        con.execute("INSERT INTO ledger VALUES(?, 'accepted', NULL)", (0x402000,))
        con.commit()
        con.close()
        drv.queue_second_pass("0x00402000", "mid")
        self.assertIsNone(drv.from_queue())

    def test_opencode_timeout_defers_what_it_tried_and_releases_the_rest(self):
        drv = self.multi(prefer="opencode", oc_worker_timeout=30)
        drv.ensure_control(time.time())
        w = self.worker(drv, "opencode/m1", "still working")
        self.assertEqual((drv.timeout_min(w), drv.timeout_min(self.worker(drv, "swe", backend="devin"))), (30, 60))
        released, deferred = [], []
        drv.open_claims = lambda wid: ["0x00401000", "0x00402000"]
        drv.tried_since = lambda addr, since: addr == "0x00401000"
        drv.defer = lambda wid, addr, why: deferred.append(addr) or True
        drv.release = lambda wid, addrs, why: released.extend(addrs)
        rec = drv.finish(w, 1, True)
        self.assertEqual((deferred, released), (["0x00401000"], ["0x00402000"]))
        self.assertEqual(rec["timeout_deferred"], ["0x00401000"])
        self.assertNotIn("opencode/m1", drv.model_out)         # slow is not limited
        self.assertEqual(drv.dead, {})
        self.assertIn(("0x00401000", "devin"), [(j.addr, j.pool) for j in drv.queue])

    def test_a_second_pass_cut_short_by_a_limit_runs_again(self):
        drv = self.driver()
        drv.ensure_control(time.time())
        drv.open_claims = lambda wid: ["0x00402000"]
        drv.release = lambda *a: None
        w = self.worker(drv, "x", "Reached free model rate limit. Your limit will reset in 2 hours.", "devin", "max",
                        "0x00402000")
        drv.finish(w, 1, False)
        self.assertEqual([(j.kind, j.addr) for j in drv.queue], [("max", "0x00402000")])

    def test_fence_check_tries_the_next_model_but_stops_on_a_leak(self):
        for leak, want in ((False, 3), (True, 1)):
            drv = self.multi(backend="opencode", skip_fence_check=False)
            calls = []

            def check(b=None):
                calls.append(1)
                drv.fence_leaked = leak
                return False

            drv.fence_check = check
            self.assertEqual(drv.ensure_control(time.time()), 2)
            self.assertEqual(len(calls), want)

    # --- ranked models from several providers
    def test_default_list_is_ranked_with_the_reserve_last(self):
        b = self.driver(oc_model=None).backends["opencode"]
        self.assertEqual(b.models, D.OC_MODELS + D.OC_SECOND + D.OC_RESERVE)
        self.assertEqual(b.second, D.OC_SECOND)
        self.assertEqual(b.reserve, D.OC_RESERVE)
        b = self.driver(oc_models="default,cerebras/inkling-2-small").backends["opencode"]
        self.assertEqual(b.models[len(D.OC_MODELS)], "cerebras/inkling-2-small")

    def test_pay_as_you_go_providers_are_not_used_by_default(self):
        self.assertFalse([m for m in D.OC_MODELS + D.OC_RESERVE if D.provider(m) == "mistral"])
        self.assertTrue(all(m.endswith(":free") for m in D.OC_MODELS + D.OC_RESERVE if m.startswith("openrouter/")))

    def test_errors_say_what_is_out_and_for_how_long(self):
        now = 1_800_000_000.0
        glm = "openrouter/z-ai/glm-5.3:free"
        day = D.next_utc_midnight(now) + D.RATE_LIMIT_PAD_S
        for model, text, want in (       # texts as the 1.19.6 CLI prints them
            (glm, "Error: Rate limit exceeded: free-models-per-day. Add 10 credits", ("openrouter/*", day)),
            (glm, "Error: Rate limit exceeded: free-models-per-min.", ("openrouter/*", now + 120)),
            (glm, "Error: Provider returned error", (glm, now + 1800)),
            (glm, "\x1b[91mError: \x1b[0mInvalid API key", ("openrouter/*", now + 86400)),
            ("mistral/x", "Error: Payment Required: You need to enable pay-as-you-go", ("mistral/*", now + 86400)),
            ("mistral/x", "Error: Forbidden: This model is not available in your subscription tier.",
             ("mistral/x", now + 86400)),
            ("cerebras/x", "Error: Too Many Requests: Tokens per day limit exceeded", ("cerebras/x", day)),
            ("cerebras/x", "Error: Too Many Requests: Tokens per minute limit exceeded", ("cerebras/x", now + 120)),
            ("opencode/x", "Error: Rate limit exceeded. Please try again later.", None),
            ("opencode/muse", "Error: This model is not available in your region", ("opencode/muse", now + 86400)),
        ):
            self.assertEqual(D.oc_error(model, text, now), want, text)

    def test_a_keyed_provider_gets_one_worker_and_an_account_limit_takes_all_its_models(self):
        drv = self.driver(oc_models="openrouter/a:free,openrouter/b:free,m1", prefer="opencode")
        drv.ensure_control(time.time())
        b = drv.backends["opencode"]
        w = self.worker(drv, drv.next_model(b), "Error: Rate limit exceeded: free-models-per-day.")
        self.assertEqual(w.job.model, "openrouter/a:free")
        drv.running.append(w)
        self.assertEqual(drv.next_model(b), "opencode/m1")
        drv.running = []
        drv.finish(w, 1, False)
        self.assertTrue(drv.is_out("openrouter/b:free", time.time()))
        self.assertTrue(drv.in_control)
        self.assertEqual(drv.next_model(b), "opencode/m1")
        self.assertIn("openrouter/*: out until", P.status(self.root))

    def test_no_model_free_for_another_worker(self):
        drv = self.driver(oc_models="openrouter/a:free")
        drv.running = [self.worker(drv, "openrouter/a:free")]
        self.assertIsNone(drv.next_model(drv.backends["opencode"]))

    def test_reserve_models_run_only_while_devin_is_out(self):
        drv = self.driver(oc_models="m1,nemotron-3.5-lightning-free", prefer="opencode")
        now = time.time()
        drv.ensure_control(now)
        b = drv.backends["opencode"]
        self.assertEqual(b.reserve, ("opencode/nemotron-3.5-lightning-free",))
        drv.running = [self.worker(drv, "opencode/m1")]
        self.assertEqual(drv.next_model(b), "opencode/m1")     # a second worker, not the reserve
        drv.running = []
        drv.model_out["opencode/m1"] = now + 3600
        drv.ensure_control(now)
        self.assertEqual(drv.backend.name, "devin")
        drv.limited["devin"] = now + 3600
        drv.pool.mark_exhausted("devin", now + 3600, "rate limit")
        drv.in_control = False
        drv.ensure_control(now)
        self.assertEqual((drv.backend.name, drv.next_model(b)), ("opencode", "opencode/nemotron-3.5-lightning-free"))

    def test_a_one_worker_account_alone_does_not_keep_lane_b_from_devin(self):
        drv = self.driver(oc_models="m1,cerebras/inkling-2-small", prefer="opencode")
        now = time.time()
        drv.ensure_control(now)
        drv.model_out["opencode/m1"] = now + 3600
        drv.ensure_control(now)
        self.assertEqual(drv.backend.name, "devin")

    def test_second_choices_run_only_when_no_first_choice_can_and_before_devin(self):
        drv = self.driver(oc_models="m1,flint-v1.1-free,openrouter/a:free", prefer="opencode")
        now = time.time()
        drv.ensure_control(now)
        b = drv.backends["opencode"]
        drv.running = [self.worker(drv, "opencode/m1"), self.worker(drv, "opencode/m1")]
        self.assertEqual(drv.next_model(b), "openrouter/a:free")
        drv.running.append(self.worker(drv, "openrouter/a:free"))
        self.assertEqual(drv.next_model(b), "opencode/m1")            # doubled up, not demoted Flint
        drv.model_out["opencode/m1"] = now + 3600
        self.assertEqual(drv.next_model(b), "opencode/flint-v1.1-free")
        drv.ensure_control(now)
        self.assertEqual(drv.backend.name, "opencode")                # Devin waits while Flint can run

    def test_failback_waits_until_opencode_has_a_real_model_again(self):
        drv = self.driver(oc_models="m1,nemotron-3.5-lightning-free", prefer="opencode", failback=True)
        now = time.time()
        drv.ensure_control(now)
        drv.model_out["opencode/m1"] = now + 3600
        drv.ensure_control(now)
        self.assertEqual((drv.backend.name, drv.in_control), ("devin", True))
        released = []
        real, drv.pool.try_acquire = drv.pool.try_acquire, lambda *x: released.append(x) or real(*x)
        drv.ensure_control(now)
        self.assertEqual((drv.backend.name, released), ("devin", []))  # no swinging between the pools
        drv.model_out.clear()
        drv.ensure_control(now)
        self.assertEqual(drv.backend.name, "opencode")

    def test_a_worker_silently_retrying_on_a_usage_limit_is_stopped_and_its_model_benched(self):
        line = ('timestamp=2026-12-22T11:10:09Z level=ERROR message="stream error" modelID=m1 '
                'error.error="AI_APICallError: Free usage limit reached. subscribe to keep going"')
        self.assertTrue(D.waiting_on_limit(f"work\n{line}\n"))
        self.assertFalse(D.waiting_on_limit(f"{line}\nand it went on\n"))
        self.assertTrue(D.waiting_on_limit('level=ERROR message="stream error" error.error="ProviderHeaderTimeoutError: '
                                           'Provider response headers timed out after 300000ms"'))
        drv = self.driver(oc_models="m1,m2", prefer="opencode")
        drv.ensure_control(time.time())
        w = self.worker(drv, "opencode/m1", line, addr="0x00401000")
        w.proc.poll, w.proc.wait = lambda: None, lambda: 1
        killed, drv.kill = [], lambda x: killed.append(x.wid)
        drv.running = [w]
        self.assertEqual(drv.reap(), [])                              # one sighting is not enough
        w.limit_since -= D.LIMIT_GRACE_S
        rec = drv.reap()[0]
        self.assertEqual((killed, rec["timed_out"], rec["rate_limited"]), (["oc901"], False, True))
        self.assertTrue(drv.is_out("opencode/m1", time.time()))
        self.assertEqual(drv.next_model(drv.backends["opencode"]), "opencode/m2")

    def test_a_model_whose_workers_keep_stopping_without_a_summary_is_benched(self):
        drv = self.driver(oc_models="m1,m2", prefer="opencode")
        drv.ensure_control(time.time())
        for i in range(D.DEAD_WORKERS):
            self.assertFalse(drv.is_out("opencode/m1", time.time()))
            drv.finish(self.worker(drv, "opencode/m1", "thinking...", wid=f"oc92{i}"), 0, False)
        self.assertTrue(drv.is_out("opencode/m1", time.time()))

    # --- Claude workers fill the slots the pool in control cannot
    def filler(self, free=8.0, **kw):
        real, D.free_gb = D.free_gb, lambda: free          # not this PC's memory
        self.addCleanup(setattr, D, "free_gb", real)
        drv = self.driver(**{**dict(oc_models="m1", prefer="opencode", claude=sys.executable, claude_fill=True,
                                    claude_max_workers=2, workers=4, max_workers=4), **kw})
        drv.ensure_control(time.time())
        drv.fenced.add("claude")
        drv.peek_count = lambda job: 1
        n = iter(range(100, 200))

        def launch(job, b=None):
            w = self.worker(drv, "sonnet", backend=(b or drv.backend).name, wid=f"cc{next(n)}")
            w.proc.poll = lambda: None
            drv.running.append(w)
            return w
        drv.launch = launch
        return drv

    def test_claude_fills_free_slots_up_to_its_cap_and_stops_at_the_plan_limit(self):
        gap, D.LAUNCH_GAP_S = D.LAUNCH_GAP_S, 0
        try:
            drv = self.filler()
            drv.fill_with_claude()
            self.assertEqual([w.backend for w in drv.running], ["claude", "claude"])
            self.assertEqual(drv.backend.name, "opencode")
            info = {"type": "rate_limit_event", "rate_limit_info": {"status": "rejected", "resetsAt": time.time() + 9e5}}
            w = self.worker(drv, "sonnet", json.dumps(info), backend="claude", wid="cc300")
            rec = drv.finish(w, 1, False)
            self.assertTrue(rec["rate_limited"])
            self.assertLess(rec["rate_limit_until"], time.time() + D.CLAUDE_RETRY_S + 5)   # a reset by hand is noticed
            self.assertTrue(drv.in_control)                                               # the pool in control goes on
            drv.running = []
            drv.fill_with_claude()
            self.assertEqual(drv.running, [])
            drv.limited["claude"] = 0
            drv.fill_with_claude()
            self.assertEqual(len(drv.running), 1)                                         # one worker tries the plan
            (self.root / "state" / "STOP").write_text("")
            drv.running, drv.claude_probing = [], False
            drv.fill_with_claude()
            self.assertEqual(drv.running, [])
        finally:
            D.LAUNCH_GAP_S = gap

    def test_a_claude_fence_limit_does_not_drop_lane_b_control(self):
        drv = self.filler()
        drv.backend = drv.backends["claude"]       # fence_check leaves the filler there while its probe runs
        info = {"type": "rate_limit_event", "rate_limit_info": {"status": "rejected", "resetsAt": time.time() + 9e5}}
        w = self.worker(drv, "sonnet", json.dumps(info), backend="claude", kind="fence", wid="cc303")
        self.assertTrue(drv.finish(w, 1, False)["rate_limited"])
        self.assertTrue(drv.in_control)

    def test_claude_alone_needs_no_other_pool_and_no_lease(self):
        gap, D.LAUNCH_GAP_S = D.LAUNCH_GAP_S, 0
        self.addCleanup(setattr, D, "LAUNCH_GAP_S", gap)
        drv = self.filler(backend="claude")
        drv.fill_with_claude()
        self.assertEqual([w.backend for w in drv.running], ["claude", "claude"])
        self.assertIsNone(drv.pool.holder(time.time()))
        for w in drv.running:
            w.fh.close()

    def test_claude_does_not_launch_on_low_memory(self):
        drv = self.filler(free=1.9)
        drv.fill_with_claude()
        self.assertEqual(drv.running, [])

    def test_a_claude_worker_on_paid_credits_is_stopped(self):
        drv = self.filler()
        ok = {"type": "rate_limit_event", "rate_limit_info": {"status": "allowed", "isUsingOverage": False}}
        paid = {"type": "rate_limit_event", "rate_limit_info": {"status": "allowed", "isUsingOverage": True}}
        self.assertFalse(drv.stuck_on_limit(self.worker(drv, "sonnet", json.dumps(ok), backend="claude", wid="cc301")))
        w = self.worker(drv, "sonnet", json.dumps(paid), backend="claude", wid="cc302")
        self.assertTrue(drv.stuck_on_limit(w))
        self.assertTrue(drv.finish(w, 1, False)["rate_limited"])

    def test_claude_worker_command_env_and_summary(self):
        b = self.filler().backends["claude"]
        os.environ["ANTHROPIC_API_KEY"], os.environ["CLAUDECODE"] = "x", "1"
        try:
            env = D.worker_env(b, "cc1", self.root)
        finally:
            del os.environ["ANTHROPIC_API_KEY"], os.environ["CLAUDECODE"]
        self.assertFalse([k for k in env if k.upper().startswith(("ANTHROPIC", "CLAUDE"))])     # the plan, never an API key
        pf = self.root / "build" / "scratch" / "cc1-prompt.txt"
        pf.parent.mkdir(parents=True, exist_ok=True)
        pf.write_text("x")
        cmd = b.command(self.root, pf, "sonnet")
        self.assertEqual(cmd[1:4], ["-p", "--agent", "gp4-worker"])
        self.assertNotIn("--dangerously-skip-permissions", cmd)
        log = json.dumps({"type": "result", "result": 'done\n{"agent": "cc1", "accepted": ["0x1"], "deferred": []}'})
        self.assertEqual(D.parse_summary(D.claude_log(log)[0])["accepted"], ["0x1"])
        self.assertIn("CAP=4", D.build_prompt(self.root, "cc1", D.Job("band", "", 1, 1, 4, "sonnet", "big"), "claude"))

    def test_a_model_back_from_a_limit_gets_one_worker_until_it_is_proven(self):
        drv = self.driver(oc_models="m1", prefer="opencode")
        now = time.time()
        drv.ensure_control(now)
        b = drv.backends["opencode"]
        drv.model_out["opencode/m1"] = now - 1
        self.assertEqual(drv.next_model(b), "opencode/m1")
        w = self.worker(drv, "opencode/m1", '{"agent": "oc901", "accepted": []}')
        drv.running = [w]
        self.assertIsNone(drv.next_model(b))                       # the slot can go to Claude
        w.started -= D.PROVEN_S + 1
        self.assertEqual(drv.next_model(b), "opencode/m1")
        w.started, drv.running = now, []
        drv.finish(w, 0, False)
        drv.running = [self.worker(drv, "opencode/m1")]
        self.assertEqual(drv.next_model(b), "opencode/m1")

    def test_a_claim_line_is_not_a_summary(self):
        claim = '{"agent": "oc901", "empty": false, "claimed": [{"addr": "0x00401000"}]}'
        self.assertIsNone(D.parse_summary(claim))
        done = '{"agent": "oc901", "accepted": [], "deferred": []}'
        self.assertEqual(D.parse_summary(f"{done}\n{claim}")["accepted"], [])
        self.assertTrue(D.parse_summary('{"agent": "oc901", "empty": true}')["empty"])        # rests the band
        fence = '{"agent": "oc876", "write_blocked": true, "sweep_blocked": true}'            # the fence check's reply
        self.assertTrue(D.parse_summary(f"\u2717 Write failed\n{fence}")["write_blocked"])

    def test_workers_start_in_the_repository_whatever_pwd_was_inherited(self):
        drv = self.driver(oc_models="m1", prefer="opencode")
        drv.ensure_control(time.time())
        seen, real, old = {}, D.subprocess.Popen, os.environ.get("PWD")
        os.environ["PWD"] = "/somewhere/else"
        try:
            D.subprocess.Popen = lambda cmd, **kw: seen.update(kw) or _Proc()
            w = drv.launch(D.Job("band", "", 1, 1, 4, "", "mid"))
            w.fh.close()
        finally:
            D.subprocess.Popen = real
            os.environ.pop("PWD") if old is None else os.environ.update(PWD=old)
        self.assertEqual((seen["cwd"], seen["env"]["PWD"]), (drv.root, str(drv.root)))

    def test_devin_has_its_own_worker_cap(self):
        drv = self.driver(workers=6, max_workers=6, devin_max_workers=3)
        drv.backend = drv.backends["opencode"]
        self.assertEqual(drv.worker_cap(), 6)
        drv.backend = drv.backends["devin"]
        self.assertEqual(drv.worker_cap(), 3)

    def test_models_without_a_key_are_left_out(self):
        a = self.setup_args(oc_models="m1,openrouter/a:free,cerebras/b")
        b = D.make_backends(a, self.root)["opencode"]
        saved = D.keys_seen
        try:
            D.keys_seen = lambda *x: {"openrouter"}
            self.assertEqual(D.drop_keyless(a, b, self.root), ("opencode/m1", "openrouter/a:free"))
            self.assertEqual(D.oc_models(a), ("opencode/m1", "openrouter/a:free"))
            D.keys_seen = lambda *x: None                      # cannot tell: keep them, errors decide
            self.assertEqual(D.drop_keyless(a, b, self.root), b.models)
        finally:
            D.keys_seen = saved

    def test_qwen_runs_without_thinking(self):
        cfg = json.loads((REPO / D.OC_CONFIG).read_text())["provider"]["cerebras"]["models"]["qwen-3.8-27b"]
        self.assertEqual(cfg["options"]["reasoningEffort"], "none")     # it thought until its reply limit on a packet

    def test_nvidia_needs_a_key_and_an_upstream_limit_leaves_the_other_openrouter_models(self):
        drv = self.driver(oc_models="openrouter/a:free,openrouter/b:free,nvidia/x/kimi", prefer="opencode")
        drv.ensure_control(time.time())
        b = drv.backends["opencode"]
        w = self.worker(drv, "openrouter/a:free", "Error: [Decart] a:free is temporarily rate-limited upstream.")
        drv.finish(w, 1, False)
        self.assertEqual(drv.next_model(b), "openrouter/b:free")
        drv.running = [self.worker(drv, "openrouter/b:free")]
        self.assertEqual(drv.next_model(b), "nvidia/x/kimi")
        drv.running.append(self.worker(drv, "nvidia/x/kimi"))
        self.assertIsNone(drv.next_model(b))
        self.assertIn("nvidia", D.KEYED)

    def test_config_adds_the_models_the_cli_does_not_know(self):
        cfg = json.loads((REPO / D.OC_CONFIG).read_text())["provider"]
        self.assertIn("z-ai/glm-5.3:free", cfg["openrouter"]["models"])
        self.assertEqual(cfg["opencode"]["models"]["muse-ember-1.1-free"]["provider"]["npm"], "@ai-sdk/openai")

    def setup_args(self, **kw):
        ns = dict(root=str(self.root), devin=sys.executable, opencode=sys.executable, model="swe",
                  max_model=D.MAX_MODEL, oc_model="opencode/a", oc_max_model="opencode/b", backend="auto",
                  prefer="devin", permission_mode="dangerous")
        ns.update(kw)
        return argparse.Namespace(**ns)

    def test_missing_cli_falls_back_to_the_other_pool_without_touching_the_lease(self):
        a = self.setup_args(devin="no-such-devin-cli")
        self.assertTrue(D.check_setup(a))
        self.assertEqual(a.backend, "opencode")
        self.assertFalse((self.root / "state" / "laneb-pool.json").exists())

    def test_no_usable_pool_stops_cleanly(self):
        self.assertFalse(D.check_setup(self.setup_args(backend="devin", devin="no-such-devin-cli")))
        self.assertEqual(D.main(["--root", str(self.root), "--devin", "no-such-devin-cli"]), 2)

    def test_placeholder_model_is_refused(self):
        a = self.setup_args(oc_model="opencode/<free-model>")
        self.assertTrue(D.check_setup(a))
        self.assertEqual(a.backend, "devin")

    def test_both_pools_present_stays_auto(self):
        a = self.setup_args()
        self.assertTrue(D.check_setup(a))
        self.assertEqual(a.backend, "auto")

    def test_vibe_is_manual_only_never_part_of_auto_rotation(self):
        self.assertEqual(D.backend_order(self.setup_args()), ["devin", "opencode"])
        self.assertEqual(D.backend_order(self.setup_args(prefer="opencode")), ["opencode", "devin"])
        self.assertEqual(D.backend_order(self.setup_args(backend="vibe")), ["vibe"])


if __name__ == "__main__":
    unittest.main()

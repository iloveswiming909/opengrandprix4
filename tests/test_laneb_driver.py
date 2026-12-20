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
        self.assertEqual(D.adjust(6, 2.5, 0, 2, 8), 5)
        self.assertEqual(D.adjust(6, 8.0, 2, 2, 8), 5)
        self.assertEqual(D.adjust(6, 8.0, 0, 2, 8), 7)
        self.assertEqual(D.adjust(8, 8.0, 0, 2, 8), 8)
        self.assertEqual(D.adjust(2, 1.0, 5, 2, 8), 2)
        self.assertEqual(D.adjust(6, 4.0, 1, 2, 8), 6)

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
                          " CREATE TABLE attempts(id INTEGER PRIMARY KEY, addr INTEGER, ts REAL, summary TEXT);"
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
                                            worker_timeout=150, skip_fence_check=True, once=True))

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
    def test_stop_marker_launches_nothing(self):
        (self.root / "state" / "STOP").write_text("")
        self.assertEqual(self.drive("--skip-fence-check"), 0)
        self.assertFalse((self.root / "calls.jsonl").exists())


if __name__ == "__main__":
    unittest.main()

"""tools/adopt_types.py item-30 link check: after adopting a header the whole accepted set is
rebuilt and linked, so a renamed field fails at adoption time and not at the next accept
(p8 s1: the unk_010/object_010 rename broke every commit-time full link)."""
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools"))
import adopt_types  # noqa: E402

HEADER = """// X: proposed shared type, laptop draft.
#ifndef GP4_TYPES_PROPOSED_X_H
#define GP4_TYPES_PROPOSED_X_H
#include <stdint.h>
#pragma pack(push, 1)
struct X {
    int32_t value;      // +0x00 confirmed
    uint8_t pad004[8];
};
#pragma pack(pop)
static_assert(offsetof(X, value) == 0x0, "x86");
static_assert(sizeof(X) == 0xc, "x86");
#endif
"""

CHECK_ROW = {"header": "X.h", "pass": True, "kind": "plain", "rows": 3, "structs": {}}


class LinkCheck(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        prop = self.root / "include" / "gp4" / "types" / "proposed"
        prop.mkdir(parents=True)
        (prop / "X.h").write_text(HEADER, encoding="utf-8")
        (self.root / "build" / "types").mkdir(parents=True)
        (self.root / "build" / "types" / "check.json").write_text(json.dumps([CHECK_ROW]), encoding="utf-8")
        patchers = [
            mock.patch.object(adopt_types, "REPO", self.root),
            mock.patch.object(adopt_types, "PROPOSED", prop),
            mock.patch.object(adopt_types, "TYPES", self.root / "include" / "gp4" / "types"),
        ]
        for p in patchers:
            p.start()
            self.addCleanup(p.stop)
        self.builds = []

    def run_main(self, *extra, build=None):
        def fake_build(files=None, root=None, out_dir=None, out_name="recon"):
            self.builds.append({"files": files, "out_name": out_name})
            return build if build is not None else {"gate": "build", "status": "pass", "objects": 700}
        argv = ["adopt_types.py", "--check", str(self.root / "build" / "types" / "check.json"), "X", *extra]
        with mock.patch.object(sys, "argv", argv), \
                mock.patch("gp4re.msvc.build_recon", side_effect=fake_build):
            return adopt_types.main()

    def test_passing_link_check_runs_once_and_returns_zero(self):
        self.assertEqual(self.run_main(), 0)
        self.assertEqual(len(self.builds), 1)
        self.assertIsNone(self.builds[0]["files"])          # None = the whole accepted set
        self.assertEqual(self.builds[0]["out_name"], "adopt-link")
        self.assertTrue((adopt_types.TYPES / "X.h").exists())     # the adoption itself still happened

    def test_failing_link_check_returns_one(self):
        rc = self.run_main(build={"gate": "build", "status": "fail", "file": "src/gp4/c/005a/005a7f80.cpp",
                                  "log": "error C2039: 'unk_010': is not a member"})
        self.assertEqual(rc, 1)

    def test_skip_link_check_never_builds(self):
        self.assertEqual(self.run_main("--skip-link-check"), 0)
        self.assertEqual(self.builds, [])

    def test_refused_header_means_no_link_check(self):
        (self.root / "build" / "types" / "check.json").write_text(
            json.dumps([dict(CHECK_ROW, **{"pass": False})]), encoding="utf-8")
        self.assertEqual(self.run_main(), 0)                # nothing adopted, nothing to check
        self.assertEqual(self.builds, [])
        self.assertFalse((adopt_types.TYPES / "X.h").exists())


if __name__ == "__main__":
    unittest.main()

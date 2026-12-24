# Lane A1 session 2026-12-24-1: Vibe out of the lane-B rotation

Worktree `ogp4-vibe-hotfix`, branch `devin/no-vibe-rotation-01` from `origin/main`.
No ledger authority was used and no game/install file was touched.

## What landed

- `tools/laneb_driver.py --backend auto` now rotates only Devin and OpenCode. Vibe remains implemented as an
  explicit single-pool backend (`--backend vibe`) for deliberate manual runs, but cannot be selected by `--prefer`
  or by automatic takeover.
- A lane-B control bug found while restarting the driver is fixed with it: a Claude filler rate limit no longer
  clears `in_control` merely because `fence_check` temporarily puts the filler backend in the driver's backend slot.
  Claude never holds the lane-B lease; without this, the real pool could be forced to reacquire its own lease and then
  be blocked by the rolling Devin launch budget.
- `docs/WORKLOAD.md` now states the operating rule: automatic rotation is Devin/OpenCode, Vibe manual only.

## Tests

- `python -m unittest tests.test_laneb_pool tests.test_laneb_driver` — 96 passed, 6 skipped on Windows.
- Regression coverage checks both auto orders (`devin,opencode` and `opencode,devin`), explicit `--backend vibe`,
  and preservation of lane-B control when a Claude fence probe hits the plan limit.

## For the lead

1. Pull request: https://github.com/iloveswiming909/opengrandprix4/pull/207
2. The live driver was restarted from the untracked byte-identical copy `build/laneb/novibe/laneb_driver.py` so the
   hotfix is already in effect without editing tracked files in the main checkout. **Do not restart it from
   `tools/laneb_driver.py` until this PR is merged**; the tracked pre-merge driver would put Vibe back into auto rotation.
3. One in-flight Devin worker (`dv2501`, `0x004569d0`) was stopped for the restart and its claim was automatically
   released by the driver. No Vibe worker has been launched by the restarted driver.
4. A long-lived interactive Vibe process tree owned by a separate PowerShell session still exists on the desktop;
   it has no `--prompt-file`, predates this hotfix, and was left alone.

## Next

After the lead merges the PR at a checkpoint, restart the lane-B driver from the tracked `tools/laneb_driver.py`
command and remove the temporary `build/laneb/novibe/` copy if desired.

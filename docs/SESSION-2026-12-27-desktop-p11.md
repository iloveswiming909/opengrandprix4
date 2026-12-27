# Session 2026-12-27, desktop, production-11 (interim: stopped at the usage limit, about 02:55)

## State
- Main checkout: `desktop/production-11`. Side tree: `../ogp4-p11`, branch `desktop/p11-oracle` (all gp4re changes).
  Neither is pushed; no PR. The note is interim: no export, sweep, STATE update or laptop names file yet.
- The full regress is due at 03:00 on the main checkout. No gp4re/ or constants.json change there until it ends.
  Triage it first: `build/lead-20261227/nightcmp.py 20261227`.
- Large functions accepted by Opus this session: 21 (workers' figures; the 1-in-20 source audit is not done).
  The callback stub in 0x004a6fa0's spec was tested with three wrong variants; the gate rejected all three.
- 0x00481020, 0x00517800 and 0x0051782b were re-accepted: they now return the registers their callers read.

## Side branch (items 53, 54, 57, 58, 59)
- 57: GetFullPathNameA and GetPrivateProfileStringA models.
- 53/59: liveness version 18 (constant loads, masks, COM calls, D3DX rows, false starts), pruned walk, an unknown
  exit ends only its own path, each switch walks its own jump table.
- 58: `files=` spec option (`gp4re/filedata.py`, `specs/files/`). The weather loader 0x004c78d0
  (`build/cand/004c78d0.cpp` in the side tree) has had no clean run; the last one gave no output in 100 s.
- 54: the target's own unwritten frame holds one byte per case; `stackfill=<byte>` pins it.
- Tests at the last run: emu_soundness 73, liveness + filedata + stubs_paths_ini 72, all pass. NOT clean: 14 errors
  in capture/gate_soundness/spec_valuesets (KeyError in `test_capture._spec`) and 2 errors in the
  gate_soundness/valuesets/stubs/correlated/struct_fill group. Cause not established; check before merging.
- Accepted functions whose live sets grew (58): all re-checked ones pass or are fixed above, except 0x00510bf3 (its
  original faults at 0x00494377 on probe cases: fix the spec) and four that timed out: 0x005501ae, 0x0055176b,
  0x00559dbf, 0x004e5a20 (rerun in side tree `build/log/grew4.txt`).

## Accept after the merge (they pass on the side tree)
`build/lead-20261227/after-merge.txt`: 0x0046b1a0 v5, 0x0044ad60 v4, 0x00466000 vm1-v8, 0x005a7740 v4, 0x005a7a10 v2,
0x0049d010 vm1-v2, 0x004c9560 vm1-v3, 0x004e83d0 v3, 0x00490970 v2 (no waiver needed), 0x004a58f0 vm1-v5,
0x004dd7f0 vm1-v6.

## Open large functions, by cause (partial; the full list is `build/lead-20261227/big.txt`)
| Cause | Functions |
|---|---|
| Worker running | 0x0049a1a0 (9,481 bytes) |
| Worker stopped at the limit, drafts in build/scratch | 0x00461b30, 0x00466d70, 0x004b0cf0, 0x004a1f30 |
| Input (spec) | 0x004d17c0 (faults at 0x004d17f4; try `stackfill=0`), 0x004da0e0 (0x004dcb11), 0x005ac050, 0x0050c980 |
| Body mismatch | 0x005d09b0 (edx is read through 0x005d1e30), 0x0045c2e0, 0x005c2b80, 0x005d13e0, 0x004da6b0, 0x004dc340 |
| Verify too slow at 120 s | 0x004d2fb0, 0x004798b0 (rerun in `build/log/sv55.txt`) |

## Waiters
Of the waiters on 0x0054acd3, 0x0046b1a0 and 0x00450710 probed so far, only 0x004db9c0 ran fully; it was requeued. The
others stop on their own blockers. `waiters2.txt` is only partly probed.

## Captures
`work probe --cases 0 --replay <session>` runs real states only. 0x004e64f0: 43 of 43 states of c1c_2 replay validly,
reaching 17 of 181 blocks. No renderer function with D3D pointers has a result yet (`rep1.txt`, still running). The
capture run and its steps are not prepared. Existing captures: 50 open functions (47,972 bytes) have a real or derived
state. 6.5 GB free on C:, and the nightly needs 5.

## Not started
Items 60, 51, 55, 56; more file images for the 88 file-content deferrals; the capture run steps.

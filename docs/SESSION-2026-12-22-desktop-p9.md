# Session 2026-12-22, desktop, production 9

Branch `desktop/production-9` from `checkpoint/laneb-rotation-01` (073fa22, merged as #177). Lead on Opus, no worker
waves (`prompts/lead.md`). Lane B has two pools, Devin and OpenCode, and the laptop runs on Codex
(`docs/WORKLOAD.md` section 8). Open items are rows in `docs/ITEMS.tsv`; this note does not list them again.

## 0. Checkpoint (11:30-12:00)

- `state/INGAME` created at 11:33. No live lane B worker: the driver started at 11:19 had launched only fence
  checks (oc852 and oc853 hit OpenCode's free limit, oc854 passed), then paused on `build/nightly/RUNNING` (the
  22 Dec nightly was still running). Two stale claims from dead drivers were released: 0x00490fe0 (oc760) and
  0x005b7c40 (oc812), both leases expired.
- 37 untracked lane B accepts (20-22 Dec) committed; each is `accepted` in the ledger.
- `origin/main` merged (#170-#177, clean): #171 launch budget, #172 tail-call lint hint (verify.py), #173 adoption
  link check, #174 A2 close-out, #175 laptop names, #176 lane C item 38 vec layouts, #177 rotation.
- **Lane B driver restart:** the driver started at 11:19 ran from this checkout *before* the merge, so it did not
  have #171's launch budget (this branch lacked #171 until the merge). It was stopped through `state/STOP` (pool
  empty, "exiting" in `driver-20261222-111934.log`); STOP was removed. The lead cannot start the driver
  (see the note in section 6): **the owner starts it again from their own terminal.**
- Names: `docs/naming/laneb-2026-12-22.tsv` (31 rows from the driver report's "Proposed names" not in earlier
  files), all approved provisional and applied. This, with the export, unblocks the laptop's L12.
- Export, README status, STATE.

## 1. Nightlies 21 and 22 Dec

The 21 Dec nightly ran: the first full regress with real timeouts (#135). 6,864 functions in 594 min
(`--changed` matched every function), then the Ghidra export and the probe. Pass 6,444, pass-pending-runtime 98,
fail 322. The 22 Dec nightly (full again) was still running at 11:45 (5,850 of 6,933).

Fails on 21 Dec, by kind:

| Kind | Count | What |
|---|---|---|
| gate mismatch, ruled keep | 78 | C6 set (`docs/c6/n8-rulings.tsv`: R3 57, R2 21), unchanged since 19 Dec |
| gate mismatch, known before | 2 | 0x00402fcd (edx high half), 0x0053240a (pf, 0x531f9c handler 21) |
| **gate mismatch, new** | 2 | 0x004a6010 (OutputDebugStringA argument, case 12), 0x0051d1a8 (eax/ecx/edx a caller reads, case 3). Both repeat on 22 Dec. **Requeued, priority 1.** |
| timeout (reconstruction or hidden input) | 2 | 0x0051bd23 (varying hidden ecx makes the original time out), 0x00543407 (reconstruction instruction budget; 22 Dec: the original faults) |
| emu wall clock 300 s | 5 | 0x004452a0, 0x0044535c, 0x00445423, 0x0051f0b8, 0x005338ec (the 0x531f9c call chain); pass-pending-runtime on 20 Dec, timeout on 21 and 22 Dec |
| emu inconclusive | 61 | 45 short of target-body coverage, 16 without a reason |
| emu skip, original faults or times out on the probe | 152 | all `accepted-runtime`: a spec matter, not a mismatch |
| shape tier C | 19 | the same 19 as on 20 Dec (globals J 0.5 or one missing callee at a split start) |
| skipped | 1 | timeBeginPeriod |

22 Dec so far adds one new mismatch: 0x00507a20 (accepted-runtime until now; edx original 0 vs reconstruction
0xc0de0300; item 12's printer models now let its emu run). **Requeued, priority 1.**

Nothing else requeued: timeouts, inconclusive and skip rows are not gate mismatches (regress rule).

**0x00536096 (`FileRecord_Save`), recommendation:** passes on both nights under real timeouts: 200/200 cases,
0 invalid, 93% blocks. Change nothing (budget, noise model or spec), keep it accepted and close the open decision.
Its unvaried-data warning (4,115 bytes of game data at 0x007ad894 and 0x00829878.., never varied) is ordinary lane C
layout work, not a blocker.

## 2. 0x004d9350 (real break)

## 3. "landed?" re-verifies

## 4. Item 43: equiv_accept batches

## 5. Lane B pools and measures

## 6. Notes

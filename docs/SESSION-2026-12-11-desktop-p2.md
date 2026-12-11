# Session 2026-12-11, desktop: production 2

Branch `desktop/production-2` from main 63e3ae9 (PR #67). Owner away; nothing ran in game. Times UTC.
Ended at the usage limit (about 16:20); the machine was left idle for the evening runs.

## 1. Checkpoint 3 (rules changed here only; frozen as wave3 12:33, wave4 12:57, same hashes)

The code fixes were done by six lead sub-agents, each with a written brief and a test it had to pass
(the lead read their summaries only).

| Item | Result | Test |
|---|---|---|
| `allocfail=@<k>` (gp4re/spec.py, stubs.py, emu.py, capture.py) | exactly the k-th HeapAlloc of a case fails, in about half the cases; `allocfail=<n>` unchanged | 0x004cd220 `@8` 200/200, blocks 4/4: ACCEPTED; 0x005b4200 `allocfail=1` probe 200/200 (no regression) |
| Coverage waiver (owner rule) | `specs/coverage_waivers.tsv` (function, block_start, faulting_address, reason, date, by); gate drops only listed blocks of that function and prints each; in the regress fingerprint | 0x005aa160: 6 rows, 13/13 blocks: ACCEPTED |
| fs:[0] primitive | `gp4::seh_head()` in gp4.h (`__readfsdword`; lint still bans it in candidates); emulator fs:[0] now a real terminal SEH record (was -1) | 0x004cad20, 0x005b9d10, 0x004cac70 ACCEPTED (c11's only fs:[0] deferral was 0x004cac70) |
| Extent merges (b03) | rulings in `docs/boundaries/rulings-manual.tsv`, applied, parents requeued: 0x005cd4d0 67->380 B, 0x005bd760 125->606 B, 0x005cd420 140->176 B (also absorbed 0x5cd4be) | `work show` shows full extents |
| Per-process regress build dir | `gp4re/verify.py` `regress()`: `build/regress/<pid>-<time>/`, removed on success (also used by regress_batch.py, nightly.py) | two concurrent regress runs, 3/3 each |
| Worker core | 8,312 -> 7,996 bytes, no rule lost (bullets 16 -> 16); guard note made exact (shell writes outside build/scratch and vN.cpp are refused; it does not block naming cand.cpp) | `wc -c` |
| Shape: imports through registers | `shape.original_register_imports()` (IAT slot loaded into a register, then `call reg`) | 0x0047dcd0 tier C -> A, 200/200: ACCEPTED; 6,321 accepts: no import added to any |
| N8 for 0x005cfd20, 0x005bd470 | both R2 keep (root `0x005b52b1:unknown-callers`) | rows in `docs/c6/n8-rulings.tsv` |
| Heavy 12-06 functions, `; wall=900` | 0x00408478, 0x0040b0ac, 0x00422642 PASS; 0x0041df3f still over 900 s (needs a larger wall, cap 3600) | `build/run_heavy.log` |

1c: requeued the allocation-failure family and the UI cluster (0x004d2330, 0x004d2980, 0x004d3af0
priority 1; 0x004d4b50, 0x005b18c0 priority 1 with the waiver note; 0x004c93a0, 0x004caf10, 0x004d28f0,
0x004d4a60, 0x004d4ab0, 0x004d4b00, 0x004d4f80).

**Regress.** `regress --changed` selects the whole set here (the gate version hashes every gp4re
module), about 5 h at 4 jobs, which would have run into the evening game runs. Instead (as at
checkpoint 1) `tools/regress_batch.py` on 331 functions: every accept whose original touches `fs:`
(54; the emulator's fs:[0] changed), the allocfail users, today's 112 accepts, 200 random older ones
(`build/regress-win/ckpt3.jsonl`): pass 320, pass-pending-runtime 1, fail 10. Nine of the ten failed
the same way in the 12-11 nightly (C6 set); 0x00424814 is new, emu-inconclusive (300 s wall under a
loaded machine): re-check alone. The full set is re-verified by the 03:00 nightly.

## 2. Wave 3 (rules frozen; Sonnet)

Twins first: 1 accepted of 39 (0x004a6910); the other 38 fail emu for real (e.g. 0x004cab10: a vtable
constant differs); twin_retry prints them as "no verdict" (it misses the brief try output's VERDICT).

Sonnet workers d01-d24: head (<=48) COUNT 3, small (49-256) COUNT 3, mid (257-512) COUNT 1, the mid
claims led by the priority-1 UI cluster requeues. After the fix, workers ran to N (d01-d18 handed back
once each, except d07/d04/d08, resumed with one line). The head pool emptied early (d01, d02) and is
mostly wrappers over todo callees that fault (d03: 9 of 9 deferred). The usage limit ended 13
workers mid-claim at about 13:20 (d04, d06, d11, d13, d19-d24); the lead released their 22 claims
(including e01-e10's) back to todo.

Accepts from the ledger (the summaries miss the workers that ended at the limit):

| Line | Workers | Accepts | Defers | Priced | Priced/accept |
|---|---|---|---|---|---|
| head <=48 sonnet COUNT 3 | 3 | 6 | 17 | 741.5K | 123.6K |
| small 49-256 sonnet COUNT 3 | 13 | 48 | 13 | 4,598.7K | **95.8K** |
| mid 257-512 sonnet COUNT 1 | 8 | 11 | 6 | 2,086.6K | **189.7K** |
| **Sonnet workers** | 24 | 65 | 36 | 7,426.8K | 114.3K |
| big >512 opus (e01-e10) | 10 | 0 | 0 | 525.0K | - (ended at the limit) |
| twins | - | 1 | - | 0 | 0 |
| checkpoint 3 sub-agents (6, opus/sonnet) | 6 | 6 new (+3 re-accepts) | - | 2,686.7K | 447.8K |
| **lead** (12:08 to 16:50) | - | - | - | 2,077.5K | **28.9K** per accept (72) |

Priced = input + 5 x output + 1.25 x cache write + 0.1 x cache read (`tools/token_report.py`; the
dead workers' rows are its `<synthetic>` lines, added to their band).

**Mid band after the allocfail fix: 189.7K priced per accept** (wave 1: 311.2K), below the big
lane's 209.2K (an Opus pilot on easy picks). It does not argue for moving 257-512 to Opus; the
margin is 9%, on 11 accepts. Re-measure with the next wave.

**Big lane beyond the easy picks: not measured.** The ten Opus workers claimed (0x0045b260,
0x00483380, 0x0048ac10, 0x0048afa0, 0x0048ed40, 0x00494c30, 0x004ad170, 0x0050d8a3, 0x0050daee,
0x0051b814) and hit the usage limit within minutes; 525K priced spent, nothing finished. Lane stopped
as asked; re-run needs the owner's go.

**Lead tokens.** 28.9K priced per accept (wave 1: 18.2K). Delegating the code fixes moved the
checkpoint's work to sub-agents (2,686.7K), but the lead's context still grew with ~60 worker
hand-backs and their notifications: the per-accept figure rose. Option for next time: one wave
summary agent that reads the hand-backs and returns a table, so the lead sees one line per wave.

## 3. Audit candidates (weak passes reported by workers; read at the next audit)

0x005ca570 (callee st(0) narrowed to double before a multiply), 0x00504bd0 (accepted-runtime, callee
never covered), 0x005d83b0 (SEH frame not reproduced), 0x005a9410/0x005d8610 (stubbed slots),
0x005a94c0, 0x005d5980, 0x005b5110, 0x005bb130, 0x0050f869 (unvaried globals), 0x004debd0 (from wave 2).

## 4. Next checkpoint list

- twin_retry reports "no verdict" for real emu failures (brief try output: VERDICT line not matched); 1/39 accepted at wave 3 start.
- (d03) head pool <=48 is mostly wrappers/deleting dtors over todo callees whose bodies fault on generated inputs; 9/9 deferred. Claim order: callee-first (todo callee before its wrapper), or requeue these after their callees.
- Two pending undo-start rulings in docs/boundaries/rulings.tsv not made this session: 0x004302e7 (data into 0x0042ff39), 0x00544e7b (data into 0x00544d1d).
- 13 extent-merge candidates (task D list): 0x512735/0x512742, 0x5440b1/0x544144, 0x544514/0x544553, 0x5445dd/0x544645, 0x44d5e0/0x44d6b5, 0x474cb0/0x474cb8, 0x544d1d/0x544e7b, 0x5451f4/0x545345, 0x5b4bd0/0x5b4bd6, 0x5b4cc0/0x5b4cc6, 0x5b4e30/0x5b4e38, 0x5ced00/0x5ced5b, 0x5d2d73/0x5d2da6.
- emu fs:[0] now a real terminal SEH record (was -1): checked on 54 fs-touching accepts in the ckpt3 targeted regress; full set by the nightly.
- (d01) head band drained (claim empty). Needs: register start 0x004cade0 (shared body, 0x00509ed0 tail-jumps there); extent merges 0x005b4bd0<-0x005b4bd6, 0x005b4e30<-0x005b4e38 (on task D list); 0x00504bd0 accepted-runtime weak: re-verify after 0x00509ed0/0x004ffc50/0x00509c80.
- (d01 idiom) thiscall to empty callee with nullptr edx compiles xor edx,edx and clobbers flags: pass incoming edx via __fastcall pointer (regs.md candidate).
- (d05) over-claim after N reached (3 leased, released by lead): the core's claim loop should check N before claiming.
- Waiver TSV covers blocks only; 0x004d4b50 needs a DIRECTION waiver (0x4d4b5f:taken; original faults at 0x4d4b6b mov dx,[eax+4] with eax=0; verified by disassembly). Extend block_start to accept "<va>:taken|fallthrough" (maps to _dead_directions), then requeue 0x004d4b50 (d02 v1.cpp faithful).
- (d02) 0x005cd6f0 probe on the original exceeds 120 s (tail callee 0x5cd790, 2 KB D3D/x87).
- (d10) 0x004d2330: base ctor 0x4d4800 faults at 0x5b2245 in 8/10 cases even with allocfail=@1..3: needs a layout for the 0x4d4800 inputs (gp4-layout).
- (d09) 0x004d3af0: three independent null-HeapAlloc branches; allocfail=@k reaches one. Add a list form allocfail=@8,@10,@12 (one index chosen per failing case). Layout: renderer/UI class at ecx of 0x4cd4d0/0x4cd360 (+0x54 table, +0x108 SlotTable, ...).
- Audit list: weak passes from d15 (0x005a94c0, 0x005d8610 unvaried globals; 0x005a9410/0x005d8610 stubbed slots; 0x005d83b0 SEH frame not reproduced) and d01 0x00504bd0.
- (d18) file-open model: 0x4d4690 -> 0x46b1a0 (todo) faults in CRT 0x5e0592; blocks 0x005aee90, 0x004d77e0 (+6 callers of 0x4d4690). Accept 0x46b1a0/0x4d4690 first or add an emulator file model.
- (d12) 0x004d2980 waiver: blocks 0x4d29f5, 0x4d2a26 + taken dirs 0x4d29e5, 0x4d2a16, 0x4d2a3a, 0x4d2a49; original faults at 0x5ab790 (FUN_005ab780 on null child, allocfail=@8). Needs direction waivers (see 0x004d4b50).
- (d07) spec grammar: relate stack args (arg1 = arg0 + 12k) for 0x004c93a0; 0x004d4b00 needs a slot stub writing a child via an overlapping 2-byte local, or waiver of block 0x4d4b37 (no fault: not a waiver case).
- (d12) guard blocks sed -i and inline python in build/scratch (by design; core says Write/Edit).
- Audit: 0x005ca570 (d16) narrows callee 0x005d4fe0's st(0) to double before a multiply (possible precision loss hidden by 200 cases); 0x005d5980 weak (unvaried globals).
- (d07) 0x005c9630: layout for global 0x00b475c8 (render/clip state) or reconstruct 0x5b9ea0/0x5b9fe0 first.

- 0x0041df3f: wall=900 not enough alone under load; raise to 1800 and re-accept alone.
- 0x00424814: emu-inconclusive in the ckpt3 regress (passed in the 12-11 nightly): re-run alone.

## 5. Evening run list, full steps (owner)

Commands from the repository root in a Windows prompt, `python` = `.venv\Scripts\python.exe`.

1. **CD image, 5 min.** Mount your GP4 ISO (Explorer: right-click > Mount). Check
   `<letter>:\sound\PC\tk1.st1` exists (`dir <letter>:\sound\PC\tk1.st1`).
   Send back: the drive letter and whether the file is there.
2. **No-sound smoke race, 10 min.** `python -m gp4re runtime prepare`, then
   `python -m gp4re runtime launch --no-sound`. Start a quick race, drive or watch one lap, quit
   to Windows. Send back: did it start, any dialog (text), did it reach the race, any crash
   (`runtime/GP4/gp4hook.log` last 20 lines). If it refuses to start: `python -m gp4re runtime
   launch --sound` and say so.
3. **M3 determinism, hooks off twice, 25 min.** `python tools/m3_telemetry.py watch`;
   `set GP4RE_HOOKS=0`; `python -m gp4re runtime install`; `python -m gp4re runtime launch
   --no-sound`. Same track and settings every time, all 22 cars AI, no keys until the end of lap 2,
   quit to Windows; `python tools/m3_telemetry.py keep off`. Second run the same, copy the log to
   `build/m3/telemetry-off2.csv`, then `python tools/m3_telemetry.py diff build/m3/telemetry-off.csv
   build/m3/telemetry-off2.csv`. Send back: "empty diff", or the first differing step and fields.
   If not empty, stop M3 here.
4. **M3 hooks on, 15 min (+ bisect only if time allows, ~13 runs).** `set GP4RE_HOOKS=1`;
   `python -m gp4re runtime install`; the same race with `--no-sound`; `python tools/m3_telemetry.py
   keep on`; `python tools/m3_telemetry.py diff`. Send back: the diff output (first step, fields).
   Bisect: `python tools/hook_bisect.py init --all`, then per run `next`, race, `keep on`, `diff`,
   `result diverged|same`; send back the last suspect address.
5. **Capture run with --no-sound, 30 min.** `python tools/pick_sites.py --write`; set
   `[snapshot] enabled=1` in `runtime/GP4/gp4hook.ini`; `python -m gp4re runtime launch
   --no-sound`; race through a pit stop, F9 at the menu, at session load and at the green light;
   quit. Then set `enabled=0` again and `python -m gp4re capture derive <session folder name>`.
   Send back: the session folder name in `build/captures/`, its size, any crash (`0x005ad79a` is
   the old sound crash: does it still happen without sound?), and the derive line.
6. **D3D pilot, 20 min.** `set GP4RE_HOOKS=0`; `python -m gp4re runtime install`; add
   `[d3dlog]` `enabled=1` `frames=30` to `runtime/GP4/gp4hook.ini`; `python -m gp4re runtime
   launch --no-sound`; load a saved replay, pause on a fixed view, F9 once, wait 5 s, quit; copy
   `runtime/GP4/d3dcalls.log` to `build/d3d/A/`. Repeat into `build/d3d/A2/`; then
   `python tools/d3d_diff.py build/d3d/A/d3dcalls.log build/d3d/A2/d3dcalls.log`. Set
   `enabled=0` after. Send back: IDENTICAL or the first difference, and the log sizes.

Unmount the ISO after the last run (right-click the drive > Eject).

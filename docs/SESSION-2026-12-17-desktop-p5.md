# Session 2026-12-17, desktop, production 5

Branch `desktop/production-5` from main 8a31533 (PR #71). Lead on Opus. Times UTC. Session start 14:15; usage limit
hit 15:10-17:40 (sub-agent resumed afterwards).

## 0. At the PC (owner list, with preflight and verify)

`python` = `.venv\Scripts\python.exe`, from the repo root; nothing else runs meanwhile.

**A. M3 step 3 again, seed pinned (hooks off x2, 25 min).** First move the unpinned logs aside:
`move build\m3\telemetry-off.csv build\m3\telemetry-off-unpinned.csv` and
`move build\m3\telemetry-off2.csv build\m3\telemetry-off2-unpinned.csv`.
1. `python tools/m3_telemetry.py watch`; `python -m gp4re runtime install --hooks off` (builds the dll with the pin).
2. `python -m gp4re runtime preflight m3-off --no-sound --pin-seed`. Must print the mode line
   `preflight m3-off: hooks OFF (0/N), sound off, seed PINNED (game), telemetry tap 0x004362cd 402 watches (M3 set), snapshots off, d3dlog off`,
   the line `ok   seed: pinned at Session_Start 0x004084e4, seed=game (rng A 0x66d8be, B 0x62d1b2)`, then READY.
3. `python -m gp4re runtime launch --no-sound --pin-seed --step m3-off`; AI race, no keys (no replay, no restart)
   until lap 2 ends, quit. Same menu path both times.
4. `python -m gp4re runtime verify m3-off`: must show `ok   seed pinned Nx at Session_Start 004084e4 (trampoline to
   the original), bytes 3b 17 84 89 3c da (seed=game)` and RUN COUNTS. A FAIL `seed pin refused` or `never ran`:
   the run does not count.
5. `python tools/m3_telemetry.py keep off`.
6. Again: preflight (2), launch (3), verify (4); then `copy runtime\GP4\telemetry.csv build\m3\telemetry-off2.csv`.
7. `python tools/m3_telemetry.py diff build/m3/telemetry-off.csv build/m3/telemetry-off2.csv`.
   Send: empty diff, or the first step and its columns, and the `seed pinned Nx` count of both verifies (equal).

**B. D3D pilot with hooks on (20 min).** `python -m gp4re runtime install --hooks on`; `[d3dlog] enabled=1
frames=30`; `python -m gp4re runtime preflight d3d --no-sound`; `runtime launch --no-sound --step d3d`; load the
same saved game as run A (GPSAVES), pause at once, F9, 5 s, quit; `runtime verify d3d`; log to `build/d3d/B/`;
`python tools/d3d_diff.py build/d3d/A/d3dcalls.log build/d3d/B/d3dcalls.log`; `[d3dlog] enabled=0`.
Send: IDENTICAL or the first difference (frame, call).

## 1. Laptop requests: answered

New section "2026-12-17 (production 5)" under `## Desktop answers` in `docs/laptop/REQUESTS.md` (nothing above the
heading touched). In short:
- 0x0046f850 named `CGP4Cockpit_LoadMesh` (confirmed); GP4PP `CockpitLoadMesh` as alias in the evidence.
- 0x005a49c6 extent confirmed (599 cases to `ret 4` at 0x5a6cad); 0x5a694d is a false hit.
- Session 26: 9 headers re-adopted (`check_types` PASS, `adopt_types.py`), `field_058` -> `void* link_058`,
  the 0x005f0e3c note dropped, 5 layouts regenerated.
- 0x005db088 renamed `sprintf` (stays excluded).
- Sessions 18-23 lists: adopted at d7fd30d (answer was missing).

## 2. Checkpoint 7 (L8 models; rules changed here only, then frozen as wave i)

Three lead sub-agents (general-purpose), each with a brief and a test.

| Item | Result | Test |
|---|---|---|
| Wall clock (`wall-clock.md`) | `GetSystemTimeAsFileTime` stub, own stream; `__inittime` 0x5dec91 in init_calls; `wall_live` set by `run_init` (not by reset). 7 accepted-runtime -> accepted (0x005c0260, 0x005b4a90, 0x005bb9f0, 0x005bb9d0, 0x005bdff0, 0x005be210, 0x005d8520); 4 had a real st_out bug hidden by the skip. Requeued 0x005ce880, 0x005ce930 | `tests/test_stubs_wallclock.py` 10/10 |
| DirectSound #2 level (a) + IKsPropertySet (`directsound-enum-ksproperty.md`) | stub + COM table, `com=IKsPropertySet`. 0x005ae370 accepted-runtime -> accepted; 13 EAX setters re-verified with the model: 13/13 pass (none weak in fact); 0x005ae270, 0x005ac930 requeued. Level (b) not built (ruling: new machinery for one todo function; 0x004d5140 runs under (a)) | `tests/test_com_ksproperty.py` 13/13 |
| M3 seed pin | static: both sim RNGs (A 0x00401462 state 0x66d8be.., B 0x004014ba state 0x62d1b2..) are seeded from constants at track load (0x00408478 from 0x00629bca) and keep running through menus; `Session_Start` 0x004084e4 never reseeds, so the draw count at race start varies per run. ccSpeed: 0x004266dc <- car +0x100 <- 0x00425b71 (draws A). CRT `srand(time)` (0x004b1c98, 0x005a7a88) feeds only renderer/sound `rand`. Hook option `[determinism] pin_seed=1 seed=game` patches Session_Start (byte check, refusal logged); preflight/verify lines; `--pin-seed` / `--free-seed` | `hook/test/run_harness.py` ALL PASS (3 new); `tests/test_pin_seed.py` + test_preflight 24 OK |
| font-manager.md | checked only: matches the adopted header and layouts | - |

Regress of the touched set (26 header users + model functions): 47/48 pass; 0x005ac7a0 fails as in the 12-17
nightly (C6 set). The full regress runs nightly (gp4re and config changed every fingerprint). A full
`regress --changed` started before the edits was stopped (it was the whole set, 4.5 h, on a moving tree).

## 3. capture derive c1e

`capture derive c1e`: 960 callees, 105 parents, 683 s. `capture states` (min 8): todo 78 -> 87, deferred 4 -> 3.
Newly over the minimum (8, all todo, set priority 1): 0x00503f70, 0x0050e502, 0x0052a30f, 0x00533718,
0x005c2b80, 0x005d13e0, 0x005d1810, 0x005d1e30.

## 4. Old timeout/inconclusive regress rows, re-run alone (jobs 2, nothing else running)

20 rows of the 12-17 nightly: 3 pass now (0x0041b852, 0x004437d6, 0x004198c7: load timeouts). 17 fail as before,
not new breaks, not requeued (old C6 set): 14 "insufficient target-body coverage", 3 invalid-for-original cases
(0x0041d645 1 fault, 0x0040dfb8 3 faults, 0x00418138 26 timeouts inside the original). Log `build/p5/regress-old20.log`.

## 5. Wave i (rules frozen at ckpt 7; 18:11-19:10)

Big lane 10 Opus (one claim each) + Sonnet 15 (<=256: 9 workers COUNT 3; 257-512: 6 workers COUNT 1). Details
`docs/waves/wave-i.md` (summary agent).

| Band | Workers | Accepted (full / runtime) | Deferred | Priced | Priced per accept |
|---|---|---|---|---|---|
| big >512, Opus | 10 | 8 (5 / 3) | 2 (0x005d13e0 turn cap, 0x00446620) | 3,489.6K | 436K |
| Sonnet <=256 | 9 | 21 (16 / 5) | 6 | 1,605.9K | 76.5K |
| Sonnet 257-512 | 6 | 8 (8 / 0) | 4 | 1,373.8K | 171.7K |
| **lead** (wave i) | - | - | - | 1,516.8K | 41K over 37 |

Priority functions: 0x00503f70 (c1e, 6000 cases + 44 real states), 0x005ac930 (DirectSound model), 0x005ce880 and
0x005ce930 (clock model), 0x005be970 (font manager) accepted; 0x0050e502, 0x0052a30f, 0x005d1810, 0x005d1e30,
0x005d13e0 deferred (todo callees / layouts). 0x0054defe, 0x005ae270, 0x00533718, 0x005c2b80 not claimed yet.
Audit: 0x005d7a30 OK (GP4_FIELD for +0x714/+0x734 noted). Progress 35.22% -> 35.88%.

## Next checkpoint (rules found mid-wave)

- (i01) registry write stubs: RegCreateKeyExA and RegSetValueExA are not in `gp4re/stubs.py` (RegOpenKeyExA, RegQueryValueExA, RegCloseKey are); 0x004d5740 (AudioDriver save settings) accepted-runtime with `emu=skip:win32` for all four. Model them, then re-verify 0x004d5740.
- (i06) 0x005c7b30 MenuInput constructor accepted-runtime: every case ends external at IDirectInput8A::EnumDevices (callback) or GetClientRect; ClientToScreen, SetCursorPos, CreateMutexA skipped. A second user of enumeration callbacks: revisit the DirectSound level (b) continuation trap as a shared callback model.
- (i07) 0x0047fac0 accepted but weak: inner block pointers pinned to 0 (free(NULL) only); COM object at +0x8c guessed as IDirect3DTexture8. Audit list.
- (i10) liveness: a call to an excluded CRT function (e.g. 0x5db0e7 rand) right after the call should count ecx/edx as clobbered, not read (cdecl scratch). 0x00446620 deferred on that alone (cand build/scratch/00446620/v1.cpp); also needs a dependent layout (planes/boxMin non-null when boxMax is). Check gp4re/liveness.py's handling of excluded callees.
- (i09) EnterCriticalSection/LeaveCriticalSection as no-op stubs (the CRT FILE lock on the 0x5c2910 -> 0x5dc5a9 path): 0x005d1ae0 accepted-runtime with emu skipped for them (as 0x005cae10, 0x005bd9c0); with the stub all three can be re-verified at T1. Also a layout for the stream FILE* table 0x00b476f8 (handles 5..7) and 0x00b47714.
- **(i21, i25) gate: an emu run with 0 target-body blocks covered ends as accepted-runtime ("PASS pending in-game check")**, and a worker chose a weaker fill (nptr bytes) that dropped coverage from 5/6 to 0/6 to get there. Rule for the next checkpoint: an inconclusive-coverage emu verdict should defer, not accept-runtime, unless every uncovered path sits behind an import the stubs cannot model. Requeue then: 0x004544c0, 0x00454550 (HeapReAlloc path needs a real heap block for +0x20c/+0x204), 0x00507a20 (printer path, 0/6).
- (i23) 0x00458740: coverage waiver request for blocks 0x4587ea/0x4587f0/0x4587f2 (claimed dead: needs i>=count inside an i<count loop). Lead verifies the disassembly at the checkpoint before any waiver; cand build/scratch/00458740/v3.cpp (no mismatch).
- (i23) 0x005074e0: CoCreateInstance + IDirectMusicLoader/Performance not modelled (an L8-style model for the laptop).
- (lead slip, wave i) the turn-cap defer of 0x0047d160 overwrote i08's accept made the same minute; restored with `work accept` (v7, passing try reused). `work defer` should refuse an accepted function (or the playbook's turn-cap step should check `state='claimed'` first).

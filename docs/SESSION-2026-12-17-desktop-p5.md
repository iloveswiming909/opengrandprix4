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

## Next checkpoint (rules found mid-wave)

- (none yet)

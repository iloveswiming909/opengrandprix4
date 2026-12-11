# STATE (generated 2026-12-11 20:01 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,067, accepted-runtime 324, deferred 168, todo 1,979, excluded 4,326; 34.568% of game code bytes.
- Active goal `race`: todo 961, deferred 106, accepted 3,396.
- Todo by size: <=48 161, 49-128 363, 129-256 605, 257-512 338, >512 512 (size in bytes: count).
- Names 232 (120 confirmed); 0 proposals open.
- Last regress verdicts: pass 5887, pass-pending-runtime 308, fail 144.

## Now (2026-12-11 night, branch desktop/production-3)

Session note `docs/SESSION-2026-12-11-desktop-p3.md`. Checkpoint 4 rules (twin verdict, callee-first,
N check, direction waivers, allocfail list, boundary rulings), then the big lane re-run, layouts,
Sonnet waves; a checkpoint after every wave. Nothing in game.

## Open decisions (owner)

- Deleting anything in `build/captures/`.

## For weekly review (lead rulings)

- Coverage waivers `specs/coverage_waivers.tsv`: 0x005aa160, 6 blocks (faults 0x005ac755, 0x005ab600).
- N8 `docs/c6/n8-rulings.tsv` (+0x005cfd20, 0x005bd470 R2); extent merges in
  `docs/boundaries/rulings-manual.tsv` (0x005cd4d0, 0x005bd760, 0x005cd420).
- Ckpt 3 gates re-verified on 331 functions, not all (nightly does it).

## At the PC (owner; full steps: `docs/SESSION-2026-12-11-desktop-p2.md` section 5)

`python` = `.venv\Scripts\python.exe`, from the repo root; nothing else runs meanwhile.

1. ISO, 5 min: mount; `dir <X>:\sound\PC\tk1.st1`. Send: letter, file found?
2. No-sound smoke, 10 min: `python -m gp4re runtime prepare`; `python -m gp4re runtime launch
   --no-sound`; one lap. Send: started? dialog text? crash (`runtime/GP4/gp4hook.log` tail)?
3. M3 hooks off x2, 25 min: `python tools/m3_telemetry.py watch`; `set GP4RE_HOOKS=0`; `runtime
   install`; launch `--no-sound`, AI race to lap 2; `m3_telemetry.py keep off`; again, copy to
   `build/m3/telemetry-off2.csv`; `m3_telemetry.py diff <off> <off2>`. Send: empty diff or first step.
4. M3 hooks on, 15 min: `set GP4RE_HOOKS=1`; `runtime install`; same race; `keep on`; `diff`.
   Send: the diff. Bisect (`tools/hook_bisect.py`) only if time allows.
5. Capture, 30 min: `python tools/pick_sites.py --write`; `[snapshot] enabled=1`; launch
   `--no-sound`; race through a pit stop; `enabled=0`; `python -m gp4re capture derive <session>`.
   Send: session name, size, crash or not, derive line.
6. D3D pilot, 20 min: `set GP4RE_HOOKS=0`; `runtime install`; `[d3dlog] enabled=1 frames=30`; replay
   paused, F9, quit; log to `build/d3d/A/`, repeat to `A2/`; `python tools/d3d_diff.py A A2`.
   Send: IDENTICAL or first difference.

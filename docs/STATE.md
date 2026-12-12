# STATE (generated 2026-12-12 08:08 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,123, accepted-runtime 324, deferred 156, todo 1,935, excluded 4,326; 35.217% of game code bytes.
- Active goal `race`: todo 933, deferred 93, accepted 3,437.
- Todo by size: <=48 167, 49-128 333, 129-256 601, 257-512 332, >512 502 (size in bytes: count).
- Names 233 (120 confirmed); 0 proposals open.
- Last regress verdicts: pass 6016, pass-pending-runtime 310, fail 129.

## Now (2026-12-12 night, branch desktop/production-3, PR #69)

Session note `docs/SESSION-2026-12-11-desktop-p3.md`: checkpoints 4-5, big lane (7/10, 223.4K/accept),
layouts (view stack, Class_005f0e3c, font manager), wave g (45 Sonnet, 57.3K/accept), audit (0x005ca570
fixed). Rules frozen as g. Nightly 12-12 read: 3 real breaks, requeued (0x005be2f0, 0x005cf320, 0x004cabf0).
Next: the note's "Next checkpoint list" at checkpoint 6, then waves.

## Open decisions (owner)

- Deleting anything in `build/captures/`.

## For weekly review (lead rulings)

- Coverage waivers `specs/coverage_waivers.tsv`: 0x005aa160 (6 blocks); 0x004d4b50, 0x004d2980, 0x004d2330
  (blocks + taken directions, faults 0x4d4b6b, 0x5ab790, 0x5ab600; ckpt 4-5).
- 0x004302e7 kept as a start (0x0042ff39 accepted, tail-calls it); 0x005db088 named ReplaceWildCards but is
  sprintf at GetFont's call (L4).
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

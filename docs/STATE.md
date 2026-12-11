# STATE (generated 2026-12-11 16:46 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 6,064, accepted-runtime 324, deferred 176, todo 1,995, excluded 4,304; 34.495% of game code bytes.
- Active goal `race`: todo 958, deferred 112, accepted 3,393.
- Todo by size: <=48 168, 49-128 368, 129-256 606, 257-512 342, >512 511 (size in bytes: count).
- Names 232 (120 confirmed); 0 proposals open.
- Last regress verdicts: pass 5886, pass-pending-runtime 308, fail 145.

## Now (2026-12-11 evening, branch desktop/production-2)

Session note `docs/SESSION-2026-12-11-desktop-p2.md`. Checkpoint 3 + wave 3: 72 accepts. The usage
limit ended the big-lane wave minutes in (unmeasured). Next: the evening list, then the note's
next-checkpoint list, then the big lane again.

## Open decisions (owner)

- Re-run the big-lane wave (10 opus) next session?
- Deleting anything in `build/captures/`.

## For weekly review (lead rulings)

- Coverage waivers `specs/coverage_waivers.tsv`: 0x005aa160, 6 blocks (faults 0x005ac755, 0x005ab600).
- N8 `docs/c6/n8-rulings.tsv` (+0x005cfd20, 0x005bd470 R2); extent merges in
  `docs/boundaries/rulings-manual.tsv` (0x005cd4d0, 0x005bd760, 0x005cd420).
- Ckpt 3 gates re-verified on 331 functions, not all (nightly does it).

## Evening run list (owner; full steps: session note section 5)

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

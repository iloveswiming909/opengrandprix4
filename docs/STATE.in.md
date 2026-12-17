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

`python` = `.venv\Scripts\python.exe`, from the repo root; nothing else runs meanwhile. Every launch step
starts with `python -m gp4re runtime preflight <step> --no-sound` (must print READY: it shows the hooks,
sound, telemetry/watch, snapshot and d3dlog mode the game will load) and ends with `python -m gp4re
runtime verify <step>` (must print RUN COUNTS) before any `keep`. Launch with `--step <step>`: it refuses
on a FAIL. Hooks are set with `install --hooks on|off`, not `set GP4RE_HOOKS` (in PowerShell `set` sets
no environment variable, and install then hooks everything).

1. ISO, 5 min: mount; `dir <X>:\sound\PC\tk1.st1`. Send: letter, file found?
2. No-sound smoke, 10 min: `python -m gp4re runtime prepare`; `runtime preflight smoke --no-sound`;
   `runtime launch --no-sound --step smoke`; one lap; `runtime verify smoke`. Send: started? dialog
   text? crash (`runtime/GP4/gp4hook.log` tail)?
3. M3 hooks off x2, 25 min: `python tools/m3_telemetry.py watch`; `runtime install --hooks off`;
   `runtime preflight m3-off --no-sound`; `runtime launch --no-sound --step m3-off`; AI race, no keys
   (no replay, no restart) until lap 2 ends, quit; `runtime verify m3-off`; `m3_telemetry.py keep off`;
   again (preflight, launch, verify), copy to `build/m3/telemetry-off2.csv`; `m3_telemetry.py diff
   <off> <off2>`. Send: empty diff or first step.
4. M3 hooks on, 15 min: `runtime install --hooks on`; `runtime preflight m3-on --no-sound`; same race
   with `--step m3-on`; `runtime verify m3-on`; `keep on`; `diff`. Send: the diff. Bisect
   (`tools/hook_bisect.py`) only if time allows (preflight m3-on before each bisect run is expected to
   show MIXED hooks: read the mode line, not the verdict).
5. Capture, 30 min: `runtime install --hooks off`; `python tools/pick_sites.py --write`; `[snapshot]
   enabled=1` and a new `session=`; `runtime preflight capture --no-sound`; launch `--no-sound --step
   capture`; race through a pit stop; `runtime verify capture`; `enabled=0`; `python -m gp4re capture
   derive <session>`. Send: session name, size, crash or not, derive line.
6. D3D pilot, 20 min: `runtime install --hooks off`; `[d3dlog] enabled=1 frames=30`; `runtime
   preflight d3d --no-sound`; launch `--no-sound --step d3d`; replay paused, F9, quit; `runtime verify
   d3d`; log to `build/d3d/A/`, repeat to `A2/`; `python tools/d3d_diff.py A A2`; `enabled=0`.
   Send: IDENTICAL or first difference.

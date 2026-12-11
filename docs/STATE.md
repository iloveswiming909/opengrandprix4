# STATE (generated 2026-12-11 05:09 by `tools/state.py`; edit `docs/STATE.in.md`)

- Ledger: accepted 5,993, accepted-runtime 322, deferred 170, todo 2,078, excluded 4,299; 33.801% of game code bytes.
- Active goal `race`: todo 1,035, deferred 106, accepted 3,321.
- Todo by size: <=48 181, 49-128 401, 129-256 629, 257-512 357, >512 510 (size in bytes: count).
- Names 230 (120 confirmed); 0 proposals open.
- Last regress verdicts: pass 5865, pass-pending-runtime 308, fail 152.

## Now (2026-12-11, branch desktop/production-1)

- Plan: `docs/OpenGP4 Workflow Review (10 Dec 2026).md` (wins over HANDOFF). Session note:
  `docs/SESSION-2026-12-11-desktop.md`.
- Bands: sonnet up to 512 bytes; over 512 straight to opus (`gp4-worker-big`, callees done, capture
  sites first). Waves approved for this session only.

## Next step

Wave 1 (twins, then sonnet up to 512 bytes, COUNT 3 vs 1 below 257), then the 10-function big-lane
pilot; checkpoint PR with tokens per accept (`tools/token_report.py`).

## Open decisions (owner)

- M3 race and capture runs: need the owner at the PC (CD image checklist below).
- Deleting anything in `build/captures/`.

## For weekly review (lead rulings, by written rule)

- N8 (C6 wider comparison, 134 accepts): `docs/c6/n8-rulings.tsv`. R1 requeue 55 (a caller reads
  eax, or a resolved instruction/table reads ecx/edx, incl. the 0x531f9c dispatcher group);
  R2 keep 23 rows (only unknown callers of hand-written code); R3 keep 71 rows (reader unresolved).
- Class_005f9e9c adopted over one check_types straddle (0x005a77a0's ecx is the +0x24 object).

## At the PC (owner): CD image checklist

1. Make an ISO of your own GP4 CD (e.g. ImgBurn "Create image file from disc"), kept outside the repo.
2. Explorer: right-click the .iso > Mount; it gets a CD-ROM drive letter (D: or later; `0x004d17c0` scans D: onward).
3. Check `<letter>:\sound\PC\tk1.st1` exists. Unmount after the run (right-click the drive > Eject).
4. Captures/M3 without sound: `python -m gp4re runtime launch --no-sound` (hook stubs dsound; untested in game).
5. D3D pilot: `[d3dlog] enabled=1 frames=30` in `runtime/GP4/gp4hook.ini`; steps in the session note, section 6.

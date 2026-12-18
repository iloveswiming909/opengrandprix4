# Session 2026-12-18, desktop, production 6

Branch `desktop/production-6` from `origin/main` (cdc21e1: PRs #80, #81, #84, #85, #86). Lead on Opus.

## 1. Checkpoint 8 (merge)

- Wave i closed: `wave_freeze.py check i` printed "unchanged" before the merge (#86 changes the freeze digest).
- `state/INGAME` created before the switch; Devin's last `dv` event was 01:18 (dv023 accept), no try running.
  The 17 lane B accepts (dv001-dv023) sat untracked in the main checkout; they are committed with this checkpoint.
- All three Devin notes read (`docs/devin/SESSION-2026-12-17.md`, `-2.md`, `-laneb.md`); their "For the lead"
  sections are handled below.

## 2. Devin "For the lead": done here

Re-verified without `emu=skip` (lead `work try --accept`, spec change only):

| Function | Change | Result |
|---|---|---|
| 0x004d5740 | `0x144:nptr[0x10]` -> `ptr[0x10]`, registry stubs (no skip) | ACCEPTED (accepted-runtime -> accepted) |
| 0x005c7b30 | Win32 stubs (no skip) | ACCEPTED; warning: 8 unvaried bytes `0x00b477b0+8` |
| 0x005bd9c0, 0x005cae10, 0x005cb100, 0x005cb350, 0x005cb8f0, 0x005d1ae0, 0x005d2020 | `globals=layout=crt_stream_table_00b476f8`, no skip | ACCEPTED (7/7); 0x005bd9c0 also moved to `Class_005fa138` members (readability lint) |
| 0x005d42c0 | same | INCONCLUSIVE: `0x5d42e8:taken` never covered with the cursor pinned `u8{=0}`; `{=0,1}` loops to the instruction cap (EOF leaves the byte unchanged). Stays accepted-runtime: needs a stream layout (below) |

Requeued (priority 1): 0x004544c0, 0x00454550, 0x00507a20 (D2 zero-coverage rule); 0x005ae660 (deferred),
0x005ae6a0 (todo, 574 bytes: Devin lane). `dsstream_005ae660.json` `+0x1c` already points at
`crt_filex_pair` (FILE* structs, #80), so no layout change was needed.

Names: the 17 lane B proposals applied as provisional through `name_batch`
(`docs/naming/laneb-2026-12-17.tsv`); the four on deferred functions (0x005aa930, 0x004515f0, 0x004a7f40,
0x004a61a0) carry "provisional only (function deferred)".

Worker tips (`prompts/modules/`): `x87.md` the `fcom` status mask `0x500` and `fst` vs `fstp`
(asymmetric products); `specs.md` `ptr` not `nptr` on an unconditional dereference, and pinning nested
pointer elements for an equality-compared callee return. The noinline trampoline and `comfail=off` tips
were already in `regs.md`, `specs.md`, `com.md`.

## 3. Rulings (also in `docs/STATE.in.md`, lead rulings)

- **D4 phase 6 re-accept route** (143 candidates from `tools/phase6_apply.py`): a no-model lead batch in
  the twin script's style. `phase6_apply.py` writes `build/phase6/candidates/<addr>/cand.cpp`; each goes
  through `work try <addr> <cand> --accept` as `lead`; passes are accepted, failures are left alone (the
  accepted source stays; the failure is listed in the session note, not requeued). Run by the lead
  between waves, not mid-wave (it rewrites `src/`), at most 4 tries in parallel next to Devin's pool.
- **0x004d5140 hidden input `ebx`** (HANDOFF gap 8): the value comes from the 1 KB uninitialised stack
  staging buffer that accepted callee 0x005acad0 `rep movsd`s into the DS buffers. No coverage waiver
  (waivers are only for paths where the original faults, owner rule 2026-12-11) and no extra declared
  register (it is not an input the caller sets). Ruling: a gate fix. The emulator fills the stack
  below the entry `esp` with the same deterministic pattern in both runs, and bytes read from it
  before being written count as uninitialised stack, not as a hidden input. This is the same fix as
  lane B's 0x00463160 ask. 0x004d5140 stays todo until the gate fix lands (Devin lane A, below).

## Next checkpoint (for Devin lane A; not fixed here)

1. Gate fix for uninitialised stack below callee frames (ruling above): unblocks 0x004d5140 and
   0x00463160 (`GetDeviceCaps` leaves a `D3DCAPS8` field unwritten that 0x0055f4b6 forwards).
2. 0x00467b50: coverage waiver candidate. 7 blocks are `index>=count` null-deref paths that fault the
   original; check each fault and propose the waiver rows (the lead applies them).
3. 0x004515f0: emu 300 s wall (pixel loops, about 4 `call_regs 0x5daabc` per pixel). Bound the texture
   dimensions in the `com=IDirect3DTexture8` model or make the wall cost cheaper (same class as 0x0051b814).
4. 0x004a61a0: `LockRect` `pBits` is never mapped writable, so every generated case faults the original.
   Fix the `IDirect3DTexture8::LockRect` model.
5. 0x005d42c0: a stream layout whose buffer holds a NUL within `_cnt` (variant of `crt_filex`) so the
   read loop ends before EOF and `0x5d42e8:taken` is covered; then the lead re-verifies.
6. Strengthen (accepted, weak passes): 0x0046e290 (skydome colour/blend globals `0xa49770+`),
   0x00514ab5 (51 unvaried bytes incl. `0x0066d814+`), 0x0047bd90 (240 B tables `0x006433f4`,
   `0x009e85a8`, `0x009e8668+228`, `0x009e8754`), 0x004c9060 (aliased `pos` into a generated element
   buffer; empty-vector and alloc-fail edges), 0x00535d14 (fake-file seeds whose trailer checksums
   verify; waiver for dead `0x535fcf`/`0x535fe1`), 0x00536096 (about 4 KB pool data).
7. 0x005c7b30: 8 unvaried bytes `0x00b477b0+8` (layout, or say they are constants).

## For Devin

Pilot of 49-256 bytes (SPEED-PLAN pilot; all todo, no attempts, every callee accepted or excluded, outside
goal `race`, so wave j never claims them). Seed 18, 10 per region:

```
--addr 0x00457710   # 117 R2
--addr 0x00459770   # 115 R2
--addr 0x00465c70   # 126 R2
--addr 0x004d8fe0   # 154 R2
--addr 0x004f3ff0   # 125 R2
--addr 0x004fe210   # 162 R2
--addr 0x004fe490   #  57 R2
--addr 0x00503e40   # 236 R2
--addr 0x00506390   # 141 R2
--addr 0x00507740   # 245 R2
--addr 0x00524372   # 112 R3
--addr 0x0053118d   # 110 R3
--addr 0x005325bc   # 221 R3
--addr 0x00535ccf   #  69 R3
--addr 0x00536920   # 142 R3
--addr 0x0053d636   # 146 R3
--addr 0x0053ecaf   #  90 R3
--addr 0x0053fdcc   # 106 R3
--addr 0x00540711   #  73 R3
--addr 0x0054f1a1   # 185 R3
--addr 0x005b05f0   # 108 R5
--addr 0x005b0970   # 167 R5
--addr 0x005b7620   #  92 R5
--addr 0x005b8ec0   # 150 R5
--addr 0x005c3d20   # 127 R5
--addr 0x005cba10   # 112 R5
--addr 0x005cd180   # 180 R5
--addr 0x005d8fa0   #  80 R5
--addr 0x005d9f20   # 189 R5
--addr 0x005da520   # 159 R5
```

Lane B frontier retries (one more pass each; the cands are one fix away):

```
--addr 0x005aa930   # edx on the Flag56!=1 path is a caller-frame stack address from 0x005a93c0; v4.cpp
--addr 0x004a7f40   # arg-slot int stores; cand.cpp has untested noinline routing
--addr 0x005d13e0   # big, lead turn cap in wave i
--addr 0x00446620   # big; liveness correct (lane A note); needs regs + planes/boxMin non-null when boxMax is
```

D0 live check: run together with the first Devin worker of the new lane B session (owner starts it from
the merged main checkout, so `.devin/agents/` loads, D10).

## 4. Regress

The merge touches `gp4re/` and `config/`, so `regress --changed` would re-check everything (about 4.5 h):
left to tonight's nightly. Here only the re-verify set above (10 functions): 9 accepted, 1 inconclusive.

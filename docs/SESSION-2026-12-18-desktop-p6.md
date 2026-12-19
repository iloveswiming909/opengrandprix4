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

## 5. Wave j (frozen 2026-12-18 08:00; Sonnet `--max-size 256`, one Opus retry, at most 6 in flight)

39 workers (j01-j39; 24 Sonnet with summaries, 11 Opus retries, the rest stopped by the 5-hour usage limit
on 18 Dec ~10:25 and resumed or read from the ledger on 19 Dec). Ledger: 126 distinct functions accepted
by `j*` (5 of them accepted-runtime), 14 still deferred. Opus retries: 10 of 12 accepted (0x00504c60,
0x00451220, 0x005b1bc0, 0x0045bcc0, 0x004acb10, 0x004513b0, 0x00472030, 0x005b4500, 0x004a1d70; deferred
0x005bcc50 (dead directions), 0x004a92c0). Freeze check at the close: one change, `tools/hooks/guard.py`
(uncommitted edit in the main checkout, not from this session: Devin lane A's worktree rule `lane_a_call`;
left out of this commit, for its owner to land by PR).

Lead work in the wave: 0x005c2940 and 0x0046b3d0 re-verified without `emu=skip` (accepted-runtime ->
accepted); 0x005b5a60 without the skip hits the 300 s wall (stays accepted-runtime). Checkpoint: coverage
waiver 0x00494e60 (blocks 0x494e89, 0x494eb9: `xor ecx,ecx; mov eax,[ecx+0xc]`, always faults), then
re-run: ACCEPTED. Tips folded (verified by this wave's accepts): `regs.md` leftover-register regs routines
and "caller-owned stack memory differs" (arg-slot writes via noinline `&param` helpers; CRT free via
`cdecl_`); `win32.md` the `crt_stream_table_00b476f8` layout replaces the old gfields + `emu=skip`;
`cpp.md` IAT caching, lea-only tables, `GP4_IAT` typedefs; `specs.md` 4096-element inline limit,
background probes. Name: 0x005058f0 `D3D_Cleanup3DEnvironment` (own debug strings; set provisional by
`name_batch`, confirmable). Audit (3): 0x005b1bc0 behaviour proven but thiscall slots declared
`__fastcall` with a synthetic edx (readability: regs form in the naming pass); 0x00459330 stale comment
and a redundant `call_regs` chain; 0x0050c05d accepted twice (j20 lease expired during the usage-limit
stop, j24 re-claimed; both pass, last writer kept).

## Open decision (owner): waivers for provably dead code

The 2026-12-11 rule waives only blocks where the original faults. Four wave j deferrals have target
blocks that no input reaches, proven from the asm; the candidates otherwise match:
- 0x005bcc50: 6 `je` taken directions (0x5bcc76/83/90/9d/aa/b7): esi = edi only after edi was tested
  non-null; v4.cpp 20/20 blocks, no mismatch.
- 0x0045eda0: block 0x45ee21 (OutputDebugStringA): reached only with esi==0, which returned at 0x45edcb.
- 0x00471ce0: blocks 0x471d1b..0x471d6c: `[this+4]` is stored 0 just before the test.
- 0x00475b40: 0x475b56/0x475b6f call `_Xlen` 0x5ec1c0 (throws); 0x475b8b/0x475ba6/0x475baa are reachable
  only if it returned. v2.cpp.
Lead recommendation: allow a `dead` waiver kind in `specs/coverage_waivers.tsv` with the proof in the
reason column, lead-only, same audit as fault waivers.

## Next checkpoint, added by wave j (for Devin lane A)

8. Heap model: a spec/layout form for pointers the emulator heap owns, so `HeapReAlloc`/`HeapFree` of a
   spec-supplied block is valid: 0x00454550, 0x004544c0, 0x0045e130, 0x004acc30 (node chain at
   0x00a64f50).
9. 0x0046b080 stores an esp-derived stack address into a global record (stable stack addresses).
10. Gate diagnostics: "caller-owned stack memory differs" should print address, original and
    reconstruction bytes (0x004a92c0 resume from v9.cpp; also check the `IDirect3DTexture8::LockRect`
    buffer is at least 0x10000 u16).
11. COM models: `IDirect3DVertexBuffer8::Lock` of 0x60/0x240 bytes plus a probe hang guard (0x005ce020; a
    probe ran for over 10 minutes); `ID3DXMesh::GetAttributeTable` (vtable +0x48, 20-byte records,
    0x00466ca0); a fake-file model behind the fopen wrapper 0x46b1a0 (0x004d8020).
12. GetVersion stub (0x00507a20 re-accepted only as accepted-runtime with `emu=skip:win32 GetVersion`).
13. 0x005b5a60: bound its list/loop so it runs at T1 without the skip (300 s wall).
14. `call_regs_cdecl` into the SEH-framed CRT free 0x5dc114 reports "caller-owned stack memory differs"
    where `cdecl_` passes (j13, j21): runtime or gate bug.
15. Strengthen (weak passes, unvaried data): 0x00459670 (0x1cc-byte records), 0x0045a230
    (0x009f05f8-0x009f0684), 0x0054e757 (0x00b1d3dc/e4), 0x004a9470 (0x0064ad68 records), 0x005b8e10
    (0x1000-slot table at +0x4c, 8 filled), 0x00509f00, 0x0047dae0 (0x00a532f0), 0x005cd720
    (0x00b2e5b4), 0x0046b110 (0x009fb2d8), 0x004df340 (0x00a94e50), 0x0050dfd4/0x0050e0b4 (blend table
    0x00948c00), 0x0050e06d, 0x00503ba0 (id tables 0x0066a6b0..), 0x0050c05d/0x0050c0fb (0x006f6dc4 marks
    buffer), 0x0045a330 (keyword table 0x0063ef90), 0x004fff80, 0x005b74b0, 0x00472030 (null Data04 only
    with Length08 0), 0x00451220 (real slot vtable), 0x0053a393, 0x004ea0b0.
16. Lease length: a usage-limit stop outlived the 2 h lease (double accept of 0x0050c05d).

### Tokens: j

Window 2026-12-18T08:00:00+00:00 to now (UTC). Counted from the transcripts by `tools/token_report.py` (one row per API response). Total = input + output + cache read + cache write. Priced = input-equivalent at API price weights (output x5, cache write x1.25 (5 min) / x2 (1 h), cache read x0.1). Compaction calls are not recorded with usage.

| Line | Workers | Accepts | Defers | Input | Output | Cache read | Cache write | Total | Total/accept | Priced | Priced/accept |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 0-256 <synthetic> COUNT 3 | 4 | 0 | 0 | 0.2K | 66.8K | 5,411.9K | 274.6K | 5,753.5K | - | 1,218.6K | - |
| 0-256 sonnet COUNT 3 | 24 | 91 | 23 | 1.4K | 511.9K | 36,249.9K | 1,659.2K | 38,422.4K | 422.2K | 8,259.9K | 90.8K |
| retry opus COUNT 1 | 11 | 9 | 2 | 0.3K | 91.7K | 4,736.5K | 475.9K | 5,304.4K | 589.4K | 1,527.1K | 169.7K |
| **workers** | 39 | 100 | 25 | 1.9K | 670.4K | 46,398.4K | 2,409.7K | 49,480.3K | 494.8K | 11,005.6K | 110.1K |
| **lead** | - | - | - | 0.3K | 48.6K | 20,281.2K | 337.4K | 20,667.4K | 206.7K | 2,946.2K | 29.5K |
| **all** | | 100 | | | | | | 70,147.7K | 701.5K | 13,951.9K | 139.5K |

Workers without a JSON summary (counted, 0 accepts): j20, j01, j04, j18, j15, j13, j19.

# Devin Session 2026-12-20 (Lane C, strengthen batch 6)

Worktree `ogp4-devinc`, branch `devin/lanec-strengthen-06`. Lane C scope only:
`specs/layouts/poolbig_00535d14.json` (new) and this note. No ledger command touched the live
ledger; the full-gates verification below ran against a throwaway copy (`GP4RE_HOME` redirect,
same pattern as `tools/laptop_ro.py`). No accepted source under `src/` was edited. Scratch tooling
under `build/scratch/00535d14/` is evidence, not PR content.

Address: **`0x00535d14`** (`FileRecord_Load`, the game-file loader: vet, open, window checks,
header/trailer modes, pool-allocated compressed reads, checksum verification, the custom LZ
decompressor, and the "jacqu" watermark scramble).

## For the lead

1. Re-verify `0x00535d14` as a no-model batch after the mechanical ledger rename
   (`FUN_00535d14` -> `FileRecord_Load`, both the definition and the `GP4_IMPL` line; nothing else
   in the body changes) and the exact `GP4_IMPL` substitution in section 3. The strengthened spec
   passes the full gates in scratch, **including the reconstruction**:
   lint pass, build pass, shape pass tier A, emu pass, **200/200 cases, zero invalid, ni_checked 15**,
   53/57 blocks (92.9%) and 58/76 branch directions (76.3%). Verification json:
   `build/scratch/00535d14/verify-try.json` (text in section 6).
2. **No waiver is requested.** The strengthen request's waiver half ("dead `0x535fcf`/`0x535fe1`")
   is obsolete: `0x535fcf` already carries a lead waiver (`exempt_blocks` in the report) and
   `0x535fe1` (the ReadFile-failure exit) is now covered honestly by the lane-A ReadFile model
   (PR #122) - the strengthened spec hits it whenever a read-failure draw lands on a case whose
   vet/window pass. The four remaining missing blocks are not waiver material; section 7 classifies
   them.
3. The spec carries **`seed=3065489052`**. This is not cosmetic: it places a checksum-verifying
   fake file at case index 0 and keeps the first 200 case seeds clean of three analysed invalid
   combinations (section 4). The seed is the result of an offline search over the oracle's own
   deterministic input generation; everything is reproducible (the search and filter code is in
   scratch for inspection). If the spec language ever grows per-case value pinning, the same
   coverage can be expressed without seed engineering - a lane-A note, not a request.
4. The spec drops `surfcopy_00549d55` from the layout list. That layout existed to feed the
   allocation-failure error path (`0x538a77`): a 960000-iteration surface fill plus an error-print
   chain that descends into DirectInput cooperative-level polls (`0x50a1a0`/`0x50a230` loop on
   import stubs) and message-box UI. Neither ending is modelled, so the error path can never
   complete validly in the oracle; the strengthened spec instead keeps the domain free of the
   inputs that reach it (section 4, item A). `pool_005389b9` is likewise replaced, not modified -
   the sibling functions using it are untouched.
5. `0x535fbd` (the error path's status-0x12 exit) therefore stays uncovered: it is neither dead
   nor faulting - it is genuinely reachable by tiny compressed files - so it is not waiver
   material. Covering it honestly means modelling the error-print chain (lane A import-model
   work). Section 7 has the details.

## 1. What was weak

The accepted spec passed, but the lane-A probe of it (lanea-3 note) measured **37/57 blocks and
44/76 branches with 13 invalid cases**. Three structural gaps:

- **The checksum verification never ran deep.** Blocks `0x535f21`/`0x535ff3` (the biased-verify
  compare/mismatch), `0x535efd` (exact compare), `0x535f2e`/`0x535ffc` (full match) need a fake
  file whose trailer checksum words actually match the computed ones - a 1-in-2^16 or 1-in-2^32
  event per file. Random fuzzing never produces them. This was the strengthen request's explicit
  ask: "fake-file seeds whose trailer checksums verify".
- **The compressed path was barely exercised.** The old pool layout (`pool_005389b9`) left too
  little free space: compressed allocations failed or evicted, and the decompressor blocks
  (`0x535f3f`/`0x535f5b`/`0x535f60`), the output-window checks and most of the type matrix stayed
  cold.
- **Invalid cases.** 13 of them: tiny header-mode files whose compressed bit comes from file
  content underflow the body size to a huge unsigned value; the (signed) window-max check passes
  it, the compressed path skips the min check, the huge allocation fails, and the error path then
  faults in the oracle (section 4, item A). Plus zero-length bodies hanging the checksum loop.

## 2. The strengthened input model

Same record/name/type-bits shape as the accepted spec, with these changes:

- **`layout=poolbig_00535d14`** (new layout, this PR): same allocator contract as
  `pool_005389b9`, but the free stretch is 0x7f00 bytes - larger than any compressed body the
  window admits (max 0x2400) - so compressed allocations always succeed without eviction. The pool
  memory is the scratch stretch `0x20100000+`, 1 MiB above the scratch base, disjoint from all
  case buffers. The layout also allocates a padding `ptr[0x2000]` first (written to the unused
  slot-4 base dword): case buffers then start at least 0x2000 above the scratch base, so the
  decompressor's backward match references (up to 0x2000 behind the output cursor) can never step
  off the bottom of the scratch mapping. Without that padding random compressed streams fault in
  `0x53703b`'s `rep movsb` - an input-domain artefact, not a game behaviour; with it the
  decompressor runs clean (verified: the `0x53703b` faults disappear from the probe).
- **Window minimums are positive** (`1`/`0x40`/`0x1000`). The old zero/negative minimums let
  zero-length and underflowed bodies through: a zero-length body in trailer mode hangs the
  checksum loop (`rep` count zero semantics) past the instruction cap. Positive minimums reject
  them at the signed min check - except compressed files, which skip that check; those are handled
  by the seed filter instead.
- **Window maxima are small** (mostly exactly the file buffer size 0x2400): the checksum/decompress
  cost stays proportional to a few KB, so 200 cases fit the wall clock with the nightly running.
- **`mode54` (trailer) is usually 0xff** and `mode53` (header) is 0xff in 2/8 of cases: the verify
  chain needs trailer mode, and the type matrix needs header mode; the mixture covers both.
- **The pinned header type byte `0x00826d29` never has bit 7 set.** Pinned bytes only survive the
  short header read of tiny files - exactly the files whose compressed body size underflows. With
  bit 7 clear, tiny files can never enter the compressed path through pinned bytes; the remaining
  route (content byte 4 of a 5..0x23-byte file) is excluded by the seed filter.
- **`typebits` is exclusive and mostly `0x40000`** (accept-any) with occasional `0`/`1`/`0xbffff`
  for the vet-scan branches.

## 3. The substitution

Replace the whole `GP4_IMPL` line (after the mechanical rename) with:

```cpp
GP4_IMPL(0x00535d14, FileRecord_Load, "regs() -> (eax, ecx, edx, cf, pf, af, zf, sf, of); seed=3065489052; globals=fuzz:i32+layout=poolbig_00535d14; gfields={0x00826d11:ptr[0x60]:{0*12/1:u8{=0x61,0x62,0x63,0x64,0x65,0x6e,0x73,0x74,0x2e,0x30,0x39,0,0x5c},0x38:ptr[0x2400]:bytes,0x44:i32{=1,1,1,1,1,1,1,1,0x40,0x1000},0x48:i32{=0x2400,0x2400,0x2400,0x2400,0x2400,0x2400,0x2400,0x2400,0x100,0x1000},0x4c:u32{=0x40000,0x40000,0x40000,0x40000,0x40000,0x40000,0x40000,0,1,0xbffff},0x53:u8{=0,0,0,0,0,0,0xff,0xff},0x54:u8{=0xff,0xff,0xff,0xff,0xff,0xff,0xff,0}},0x0081ea28:u32{=0,0x1234},0x0081ea2c:u8{=0,0xff},0x00829276:u8{=0,0xff},0x0082927c:u32{=0,0x40},0x00826d25:u32{=0xabadfeed,0,1},0x00826d29:u8{=0,0x02,0x0d,0x10,0x11,0x12,0x41,0x7f},0x00829272:u16{=0,0xffff,0x1234},0x00829274:u16{=0,0xffff,0x5678},0x007c2bfc:u8{=0x6a,0x20},0x007c2bfd:u8{=0x61,0x20},0x007c2bfe:u8{=0x63,0x20},0x007c2bff:u8{=0x71,0x20},0x007c2c00:u8{=0x75,0x20},0x007c2c05*43/1:u8,0x00a562e9:u8{=0},0x0082fcc0:u32{=0,1,0xffffffff},0x0082fcc8:u32[0..7],0x0082fccc:u32[0..7],0x00835846*8/4:ptr[0x40]:u8{=0,0,0,0x11,0x20,0x41,0xff}}")
```

(Also in `build/scratch/00535d14/spec-final.txt`.) The body does not change at all; the verified
candidate is byte-identical to the accepted source outside the rename and this line.

## 4. The seed engineering (the strengthen request's checksum half)

The fake-file system (`gp4re/stubs.py`) derives each case's file deterministically from the case
seed, and the case seeds are `(spec.seed * 1000003 + 0x00535d14 * 7919 + i) mod 2^32`. Both halves
are deterministic, so the input distribution can be *searched offline*:

1. **Scanner** (`build/scratch/00535d14/scanseeds2.cpp`, a multithreaded exact replica of the
   stub's MT19937 file generation and the loader's checksum): over 20M seeds, 224 files whose
   trailer words match the computed checksum in one of the two verify modes (exact dx, or biased
   `dx+0x8065`; full/both-word matches are ~1-in-2^32 and absent). The scanner was validated
   byte-exactly against the Python stream.
2. **Cooperation filter** (`seedfilter.py`, replicating `CaseGen` draw-for-draw): the hit case's
   inputs must actually put it through verification - trailer mode, fitting window, vet passing,
   reads succeeding, and (in header mode) a verify type. 69 of 224 cooperate. The replication was
   verified byte-exactly against the emulator's real input writes
   (`build/scratch/00535d14/diffinputs.py`: record bytes identical).
3. **Window filter** (`seedsearch.py`): the 200 case seeds around the placement must contain no
   invalid combination:
   - **A. tiny compressed header files** (size 5..0x23, content bit 7 set, header mode): body size
     underflows huge, passes the signed max check, skips the min check, the huge pool allocation
     fails and the error path runs into the unmodelled print chain (probe evidence before the
     filter: `fault@0x549d51`, the surface fill);
   - **B. zero-body compressed files**: checksum count zero, timeout at `0x536449`;
   - **C. decompressor backward-reference faults** - eliminated by the layout padding instead
     (section 2).
4. **Placement**: hit seed `15011968` (a biased-dx match, file size 41) at case index 0, i.e.
   `spec.seed = (15011968 - 0x00535d14*7919 - 0) * 1000003^-1 mod 2^32 = 3065489052`. Its window
   [15011968, +200) is clean.

The hit case verifies through the biased path exactly as designed: it reaches `0x535f21` and
takes the mismatch exit `0x535ff3` (status 7, observed in the trace), covering both blocks. This
is why `seed=` must stay in the annotation: with any other seed the first-200 window changes and
both the checksum coverage and the invalid-combination freedom are lost.

## 5. Coverage delta

| | accepted spec (lanea-3 probe) | strengthened spec |
|---|---|---|
| cases | 231 valid / **13 invalid** | **200/200 valid, 0 invalid** |
| blocks | 37/57 | **53/57** |
| branches | 44/76 | **58/76** |

Newly covered includes the checksum-verify blocks `0x535f21`/`0x535ff3`, the decompressor blocks
`0x535f3f`/`0x535f5b`/`0x535f60` and their surrounding compressed-path logic, the type-matrix
region, the "jacqu" watermark scramble `0x535fa8`/`0x535fb2` (a type-0x0d skip-verify success in
the window whose five bytes all match), and the ReadFile-failure exit `0x535fe1`.

## 6. Verification

Full differential verification of the accepted reconstruction plus only the mechanical rename and
the spec substitution, against a copied ledger (`GP4RE_HOME`), `build/scratch/00535d14/verify-try.json`:

```text
overall pass
lint pass, build pass, shape pass
emu pass: 200/200 cases, 0 invalid, ni_checked 15, fs_ok true
coverage 53/57 blocks (92.9%) and 58/76 branch directions (76.3%)
missing blocks: 0x535efd, 0x535f2e, 0x535fbd, 0x535ffc
one warning: 53 unvaried bytes (section 7)
```

The same input set probed original-only for reference: `build/scratch/00535d14/probe-hit.json`
(200/200, identical coverage).

## 7. What remains, honestly classified

Missing blocks:

- `0x535efd` (exact-dx compare) and `0x535f2e`/`0x535ffc` (full-match exits): reachable, but only
  by files whose checksum words match exactly - the exact-dx compare additionally excludes the
  biased hit by construction (one seed cannot be both). These are not dead and not faulting: they
  are statistically absent from any feasible random input distribution (full matches are
  ~1-in-2^32 per file; scanning even 20M seeds finds none). Not waiver material; documented here.
- `0x535fbd` (status 0x12 after allocation failure): genuinely reachable by tiny compressed files,
  but completing it needs the error-print chain modelled (surface fill plus DirectInput/UI calls).
  The strengthened domain deliberately excludes those inputs instead (section 4A). Lane-A
  import-model work could cover it later.

Missing branch directions are mostly the type-matrix `je` arms for types that random content
rarely produces (`0x535ed2`/`0x535edd`/... `je` taken, each a 1-in-64 content event within header
cases), the exact-match arms fed only by exact checksum hits, and the output-window rejects of the
decompressor, which need a decompressing case whose output length falls outside the window.

The one warning, 53 unvaried bytes, breaks down as:

- `0x829878+8`: pool slot-1 state bytes - constant by design in `poolbig_00535d14` (a coherent
  pinned pool); honest per-case variation would need correlated multi-field pool states, the same
  schema gap batch 5 reported for vectors.
- `0x833d18/46/48/51/74/79/85/8b` (12 bytes): read at `0x54d751` in the type/extension scan -
  game data tables, constant in the real game ("constant tables are fine").
- `0x826d2d+24`: header bytes past the pinned type byte, overwritten by the header read for any
  file of 5+ bytes; only tiny files read them as passive data.
- `0x826dbe+3`, `0x7c2c01+4`: copy/compare payload areas read as data only.

## 8. Lane-A notes (not requests)

- The compressed-body checksum/decompress paths of this loader are exactly the kind of input
  structure the spec language cannot express (content-derived correlations); seed engineering
  worked here only because the fake-file stream is seed-deterministic. A `file=` content-override
  or per-case pinning feature would make this class of coverage direct.
- The error-print chain (`0x53c8c8` -> `0x536920`/`0x50a1a0`/`0x50a230`) is the natural next
  import-model candidate if `0x535fbd` coverage is ever wanted.

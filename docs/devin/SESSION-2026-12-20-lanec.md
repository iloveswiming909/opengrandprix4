# Devin Session 2026-12-20 (Lane C, strengthen batch 2)

Worktree `ogp4-devinc`, branch `devin/lanec-strengthen-01`, fast-forwarded through `origin/main`
`78825ff` (PR #119) before this batch. Lane C scope only: `specs/layouts/`, `specs/constants.json`
and this note. No ledger command was run and no accepted source under `src/` was edited. Scratch
proof/probe files under `build/scratch/00524568/` are evidence, not PR content.

## For the lead

1. Re-verify `0x00524568` after the timeout-unit fix below. The strengthened input is already in its
   accepted spec as `layout=objs_00524f38`; no layout substitution in the source is needed. I do
   recommend adding `; wall=1200` to that spec, the same wall as its heavy callee `0x00525581`: with
   the corrected timeout units the deep HUD-zoom path is legitimate fixed-bound work, and the default
   300 s gate is too short for a 200-case differential run.
2. **Gate bug (lane A1):** `Machine.call` passes `timeout_ms` straight to `uc_emu_start`, but the
   Unicorn C API takes microseconds (the Python docstring says milliseconds, but the value is passed
   through unchanged; empirically `timeout=100000` stops after about 0.1 s). Thus a nominal 300 s
   budget becomes about 0.3 s per run. The conversion should be equivalent to
   `timeout=max(1000, int(timeout_ms * 1000))` at `gp4re/emu.py:579`, with the hanging-run test
   tightened so it distinguishes 5 ms from 5 us. Evidence here: unpatched deterministic logging had
   five timeout runs at 0.30-0.31 s; the same 40-case input sequence with only `timeout_ms*1000`
   applied in scratch had 311/311 OK calls and no invalid case.
3. The accepted file `src/gp4/c/0052/00524568.cpp` now fails the current naming lint before any gate
   because the ledger name is `Keys_PollViewMode` while the old source says `FUN_00524568`. For the
   D17 check I used a scratch copy whose only change was that mechanical rename. If the no-model
   batch hits the same lint, it needs the same rename or the lead's normal old-name exemption path.
4. `tests.test_input_layouts.GlobalInputLayoutTests.test_ptr_bias_and_nullable` is already broken on
   clean `origin/main` here: the test's mock `alloc` does not accept the new `heap` keyword passed by
   `global_buffers`. This is independent of the Lane C diff.
5. No gate mismatch or real break was found in `0x00524568` under the strengthened input. No dead
   branch waiver is requested for it. The missing directions listed below are reachable mode/key
   combinations that the 40-case random sample did not happen to hit.

## 1. `objs_00524f38`: object tables, ring geometry and HUD zoom state

The layout was rewritten from a small first-revision overlay into a 217-field overlay for
`0x524f38 -> 0x52537b -> 0x525581 -> 0x526da3/0x525752`. It is deliberately composed last because
the older `ptrtab/ptrs/ring/pos/tabs` layouts are wider than the valid state for this chain.

Loader evidence (`0x0055ab0e` and `0x0055ac8a`):

- object pointers are `0x8943a0 + min(word & 0x3fff, [0x868558]-1)*0x160`, hence aligned main-ring
  records and never null/`0xffffffff`;
- `0x6f2f6c`, `0x6f306c` and `0x6f326c` are independent ring-record pointer tables;
- `0x6f2fec[k]` is exactly the same pointer as `0x6f306c[k]` because one `edi` is stored to both
  tables. The apparent first-entry mismatch in the captures is a capture-page artifact: the tables
  cross the `0x6f3000` page boundary, while entries wholly in the captured page are equal. A direct
  write scan also finds only the same loader write to both tables;
- scalar object entries are sign-extended i16 dwords, except `0x6f38ec`, which is zero-extended u16;
- `[0x6f3ad8]` is pinned to the full 32-entry capacity so every generated selection index 0..31 is
  inside the count. Captured counts are lower (`0xc..0x15`), but the layout language cannot express
  `index < count`; a full object table is the largest valid subset.

The ring is now the capture-c1e-shaped maximal main ring rather than the first 32 synthetic records:

- `[0x868558]=0x41f`, `[0x866ec4]=0x5aaa0`, `[0x866ed8]=0x2d4a0`;
- lap start `0x8943a0`, lap end `0x8eee40`, pit start `0x8ef260`, pit end `0x902660`;
- object pointers draw main-ring records 0..1054. That is not an arbitrary restriction: the loader
  clamps with `[0x868558]-1`, the lap-record count, so pit-record object pointers cannot arise from
  this loader. Pit comparisons in the consumers are defensive/legacy paths, not evidence that the
  object tables need pit pointers;
- record words +0/+4/+6/+8 vary as signed i16 for every reachable main-ring record, because capture
  pages show real geometry while the image bytes are zero. Word +0x1a varies as a plain u16; it is
  masked and reduced modulo the lap length in `0x52513d`, and existing `pitw/trackgeo` layouts
  already treat it as any word.

Because `points_into` currently works only on one plain field, the 32 entries of each pointer table
are written out explicitly. That is verbose but intentional; a repeated `points_into` schema feature
would be a useful lane-A/schema improvement, not a reason to keep the old invalid 0/-1 pointers.

## 2. Safe-`idiv` input domain

The proof now backed by the layout is:

- `[0x6f3b00/04/08]` come from the selected `0x6f306c` record words alone (`0x524fa4`);
- `[0x7a8dd4/d8/dc]` come from the independent `0x6f2f6c` record plus sign-extended object offsets
  (`0x526da3`);
- x/z centre-word differences are at most `(32767+32768)<<6 = 4,194,240`;
- the lateral sine/cosine contribution exists only on the `0x7a8d` endpoint and is at most
  `32768*8 = 262,144` after the Q14 scaling;
- y differences are at most `(32767+32768+32768)<<3 = 786,424`;
- therefore the vector length in `[0x6f3b0c]` is below about 6.36 million even for independent
  extreme fields, so `length*0x140 < 2.033e9 < 2^31`;
- every divisor in `0x5257f2`, `0x5258c7`, `0x525930` and `0x5259be` is explicitly forced nonzero
  before use. The pre-overlay `fault@0x005257f2` class is therefore explained and eliminated.

## 3. HUD zoom feedback and car positions

`0x551b64` scans 22 cars, reads raw fixed-point positions +0/+4 with `sar 5`, subtracts the camera
position, transforms them through `0x51e502`, and adjusts the scale by the constants
`0x4100/0x3f00` for up to `[0x6f3bc0]=0x80` passes until exactly the configured in-band count is
seen. This is heavy but bounded work, not a hang.

The first overlay drew car positions only in +-2^21 raw units. That was too narrow: capture raw
magnitudes reach 16.4m/46.4m, while the ring-derived camera coordinate bound is about 2.36m after
the `sar 5` scaling. The layout now draws +-75,517,472 raw units (32 times the camera-unit bound),
covering the capture domain and the geometric valid domain without using full-width incoherent car
positions.

HUD tuning/state now modelled or pinned includes the scale clamps `0x80..0x1f00`, resolution-derived
`[0x875270]`, the band constants `[0x876ef0]`/`0x9e1758..64`, the mode/restart bytes, the D3D device
(null or `IDirect3DDevice8`), the 640x480 surface pointer, and the nullable F1 Audio Data Transfer
object. `[0x88fba0]` is bounded as a Q14 control scale 0..0x4000.

Known approximation: `[0x875270]` is really width-correlated, and some object arrays are present
only when bits of `[0x86855c]` say the loader emitted them. The layout language cannot express those
conditional correlations. The chosen values are individually valid and the unreachable feature cases
do not affect safety, but exact cross-field coherence remains schema work.

## 4. Constants and remaining unvaried bytes

Added evidence-backed constant ranges to `specs/constants.json`:

| range | meaning | evidence |
|---|---|---|
| `0x6f39c0..0x6f3a34` | candidate-camera due/hold/weight tuning | no write operand found; identical in image and c1b/c1c/c1d/c1e; stops before runtime `0x6f3a34` |
| `0x6f3a3c..0x6f3aac` | seven 16-byte candidate-mode rows used by `0x525dc2` | no write operand found; ends before runtime due time `0x6f3aac` |
| `0x679bbc..0x679bc8` | restart saved-camera/mode constants copied by `0x524dc7` | no write operand found; identical in image/captures; stops before runtime flags `0x679bc8` |
| `0x934f2c..0x934f54` | camera-shake amplitudes and border offsets read by `0x550798/0x5500b0` | no write operand found; identical in image/captures |

The write check was not the earlier unsynchronised linear disassembly. It scans every dword
displacement in the range in executable sections, then decodes the owning function with Capstone and
keeps only memory operands with write access. The corrected scan immediately catches the real writes
to the nearby zoom-loop scratch dwords, so the zero-write results above are meaningful.

After the final probe, the remaining unvaried ranges are accounted for:

- the Q14 sine/cosine table `0x7c5c5c..0x7c8db0` is already lead-proven constant data;
- the `0x6f39xx` and restart bytes above are constants;
- `0x644xxx` bytes are static car-part names, lookup words, floating-point data and asset strings.
  They were not added as broad constant ranges because nearby dwords such as `0x6448c0`,
  `0x644ba8`, `0x644bac`, `0x644bbc` and `0x644c08` are real runtime state with direct writes;
- `0x7c2bxx` bytes are the static lookup/driver-name area. They were likewise left out of broad
  constant ranges because `0x7c2b0e` and the driver-name byte at `0x7c2b3c` have direct runtime
  writes nearby.

So the remaining warning is not missing HUD input layout; it is a mixture of already-proven
constants and static data interleaved with runtime bytes.

## 5. Validation

Input generation sanity check: 6,025 writes for one case; all 32 `0x6f2fec` aliases equal their
corresponding `0x6f306c` entries; `[0x6f3ad8]=32`; ring pointers are record-aligned.

Original-only probe of the final layout, scratch timeout-unit correction only:

```text
passed 40 / invalid 0 / cases 40
coverage 85/87 blocks, 110/114 branch directions
missing blocks 0x5246d5, 0x52494a
missing directions 0x5246ca:taken, 0x5246d3:fallthrough,
  0x524921:taken, 0x524948:fallthrough
```

Full differential verification of the semantically identical scratch-renamed reconstruction, same
scratch timeout correction:

```text
overall pass
lint pass, build pass, shape pass tier A (globals_jaccard 1.0)
emu pass: passed 40, invalid 0, cases 40
coverage 85/87 blocks, 110/114 branch directions
missing blocks 0x5246d5, 0x52494a
missing directions 0x5246ca:taken, 0x5246d3:fallthrough,
  0x524921:taken, 0x524948:fallthrough
```

For comparison, the unpatched current pipeline on the final layout had one timeout in its first ten
cases (`timeout@0x00551c58`), in the zoom-loop car scan, at about 0.3 s. That is the unit artifact
above, not an input-domain failure.

The missing blocks/directions are ordinary sparse key/mode combinations:

- `0x5246ca/0x5246d3` are nested `0x40` camera-mode/state combinations;
- `0x524921:taken` needs the viewed car byte +0x7a bit 0x40 after the preceding guards;
- `0x524948:fallthrough` needs a non-sign result from the key-4 `0x524b3d` call.

They are not evidence of a dead invariant and no waiver is requested. Evidence artifacts in scratch: `probe-final-count40.json`, `verify-cand40.json`, `probe-standard10-final.json`, `logprobe40.txt`, `logprobe40x.txt` and `write-scan-fast.txt`.

## Next

1. Land the timeout-unit fix, add `wall=1200` to `0x00524568`, and reverify it as a no-model batch.
2. Consider repeated `points_into` and table-alias schema support; this layout is correct but
   necessarily verbose and expensive to load.
3. Continue Lane C strengthen requests with the next unvaried/uncovered accepted spec.

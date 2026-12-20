# Devin Session 2026-12-19 (Lane C, strengthen batch 1)

Worktree `ogp4-devinc`, branch `devin/lanec-strengthen-01`, merged with `origin/main` through
`af6bd17` (PR #117). This is Lane C work only: layouts under `specs/layouts/` and recommended
`GP4_IMPL` strings in this note. No ledger authority was used and no accepted source under `src/`
was edited. The scratch files used for the verification runs are not part of the PR.

## 1. `texrecs_00451540`: real texture-record fields

`specs/layouts/texrecs_00451540.json` now models the 8 x 0x4c texture records instead of only
their byte +0x20 and texture +0x38:

- +0 is the reference count, drawn 0..3;
- +4 is a nullable heap buffer (`0x004545e0` null-checks it before calling the release path);
- +0x38 is always a modelled `IDirect3DTexture8` (the lock/unlock callers do not null-check it);
- +0x40/+0x44 are nullable COM textures released before +0x38;
- byte +0x20 still mixes 0, 1 and 0xff; other bytes stay random.

The evidence is `0x00451220`/`0x004512b0`: when the count reaches zero they release +0x44, +0x40
and +0x38 through vtable slot +8, free and null +4, and remember the freed index. `0x00451540` and
`0x004514f0` use +0x38 as the texture.

Validation after the strengthening (all overall pass, emu pass, 200/200 comparisons, 0 invalid):

| function | blocks | branch directions | notes |
|---|---:|---:|---|
| `0x004545e0` | 32/32 | 40/40 | the original null-`Buffer04` branch `0x454730:taken` is covered |
| `0x00451370` | 6/6 | 6/6 | direct texmgr user |
| `0x004514f0` | 3/3 | 4/4 | direct texmgr user |
| `0x00451540` | 3/3 | 4/4 | direct texmgr user |
| `0x004595b0` | 3/3 | 2/2 | direct texmgr user |
| `0x00449410` | 4/4 | 4/4 | indirect user through `rend_0044d280`; one pre-existing caller-liveness warning |
| `0x0044d280` | 1/1 | 0/0 | indirect user through `rend_0044d280` |

## 2. `wheelqueues_00643b20`: shared wheel-texture queues

`specs/layouts/wheelqueues_00643b20.json` covers all 33 dword queue slots: nine at
`0x00643b20..0x00643b43` and 24 at `0x00643b48..0x00643ba7`. The byte at `0x00643ba8` begins the
next string constant and is not part of the queue. Slots are -1 when empty, otherwise texture-record
indices. The shared safe domain is {-1, 0, 1} because the narrower `0x004841d0` manager model lays
out only records 0 and 1.

Scratch copies verified with these source-spec substitutions (the accepted sources themselves are
left for the lead):

- `0x004841d0`: replace the whole inline `gfields={0x00643b20..., 0x00643b48...}` suffix with
  `globals=layout=wheelqueues_00643b20`.
- `0x0048d8d0`: insert `globals=layout=wheelqueues_00643b20;` before `gfields` and delete the two
  inline queue fields `0x00643b20*9/4` and `0x00643b48*12/4` from that `gfields` list.

Validation of those scratch copies:

| function | result | blocks | branch directions | missing |
|---|---|---:|---:|---|
| `0x004841d0` | overall/emu pass, 200/200, 0 invalid | 19/19 | 18/20 | `0x4841f9:taken`, `0x484240:taken` |
| `0x0048d8d0` | overall/emu pass, 200/200, 0 invalid | 21/21 | 21/22 | `0x48dc9c:taken` |

The three missing directions look dead, but I have not edited the lead-only waiver files:

- `0x4841f9:taken` and `0x484240:taken`: the outer test at `0x4841ed`/`0x484236` has already
  established that the queue slot is not -1. The release callee `0x00451220` does not write the
  queue slot; repeated iterations leave it non--1 until the record refcount reaches zero, at which
  point the refcount test exits the loop. The sentinel-equality exit is therefore unreachable.
- `0x48dc9c:taken`: this is the zero-length result of the `repne scasb` strlen idiom for the first
  copied table entry. That entry is copied from the nonempty constant `visorspecmap.tga`, so its
  length cannot be zero.

`0x0048d8d0` still reports 214 unvaried bytes. They are accounted for, not missing layouts:

- 194 bytes are read-only texture filename literals (`cpt_jor_art2.tga`, the two driver names,
  lightmap names, `michelin_tread_0_right_0.tga`, `wheel_michelin_0.tga`, `visorspecmap.tga`);
- 20 bytes are CRT/runtime-owned state: `0x009ee120+4` TLS index, `0x00b47830+4` CRT locale
  codepage state, `0x00b47c20+4` CRT fd-table capacity, and `0x00b47c40+8` CRT heap handle/type.

## 3. `0x00494690`: camera matrix, mode state and camera cars

Two new layouts are committed:

- `camera_00494690.json`: varies all twelve coefficients in the first three matrix rows in [-1,1],
  keeps the translation x/z domains at +-41000, and uses a discrete y set biased around the mesh
  plane heights. It also varies the spray mode byte, the `0x00679bdc` mode state, the camera-car
  index tables, and the four car pointers.
- `camcar_00494690.json`: the 0x380-byte camera-car record with the position triple at
  +0x364/+0x368/+0x36c.

The matrix is deliberately a synthetic over-approximation, not a claim that real camera matrices are
arbitrary affine matrices: the input-layout language cannot express orthonormality or correlations
between matrix coefficients. The y translation is correlated only statistically with the synthetic
mesh heights (small values duplicated); exact geometric correlation is outside the current layout
language.

Recommended source edit, including the already proposed name:

```cpp
GP4_IMPL(0x00494690, Spray_UpdateCameraEmitter, "cdecl() -> u8; globals=layout=mesh_00453330+camera_00494690; gfields={0x009fb0bc:ptr[48]:{0:u16{=0}, 2:u16{=2}, 4:u16{=1}, 0x18:u16{=1}, 0x1a:u16{=0}, 0x1c:u16{=2}, 6*2/24:u16{=1,1,4,1,0x10,0x20,7,0xffff}, 8*2/24:f32{=0.0}, 0xc*2/24:u32{=0x3f800000}, 0x10*2/24:f32{=0.0}, 0x14*2/24:f32{=0.2,0.2,0.0,0.0,-0.2,-0.4,-2.0,2.0}}, 0x009fb0c0:ptr[36]:{0:f32[-1100000..-900000], 4*3/12:f32{=-1.0,-5.0,-100.0,0.0,1.0}, 8:f32[-1100000..-900000], 0xc:f32[900000..1100000], 0x14:f32[-1100000..-900000], 0x18:f32[-1100000..-900000], 0x20:f32[900000..1100000]}, 0x009fb2d0:u32{=0x3f800000}, 0x00a533b4:f32{=1.0}}")
```

Final verification of that scratch copy:

```text
overall pass
emu pass passed 200 invalid 0 cases 200
coverage 15/16 blocks, 18/20 branch directions
missing blocks ['0x494a9e']
missing directions ['0x4947d2:taken', '0x49490c:taken']
```

Both directions of the surface-code-1 branch `0x494740` are now covered. The triangle surface-code
set duplicates code 1 (`{=1,1,4,1,0x10,0x20,7,0xffff}`) while retaining non-1 codes; this was needed
because a surface-code-1 mesh hit exits early, while non-1 hits are needed for the deep main/alt
paths. Both `0x49475c` mode-guard directions and both `0x494786` main/alt directions are covered.

The remaining block/direction evidence is split deliberately:

The original exemption evidence text is preserved here verbatim because the local
`coverage_exempt.json` edit was reverted before commit:

```text
Lane C static check 2026-12-20. Let h be the mesh height returned in t and y the camera height V[1]. The first guard at 0x49476e exits unless h+0.5 > y, so on every path past it f1 = h+0.5-y is strictly positive. The same sum is recomputed at 0x4947b3..0x4947c5 and compared with zero at 0x4947d2, so the exit jump there is never taken; 0x494a9e is its only target. On the main path the y update is y' = y + (-0.5*D.y + 0.005*B.y)*f1. D and B are rotation-matrix transforms of unit vectors, so both y coefficients lie in [-1,1] (also under the layout's [-1,1] synthetic matrix), hence y' = y + c*f1 with c <= 0.505. The clamp threshold is tp = h+0.5 = y+f1, so tp-y' = (1-c)*f1 >= 0.495*f1 > 0: y' is always below tp, the and 0x4100 test at 0x494905 is nonzero, and the je at 0x49490c never skips the clamp.
```

On re-check I would not treat both halves equally:

- `0x4947d2:taken` and its only target `0x494a9e` have a strong static proof. If h is the mesh
  height and y is `V.y`, the guard at `0x49476e` exits unless `h+0.5 > y`. The same sum is
  recomputed at `0x4947b3..0x4947c1` and subtracts y before comparing with zero at `0x4947c5`;
  ordered finite floating-point subtraction cannot change the sign of the same positive extended
  difference, so the exit jump at `0x4947d2` is never taken. This is a candidate dead-direction
  waiver for the lead.
- `0x49490c:taken` is **not** proven. Algebraically the main-path update is approximately
  `y' = y + (-0.5*D.y + 0.005*B.y)*f1`, with the coefficients bounded by a rotation matrix, so the
  ideal value stays below the clamp threshold. That argument alone is insufficient: the x87/f32
  rounding of two products and two additions can dominate when `f1` is a very small positive
  difference. I therefore did not commit a coverage-exemption row for it. It should stay open unless
  the lead supplies a rounding-aware proof or a counterexample.

The 252 still-unvaried bytes are also accounted for and should not be randomized as game input:

- `0x009e85a8+4`: one active vector-operation dispatch-table entry used by the matrix helpers;
- `0x009e8668+228`: the 57-dword implementation template copied into the dispatch table by
  `0x00578fad`;
- `0x009e8754+4`: that routine's processor/dispatch state;
- `0x009edc60+4`: CRT floating-point exception constant `0x173f` (no direct writes found);
- `0x00b49180+12`: SSE reciprocal-square-root constants (tiny threshold, 0.5, 3.0; no direct
  writes found).

## 4. `0x004ae2c0`: mode/state weighting and the cache-correlation limit

After the main merge, the accepted spec probe was:

```text
58 valid / 58 cases
coverage 32/34 blocks, 36/42 branch directions
missing blocks 0x4ae2c9, 0x4ae332
missing directions 0x4ae2c7:fallthrough, 0x4ae311:taken, 0x4ae323:taken,
  0x4ae32c:fallthrough, 0x4ae335:fallthrough, 0x4ae335:taken
```

Recommended primary strengthening:

```cpp
GP4_IMPL(0x004ae2c0, FUN_004ae2c0, "cdecl() -> i32; globals=layout=ptr_00679d30; gfields={0x00679bdc:i32{=0,1,1,2,4,5,5,6,8}, 0x009fa960:i32{=0,1}, 0x00a4dc28:ptr[0x24a4]:{0x08:ptr[16]:com=IDirect3DDevice8, 0x34*0x100/4:i32, 0x434*0x140/1:u8{0,0x80}, 0x574*0x100/1:u8{=0xff}, 0xe74:u8{=0}, 0xe78*0x100/4:i32, 0x1278*0x100/1:u8{0,0x80}, 0x1378*0x100/4:u32{=0xffffffff}, 0x1f78:u8{=0}, 0x1f7c*8/4:u32{=0,1}, 0x1f9c*8/1:u8{0,1,0x80,0xff}, 0x1fa4:u8{0,1}, 0x1fa8:u32{0x00a661e8,0}, 0x1fac:u8{0,1,0x80,0xff}, 0x1fb0:nptr[16]:com=IDirect3DVertexBuffer8, 0x1fc0:i32{=0x20,0}, 0x24a0:u32}, 0x00a66230:i32{=0,1,2,3,4,5,6,7,8,9,10,60}, 0x00a66234:nptr[16]:com=IDirect3DVertexBuffer8, 0x00a66238:u32{=0}, 0x00a69878:i32{=0,1}, 0x00a6e21c:u8{=0x80,0xb0,0xc0,0xc0,0xc0,0x00,0x40}, 0x00a70978:u32{=0}}")
```

Its verification is:

```text
overall pass
emu pass passed 200 invalid 0 cases 200
coverage 33/34 blocks, 41/42 branch directions
missing block 0x4ae2c9
missing direction 0x4ae2c7:fallthrough
```

The only missing path is the initial vertex-buffer `Unlock` edge. A second scratch variant makes the
vertex buffer non-null and sometimes sets the lock flag:

```cpp
GP4_IMPL(0x004ae2c0, FUN_004ae2c0, "cdecl() -> i32; globals=layout=ptr_00679d30; gfields={0x00679bdc:i32{=0,1,1,2,4,5,5,6,8}, 0x009fa960:i32{=0,1}, 0x00a4dc28:ptr[0x24a4]:{0x08:ptr[16]:com=IDirect3DDevice8, 0x34*0x100/4:i32, 0x434*0x140/1:u8{0,0x80}, 0x574*0x100/1:u8{=0xff}, 0xe74:u8{=0}, 0xe78*0x100/4:i32, 0x1278*0x100/1:u8{0,0x80}, 0x1378*0x100/4:u32{=0xffffffff}, 0x1f78:u8{=0}, 0x1f7c*8/4:u32{=0,1}, 0x1f9c*8/1:u8{0,1,0x80,0xff}, 0x1fa4:u8{0,1}, 0x1fa8:u32{0x00a661e8,0}, 0x1fac:u8{0,1,0x80,0xff}, 0x1fb0:nptr[16]:com=IDirect3DVertexBuffer8, 0x1fc0:i32{=0x20,0}, 0x24a0:u32}, 0x00a66230:i32{=0,1,2,3,4,5,6,7,8,9,10,60}, 0x00a66234:ptr[16]:com=IDirect3DVertexBuffer8, 0x00a66238:u32{=0,0,0,0,1}, 0x00a69878:i32{=0,1}, 0x00a6e21c:u8{=0x80,0xb0,0xc0,0xc0,0xc0,0x00,0x40}, 0x00a70978:u32{=0}}")
```

That variant also passes (200/200, 0 invalid), covers the Unlock edge, and reports 33/34 blocks,
39/42 directions, missing only the stream-source cache-hit block `0x4ae369` and directions
`0x4ae367:fallthrough`, `0x4ae36f:fallthrough`, `0x4ae36f:taken`. Thus the two variants cover the
full block/direction set in union, even though no single currently expressible spec does.

The reason is an input correlation, not a reconstruction defect. If lock flag `0x00a66238` is
nonzero, the original dereferences `0x00a66234` and calls the vertex buffer's Unlock vtable slot, so
a valid nonzero-lock state requires a non-null buffer. The cache-hit path instead needs the current
vertex-buffer pointer to equal the cache's stream-source pointer at `[cache+0x1fb0]`; with the
current spec language, independent generated COM allocations cannot alias, so the only expressible
equality is accidental null/null. That requires a nullable current buffer, which is valid only while
the lock flag is zero. A conditional correlation or pointer-alias primitive inside generated nested
structures would solve this; until then the primary null-safe spec plus the secondary Unlock-edge
variant is the honest validation strategy.

## 5. `0x004d9350`: callee-read fixed-point/body globals

The accepted spec leaves exactly the three requested callee-read dwords static. A 40-case probe shows
`0x006033fc+4`, `0x006039d4+4` and `0x00679be4+4` unvaried. They are read by `0x00408fa2` in the
`0x0051f924` chain: the first two are fixed-point multipliers and the third is the identity of the
body excluded from the correction. The accepted `0x005107da` spec already varies all three as plain
`i32`, and no division is involved in `0x00408fa2`, so the same safe domain applies here.

Recommended strengthening:

```cpp
GP4_IMPL(0x004d9350, FUN_004d9350, "thiscall(ptr[0x50]:{4:ptr[0x240]:{0x23c:u32{=0,1}}, 0xc:i32[0..3], 0x34:i32[0..3], 0x44:ptr[0x1a0]:{0x28*3/0x88:i32[0..2], 0x4e*3/0x88:u8{=0,1}, 0x4f*3/0x88:u8{=0,1}}, 0x48:ptr[0x1e0]:{0x8*3/0xa0:u32{0,0x1ffffff}, 0x68*3/0xa0:f32, 0x6c*3/0xa0:f32, 0x70*3/0xa0:f32, 0x86*3/0xa0:u8{=0,1}, 0x88*3/0xa0:f32, 0x8c*3/0xa0:f32, 0x90*3/0xa0:u8{=0,1}, 0x94*3/0xa0:u32[0..20000], 0x98*3/0xa0:f32, 0x9c*3/0xa0:f32}}) -> i32; gfields={0x006033fc:i32, 0x006039d4:i32, 0x00679be4:i32, 0x00a955bc*3/4:nptr[0x400]:bytes, 0x00a51fd8*3/4:nptr[0x41a0]:layout=chain_0048e020, 0x00a96a8c:u8{=0,1}, 0x00a96a88:u32[0..20000], 0x00aa1b54:u8{=0,1}}")
```

Verification:

```text
overall pass
emu pass passed 200 invalid 0 cases 200
coverage 42/44 blocks, 45/50 branch directions
missing blocks ['0x4d95ef', '0x4d9614']
missing directions ['0x4d9529:taken', '0x4d956e:taken', '0x4d95c3:taken',
  '0x4d9612:fallthrough', '0x4d9612:taken']
no unvaried-input warning
```

The remaining branches are geometric accumulation/threshold paths. The current positions are rewritten
by the `0x0051f924` chain from generated body data, while the reference/anchor positions at +0x88/+0x8c
and +0x98/+0x9c are independent random inputs. Hitting the radius thresholds or the 10000-ms timer needs
those positions to stay correlated; independent random floats almost never do. That is the next
correlation problem for this function, separate from the now-fixed unvaried globals.

## 6. Shared CRT bytes requested for dv029/dv036/dv037/dv040

The repeated 16 bytes at `0x009ee120+4`, `0x00b47c20+4` and `0x00b47c40+8` should not become game
input layouts:

- `0x009ee120` is the CRT TLS index stored from `TlsAlloc` at `0x5dfe9b` and passed back to
  `TlsGetValue`/`TlsSetValue`;
- `0x00b47c20` is the CRT stdio fd-table capacity, initialised to 0x20 at `0x5e42f9` and used as the
  bound in the fd validation routines;
- `0x00b47c40` is the CRT heap handle stored from `HeapCreate` at `0x5e1f25`, and `0x00b47c44` is the
  accompanying heap-type/runtime word; both are passed to the CRT heap implementation.

They are runtime-owned invariants/stub keys, not game-controlled input. Randomizing them either
desynchronizes the oracle's Win32 model or creates states the game cannot produce. The right outcome
is a lead constant/runtime-state ruling (or a dedicated invariant mechanism), not a fuzzed layout.

## 7. `0x00524568` recon for the next batch

The accepted spec already contains a safe first-`idiv` domain for the still-TODO `0x00525752` chain:
`0x006f3b0c` is limited to 0..600000, `0x006f39a8` is exactly 1, `0x006f3c00` exactly 0xff and
`0x006f3ae0` is nonnegative. In that path the divisor is `max([0x006f398c],1) << 9`, so it cannot be
zero and the quotient is far below the signed-overflow boundary.

A 40-case probe of the accepted source still produced 7 timeouts and a 298-byte unvaried warning
(first ranges `0x00644b4c+4`, `0x00644bd0+4`, `0x00644f48+4`, `0x0064ab24+1`, `0x00679b7c+4`,
`0x00679bc8+1`, `0x00679c04+4`, `0x006f30ec+8`, ...). Because the probe did not complete all 40 valid
cases, this is only a lower bound, not the requested full ~823-byte catalogue. The next batch should
run a full verify on an unloaded machine, catalog the callee-read save/mode state, and only then
decide whether more of the `0x00525752` domain needs constraints.

## Validation

Using the main checkout venv (`../opengrandprix4/.venv/Scripts/python.exe`):

- `python -m unittest tests.test_input_layouts -v`: **16/17 pass** on current main; the remaining
  `test_ptr_bias_and_nullable` failure is pre-existing and outside the Lane C file fence. Its test
  helper still declares `alloc(data)` even though the checkpoint heap model now calls
  `alloc(data, heap=...)`; the one-line repair is to accept `heap=False` in the test helper.
- the scratch `verify` runs listed above for `0x00494690`, `0x004ae2c0` (two variants) and
  `0x004d9350` all pass;
- the scratch `verify` runs listed above for `0x004841d0`, `0x0048d8d0`, `0x004545e0`,
  `0x00451370`, `0x004514f0`, `0x00451540` and `0x004595b0` all pass;
- `git diff --check`: pass.

Capture note: current main makes an accepted-source `verify` of `0x004545e0`/`0x004514f0` resolve the
`c1b`/`c1b_2` capture sessions recorded in their verdicts. Those multi-GB sessions are not present in
this worktree, so the Lane C layout check used byte-identical copies of the accepted sources with
`verify --file` for those two addresses (generated-input T1 only, no replay evidence). All other
accepted-source verifies ran directly.

## For the lead

1. Apply and re-verify the exact `GP4_IMPL` strings above for `0x00494690` (including the
   `FUN_00494690` -> `Spray_UpdateCameraEmitter` rename), `0x004ae2c0` and `0x004d9350`; Lane C did
   not edit the accepted sources.
2. Apply the two wheel-queue source-spec substitutions in section 2 and re-verify
   `0x004841d0`/`0x0048d8d0`.
3. If the proofs are accepted, add lead waivers for wheel-queue directions `0x4841f9:taken`,
   `0x484240:taken` and `0x48dc9c:taken`. They are proposals only; this PR does not edit the
   lead-only waiver table.
4. Rule on camera dead coverage: `0x4947d2:taken` plus block `0x494a9e` has the strong sign proof
   in section 3; `0x49490c:taken` should remain open unless a rounding-aware proof is supplied.
5. Rule that the 252 camera bytes and the shared CRT bytes in sections 3 and 6 are runtime/constant
   state rather than missing input layouts; add constant/invariant metadata if there is an approved
   mechanism for it.
6. Decide how to represent the `0x004ae2c0` vertex-buffer/cache correlation. Options are a nested
   pointer-alias/conditional-correlation primitive, or manual acceptance of the two-spec union
   validation documented here.
7. Repair the pre-existing `tests.test_input_layouts` alloc-helper signature outside this Lane C
   PR (or ask lane A/laptop to do it): `alloc(data, heap=False)`.

## Next

1. Full `0x00524568` verify and unvaried-byte catalogue; then model the save/mode state.
2. If the lead confirms the CRT/runtime ruling, mark the shared 16 bytes closed rather than building
   layouts for them.
3. Continue p6 item 6/15 strengthening, starting with the small unvaried-data records
   (`0x00459670`, `0x0045a230`) after the current batch lands.
4. Consider a nested pointer-alias/correlation primitive with lane A; it would also help the
   geometric correlations in `0x004d9350`.

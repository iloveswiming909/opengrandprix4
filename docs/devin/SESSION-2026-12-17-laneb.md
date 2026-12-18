# Devin Session 2026-12-17 (Lane B, first big-lane run)

Session on the main checkout `opengrandprix4` (`desktop/production-5` @ `7b5d49a`). Goal `race`.
23 workers `dv001`-`dv023`, one function each (`--min-size 513 --callees-done --capture-first`,
N=1 COUNT=1 CAP=4), at most 2 in flight, `git status` of the main checkout read after each return.

## Setup deviations (this session only)

- **`gp4-worker` / `gp4-worker-big` profiles do not register mid-session.** Custom subagent profiles
  are enumerated at session start; `.devin/agents/` is not in `desktop/production-5` yet and the
  global dir (`%APPDATA%\devin\agents`, populated this session) was likewise too late. Workers ran on
  `subagent_general` (SWE-2 High: same swe family as the pinned `model: swe`, so the cheap-first tier
  held). **No frontier escalation ran**: `gp4-worker-big`'s `model: opus` is unreachable via
  `subagent_general`, and the pilot's `swe -> gpt` arm has no profile defined at all.
- **The `.devin/hooks.v1.json` fence is absent in the main checkout** (this branch predates the merge);
  `tools/hooks/guard.py` here also has no `--devin` mode, so even a copied hook file would fail open.
  Workers were self-fenced by prompt instead; every post-run `git status` was clean (only the
  `work accept`-written `src/gp4/**` files listed below).

## Lane B

| Worker | Function | Result | Attempts |
|---|---|---|---|
| dv001 | 0x0045ad10 | accepted | 1 |
| dv002 | 0x005aa930 | deferred | 4 |
| dv003 | 0x0050dd18 | accepted | 1 |
| dv004 | 0x0046e290 | accepted | 1 |
| dv005 | 0x00467b50 | deferred | 1 |
| dv006 | 0x004ad3e0 | accepted | 1 |
| dv007 | 0x005aa660 | accepted | 4 |
| dv008 | 0x004d9710 | accepted | 1 |
| dv009 | 0x004a7f40 | deferred | 4 |
| dv010 | 0x0047c940 | accepted | 4 |
| dv011 | 0x00514ab5 | accepted | 2 |
| dv012 | 0x0047bd90 | **accepted** (`--addr` retry of c08's turn-cap defer, swe + the noinline-trampoline hint, 1 new attempt) | +1 |
| dv013 | 0x004b2e60 | accepted | 4 |
| dv014 | 0x004f9f00 | accepted | 4 |
| dv015 | 0x00535d14 | accepted-runtime | 3 |
| dv016 | 0x004c9060 | accepted | 2 |
| dv017 | 0x00536096 | accepted | 1 |
| dv018 | 0x004515f0 | deferred | 4 |
| dv019 | 0x00463160 | deferred | 4 |
| dv020 | 0x004a61a0 | deferred | 0 (all probes faulted the original; no counted try) |
| dv021 | 0x004dfaf0 | accepted | 2 |
| dv022 | 0x0045b920 | accepted | 2 |
| dv023 | 0x00492e20 | accepted | 1 |

**17 accepts (16 accepted + 1 accepted-runtime) / 23 workers = 74%**, incl. `0x0047bd90` which a
Claude big-lane worker had deferred at turn cap. Cheap-first verdict so far: the swe first pass pays
for itself; whether a frontier retry beats a second swe pass is unmeasured (no frontier ran).

Cost per accept (D6): not meterable inside the session — 23 swe-class worker sessions, ~20-60 min
wall each, 17 accepts. For comparison: wave i's Opus big lane cost 436K priced/accept for 8/10.

## For the lead

- **Deferred, wants a frontier retry or a ruling** (cap-4 deferrals; `--addr` claims allowed):
  `0x005aa930` (edx on `Flag56!=1` path is a caller-frame stack pointer left by callee `0x005a93c0`;
  asks: run recon at entry-esp or normalise stack-address-valued compared registers; v4.cpp otherwise
  matches), `0x004a7f40` (arg-slot int stores on the region-match path; cand.cpp has *untested*
  noinline routing — one more try may just pass; also maybe a harness observability ruling).
- **Deferred, wants a model/gate fix (not a model retry):**
  `0x00467b50` (coverage waiver: 7 blocks are `index>=count` null-deref paths that fault the
  original), `0x004515f0` (emu 300s wall: pixel loops cost ~4 `call_regs 0x5daabc`/pixel; bound
  texture dims or raise `wall` — same class as f10's `0x51b814`), `0x00463160` (`GetDeviceCaps`
  leaves a `D3DCAPS8` field unwritten that `0x0055f4b6` forwards as `CheckDeviceFormat` Usage; v4
  should pass once modelled — or zero uninit stack under callee frames), `0x004a61a0` (`LockRect`
  `pBits` never mapped writable — all generated cases fault the original).
- **Frontier-pending bigs (not mine, noted while sweeping):** `0x005d13e0` (lead turn cap, wave i),
  `0x00446620` (i10: liveness is in fact correct — lane A session-1 note; needs regs + a dependent
  layout `planes/boxMin non-null when boxMax is`). `0x005aa930`-class ask also covers `0x00446620`'s
  register contract. A `gpt`-family profile (`gp4-worker-big-gpt`?) is needed before the pilot's
  second arm can run; likewise start the next lane B session *after* `.devin/agents` exists in the
  checkout (or globally) so the real profiles register.
- **Idioms worth folding into `prompts/modules/` (all gate-verified this session):**
  - *Caller-owned stack writes*: move the body into a `static __declspec(noinline)` helper taking
    `&param` pointers; `FUN_` becomes a trampoline. Third and fourth confirmations
    (`0x0047c940`, `0x0047bd90`, variant `0x004b2e60`); direct `*(&param)` stores alone did NOT pass.
  - *x87*: `fcom` status-word mask is `0x500` (C0|C2), not `5`; `fst` (not `fstp`) leaves the ext
    value in st0 → asymmetric products (`d_ext * d_f32`) — invisible in Ghidra (`0x005aa660`).
  - *COM*: `; comfail=off` when the original ignores `Lock`'s HRESULT (`0x0045b920`, fixes ~1/8
    seeded invalids); `com=IDirect3DTexture8` child-slot model already works (`0x004515f0` drive).
  - *Specs*: `ptr[N]` not `nptr` where the original derefs unconditionally; `f32{=v}` sets need `=`;
    pin nested pointer elements so an equality-compared callee return lands in a small set.
- **Strengthen requests (accepted but weak passes):** layouts for `0x0046e290` (skydome colour/blend
  globals `0xa49770+`), `0x00514ab5` (51 unvaried bytes incl. `0x0066d814+`), `0x0047bd90` (240 B
  tables `0x006433f4`/`0x009e85a8`/`0x009e8668+228`/`0x009e8754`), `0x004c9060` (aliased `pos` into a
  generated element buffer; empty-vector/alloc-fail edges), `0x00535d14` (fake-file seeds whose
  trailer checksums verify; waiver for dead `0x535fcf`/`0x535fe1`), `0x00536096` (~4 KB pool data).
- **Provisional names proposed** (ledger review batch): `Slot_ResetTransform` 0x45ad10,
  `SoundVoice_SetPosition3D` 0x5aa930(deferred), `SkyDome_WriteVertex` 0x46e290,
  `Track_AssignObjectClassFlags` 0x4ad3e0 (debug strings), `CarGfx_RefreshSlotVectors` 0x4d9710,
  `Sprite_EmitQuad` 0x47bd90, `Feature_ResolveIndex` 0x4b2e60, `RenderObject_FreeAll` 0x4f9f00,
  `FileRecord_Load` 0x535d14, `FileRecord_Save` 0x536096,
  `CGP4Manager__TextureColourModulate` 0x4515f0 (strings, deferred), `R2_QueueTexturedQuad`
  0x4a7f40 (deferred), `Rend_UploadPalettedTile` 0x4a61a0 (deferred), `VectorRec12_InsertN`
  0x4c9060, `RenderResource_ReleaseTables` 0x4dfaf0, `RenderQuad_WriteSpriteVertices` 0x45b920,
  `Display_PumpCarEvents` 0x514ab5.
- **`work show` packet note (dv012):** an `--addr` claim on a `deferred` row shows prior attempts —
  good; a `; retry-hint=` style field would let the lead pass patterns like the noinline wrap
  without a worker reading sibling scratch dirs.

## Next

- Re-run cap-4 deferrals on `gp4-worker-big` once the profile registers (session start after the
  merge, or a `gpt`/`opus` custom profile present at launch).
- Continue the big lane: 48 functions still claim-ready in goal `race` after this session.
- If a second swe pass on `0x004a7f40`/`0x005aa930` is wanted before frontier spend, their cands are
  one fix away (`build/scratch/004a7f40/cand.cpp`, `005aa930/cand.cpp` = v4).

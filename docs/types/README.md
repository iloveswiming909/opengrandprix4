# Proposed shared types (laptop, C3)

These are drafts. Nothing here is compiled on the laptop. The desktop's first compile of each
header proves its layout (every named field has a `static_assert(offsetof(...))`, plus a `sizeof`
assert). Until then, `tools/laptop_check_layout.py` recomputes every offset from the field types and
`pad_` sizes and checks them against the comments and asserts.

| Type | Header | Size | Confirmed | Probable | Partial | Declared | Provisional | GP4PP placeholders left as padding | Accepted functions that would switch | Open conflicts |
|---|---|---|---|---|---|---|---|---|---|---|
| `CarDynamicData` | `include/gp4/types/proposed/CarDynamicData.h` | 0x41c (stride confirmed) | 297 | 15 | 9 | 2 | 10 | 18 fields | 679 (e.g. 0x00402db6, 0x004035c3, 0x00408359, 0x00444419) | 0 straddles, 7 multi-field accesses, 10 width conflicts, 602 narrower reads |
| `TrackSector` | `include/gp4/types/proposed/TrackSector.h` | 0x160 (stride confirmed) | 65 | 11 | 2 | 7 | 24 | 85 fields | 124 (e.g. 0x00402db6, 0x00405e6e, 0x00405efa, 0x004094e3) | 0 straddles, 3 multi-field accesses, 4 width conflicts, 41 narrower reads |
| `Rec300_006380d8` (session 15; struct name `WheelState` proposed, low) | `include/gp4/types/proposed/Rec300_006380d8.h` | 0x300 x 4 (stride and next global 0x00638cd8) | 95 | 0 | 0 | 5 | 0 | - (no community source) | 51 files (37 global, 11 traced, 5 proved alias; e.g. 0x0041062a, 0x0041c31e, 0x0041f805) | none: 0 width conflicts, 0 overlaps |

**Data sources (owner rule 2026-12-09 (3)).** Function states in this file, in the class headers and in
`docs/names/`: state per progress/ledger.txt (through `tools/laptop_freshness.py`). Starts and extents:
`progress/functions.tsv` (session 13; the same tool). Call edges, allocation sites, vtable slots and
globals: frozen ledger, 2026-12-08; the tracer re-attributes frozen edges to the functions that hold
the call sites today and finds callers of starts the frozen copy lacks in GP4.exe. How far the two
have drifted: `docs/laptop/freshness.md`. Session 13 moved CarDynamicData +0x0c8 and +0x250 from
confirmed to probable (4 bases lost their trace: `docs/types/audit.md` section 4).

R5 classes (hand-written from `tools/laptop_class_scan.py`; `tools/laptop_class_status.py` re-derives
their status words. A field is "confirmed" when an accepted method tied to the class (vtable slot,
constructor, ecx = static instance) uses it with that width; a declaration alone makes it "declared".
Rulings of 2026-12-09: a `GP4_GLOBAL` at static instance + k is tied only if k is below the instance's
size evidence, the next global the original references (FontManager 0x10, ResourceCache 0x218; the
ResourceCache scan used to pick up +0x25c and +0x674, which belong to other objects). A nested type's
field (FontNode, ResourceRecord) is confirmed only with its chain shown: a tied method that loads the
base from a confirmed parent field (`chain: <method> loads Parent.field`); otherwise probable at most):

| Class | Header | Size (evidence) | Ties | Fields c/p/decl/prov | Methods (accepted / all) |
|---|---|---|---|---|---|
| `SlotTable` | `SlotTable.h` | 0x10 (`push 0x10; call 0x446a40` before derived ctors) | vtable 0x005f9a10, ctor 0x005a7ab0 | 5/0/0/0 | 10 / 12 slots + ctor, dtor |
| `VoiceSlotTable` | `VoiceSlotTable.h` | 0x10 (same allocations) | vtable 0x005f9c4c, ctor 0x005ac700; name probable | 1/0/0/0 (base) | slot 11 overrides; 0x005ac740 is a thunk |
| `FontManager` + `FontNode` + `FontListEntry` | `FontManager.h` | 0x10 (ctor zeroes 4 dwords; next global 0x00b2ec38); node 0x21518; list entry unknown (at least 0x8c) | instance 0x00b2ec28; "Fonts\\", ".gpf" | 6/0/0/2 | 3 / 6 |
| `CAAudioDriverDX8EAX` (3 classes, 1 object) | `CAAudioDriverDX8EAX.h` | 0x290 (`push 0x290` before ctor 0x005ac7a0 in 0x004d5140) | vtables 0x005f9a40 → 0x005f9eb8 → 0x005f9c80; ctors 0x005a7f80, 0x005b2b70, 0x005ac7a0; name from the string "CAAudioDriverDX8EAX::GetEAXAvailablity" (bases unnamed) | 26/0/3/5 + 1 partial | 90 / 105 slots accepted |
| `ResourceCache` + `ResourceRecord` | `ResourceCache.h` | 0x218 (getters' `ptr[0x218]`; next global 0x00b2e7c8); record 0x2c | instance 0x00b2e5b0; name provisional | 8/0/1/0 + 1 partial | 5 / 10 |
| `CGP4Shader` (R2, renderer; base of 18 shader classes) | `CGP4Shader.h` | 0x60 (`HeapAlloc(heap, 0, 0x60)` before the inline base construction in the factory 0x0045e7e0) | vtable 0x005f05f4, ctor 0x0045eeb0 (called by 17 accepted derived ctors + 0x004694d0); name from the string at +0x14 | 10/0/0/0 | 5 / 6 slots + ctor, dtor body and deleting dtor (all accepted) |
| `Class_005f9e28` (R5; file-loaded table in the audio engine) | `Class_005f9e28.h` | 0x34 (`push 0x34` before ctor 0x005ae9c0 in 0x005b2b70; stored at +0x10 of the 0x005f9eb8 object) | vtable 0x005f9e28; ctor 0x005ae9c0, dtor body 0x005aec30, deleting dtor 0x005aec10 | 12/0/1/1 (+ Row/Lists member structs 6/0/1/0) | 3 / 19 slots + ctor, dtor |
| `SampleBank` (R5; the loaded "samb" voice table) | `SampleBank.h` | 0x10 (`push 0x10; call 0x446a40` before ctor 0x005b1a10 in the load 0x005b0f10) | vtable 0x005f9e88; ctor 0x005b1a10, dtor body 0x005b1ad0; name medium (the file's own "Sample Bank" title 0x009ed56c) | 4/0/0/0 | 3 / 1 slot + ctor, dtor + 3 helpers |
| `Class_005f9e74` (R5; the HIAS/"samb" file codec) | `Class_005f9e74.h` | 0x8 (stack local in GPAudio's slot 1 0x004d77e0) | vtable 0x005f9e74; ctor 0x005b0ed0, dtor body 0x005b0f00, deleting dtor 0x005b0ee0; name low | 2/0/0/0 | 3 / 2 slots + ctor, dtor + load/save |
| `Class_005f9c08` (R5; the "voice" — a SampleBank entry) | `Class_005f9c08.h` | 0xb0 (`push 0xb0` before ctor 0x005aa160 in 0x004d5540, the bank load and 0x004d2150) | vtables 0x005f9c08 (+0) / 0x005f9c00 (+0xc secondary); ctors 0x005ac6b0→0x005ab660→0x005aa160; name low (voice_005aaf70) | 45/0/2/1 | 3 / 1+2 slots + ctors, dtor |

Findings on the way. `docs/t3/vtables.json` merges neighbouring vtables: its "0x005f9a04"
entry runs on through 0x005f9a10 and later tables. `laptop_class_scan.py` stops a table at the next
address that code refers to. Both static instances are set up by thunks whose accepted comments
say "atexit destructor": 0x005b5350 and 0x005b4f60 run the field-clearing constructors, so they
are the static initializers. The real atexit destructors are 0x005b5370 and 0x005b4f80.

The owner's rulings of 2026-12-08 (0x58 rename, widened straddles, pitFlags, the evidence rule)
are in `rulings.json` and the generator applies them. Before the rulings the counts were 206/11/69
and 36/2/44: the evidence rule moved 26 + 8 fields from confirmed to probable. Widening absorbed 17
single-byte GP4PP placeholders, so the CarDynamicData field count changed too.

**Evidence fix (2026-12-09).** `laptop_field_usage.py` now resolves uses of per-file struct members
(`p->m`, `p.m`, `&p->m`, and `reinterpret_cast<S*>(x)->m`) to the member's offset (kind `member`,
7,728 rows in 1,361 files) and reads per-file structs of any name, not only `Unknown_*`. A use
counts as an access; a declaration (kind `decl`) does not. The tracer also follows member uses
of car/sector structs, so it now covers 212 car bases (147 traced) and 32 sector bases (14 traced).
Before the fix CarDynamicData was 187/26/4/-/69 and TrackSector 27/8/2/-/44
(confirmed/probable/partial/declared/provisional). Owner rulings of 2026-12-09: 0x09c
`pitLaneState` is `uint16_t` (probable: 0x0043e26c's base is untraced); 0x258 and 0x29c stay as
the evidence makes them (probable).

The full numbers and samples are in `summary.json`. The conflicts are in `conflicts.md`: a
generated table per type, plus hand-checked notes ("Settled by the owner" and "Still open").

## Status words

- **confirmed**: accepted code accesses the offset with the field's width, through a base whose
  origin is traced: the car array 0x0066fef0, the car pointer 0x00679d30, car+0x1c or +0x1b8,
  the sector pointer globals 0x00866ec0..0x00866f08, or a register that a caller loads from one
  of these (`traced-bases.tsv`, by `tools/laptop_trace_bases.py`). The function addresses are
  listed, with r/w/rw/a.
- **probable**: accessed with the field's width, but only through bases that the accepting worker
  named `car`/`seg`/`segment`, with the origin not traced.
- **partial**: accepted code reaches only part of the field (a narrower or interior access).
  It is listed in `conflicts.md`.
- **declared** (2026-12-09): a per-file struct in accepted code declares a member at this offset,
  but no accepted code uses it. A declaration is not a use, so it can never make a field confirmed
  or probable; `laptop_check_layout.py` rejects `confirmed` evidence made only of `(decl)` entries.
- **provisional**: named by a community source (GP4PP) and not yet seen in accepted code.
- GP4PP placeholders (`field_0x...`) that no accepted code touches are left as `pad_<off>`. Their
  types are not guessed. A placeholder read with an exact width becomes `unk_<off>` (confirmed).
- **Layout-only ties are not evidence** (owner ruling 2026-12-09 (2)). A per-file struct whose
  offsets and widths happen to match a proposed header, with no traced base and no class tie
  (vtable, constructor, `this` origin), never counts towards any status. `tools/laptop_audit.py`
  matches a cluster to a header only through a traced base or a class tie; layout-only matches
  are counted separately and listed as **possible adopters** only (`docs/types/audit.md`).

## Sources and credit

- GP4PP (github.com/Oggo87/GP4PP, MIT), `Utils/CarDynamicData.h`, at commit a8ef59f, cloned
  outside the repo at `~/ref/GP4PP`. CarDynamicData and TrackSector derive from original work by
  René 'SDI' Smit, with contributions by Paulo 'Prblanco' Blanco and modifications by Diego 'Öggo'
  Noriega. Each header carries this credit.
- The track documents were checked but give no in-memory offsets. See `track-sources.md`.

## Tools (all read-only)

| Tool | Output |
|---|---|
| `tools/laptop_field_usage.py --groups` | `build/types/field-usage.tsv` (gitignored; 38,901 rows over 6,208 accepted files) and the committed `field-usage-groups.tsv`; `docs/t3/vtables.json` (cached vtable scan) |
| `tools/laptop_trace_bases.py` | `traced-bases.tsv` (session 23: every R1 per-file member base too, as a car and as a sector; the ring 0x008943a0 and the pointer 0x00891500 are sector origins): for each register-passed `car`/`seg`/`segment` base, the caller chain that loads it from a traced origin, or where the walk stopped (CarDynamicData: 85 of 119 traced; sectors: 8 of 19). It reads GP4.exe and the frozen ledger copy (call edges, extents) read-only. |
| `tools/laptop_gen_gp4pp_type.py` | a header from a GP4PP struct plus the evidence; rewrites its own section of `conflicts.md` and `summary.json` |
| `tools/laptop_check_layout.py` | offset, pad, assert and status check for every proposed header |
| `tools/laptop_class_status.py` | re-derives the status words of the hand-written R5 class headers from `build/types/classes/*.json` (rerun `laptop_class_scan.py` first) |

Regenerate (the commands used for the current headers; the first one rebuilds the gitignored
`build/types/field-usage.tsv` that the others read):

    python tools/laptop_field_usage.py --groups
    python tools/laptop_trace_bases.py
    python tools/laptop_gen_gp4pp_type.py CarDynamicData --stride 0x41c --group g:0x0066fef0 \
      --group name:R1:car --group name:R3:car --group g:0x00679d30 \
      --struct-re 'Unknown_0066fef0|_Car$' --forward TrackSector --traced-kind car \
      --stride-evidence '0x00408359 and 0x00445267 step the 0x0066fef0 array by 0x41c'
    python tools/laptop_gen_gp4pp_type.py TrackSector --stride 0x160 \
      --group g:0x00866ec0 --group g:0x00866ecc --group g:0x00866ed0 --group g:0x00866ed4 \
      --group g:0x00866ef0 --group g:0x00866ef8 --group g:0x00866f00 --group g:0x00866f04 \
      --group g:0x00866f08 --group name:R1:seg --group name:R1:segment \
      --group g:0x008943a0 --group g:0x00891500 --traced-kind sector \
      --origin-re "$(python -c 'import sys;sys.path.insert(0,"tools");import laptop_adoption as a;print(a.TRACK_ORIGIN)')" \
      --struct-re 'Segment|Sector|Unknown_008943a0' \
      --stride-evidence 'accepted code steps records by 0x160 (e.g. GP4_GLOBAL(uint32_t,0x00866ef8)-0x160); 0x00554531 bounds the ring 0x008943a0..0x00922060 (1,650 records)'
    python tools/laptop_class_status.py   # after laptop_class_scan.py for each class
    python tools/laptop_rec300.py            # session 15: rec300 trace + evidence (~100 s)
    python tools/laptop_rec300.py --header   # Rec300_006380d8.h
    python tools/laptop_adoption.py Rec300_006380d8
    for f in CarDynamicData TrackSector CGP4Shader class29 class31 R5 screen_objects audio_transfer audio_engine; do
      python tools/laptop_adoption.py $f; done   # session 20: every class family
    python tools/laptop_audit.py
    python tools/laptop_check_layout.py

## The car tie (session 10)

The R1 bases the workers named by role (`record`, `rec`, `body`, `self`, `other`, `source`,
`subject`, `object`, `first`/`second`, `esi`/`edi`/`ebx` and similar, listed in `CAR_CANDIDATES` in
`tools/laptop_trace_bases.py`) are now traced as car candidates. A name alone is no evidence. A base
counts only when one caller provably passes a car:
- the car array (`add esi, 0x66fef0` after `imul` by the stride, or `lea`/`mov` into the array);
- the car pointer 0x00679d30;
- or, new, a pointer returned by a **car accessor**: a direct callee one of whose `ret`s leaves a traced
  car in `eax` (found twice).

`laptop_gen_gp4pp_type.py --traced-kind car` takes those traced rows into CarDynamicData whatever
the base's name. Untraced role-named rows never count, not even as probable.

The tracer now covers 681 bases, up from 244: car 354 traced and 295 untraced (was 147 / 65).
Of the 437 new car candidates, 206 are traced.

| CarDynamicData | confirmed | probable | partial | declared | provisional | pad | functions | straddles | narrower |
|---|---|---|---|---|---|---|---|---|---|
| before (session 9, regenerated identically) | 212 | 45 | 8 | 10 | 31 | 67 | 266 | 11 | 300 |
| after | 255 | 32 | 14 | 5 | 18 | 49 | 454 | 21 | 417 |

What "tied" counts, before and after:
- **Files with traced car evidence** in the header: 379, was 189. Files with any car evidence: 452,
  was 264.
- **Audit ties** (`docs/types/audit.md`, a per-file *struct* tied to the header): 50 structs, was 48.
  The cluster itself stays at 34 tied files (it now has 121 files, down from 179, after the class
  headers re-split the clustering). 276 of the 342 traced car functions declare no per-file struct:
  they use raw `GP4_FIELD(..., record, off)`. So they feed the header's evidence but cannot raise a
  struct-tie count.

New conflicts: 10 new straddles, from 0x00425bed, 0x004350f1 and 0x0041062a (`conflicts.md`,
"Still open").

## The straddle rule (session 11, owner answer 2026-12-10)

Widen a field when the narrower layout is only a GP4PP placeholder, or when no other accepted code
uses those offsets at the narrower width; otherwise the wide access is a **multi-field access**
(noted in the field comment and listed as kind `multi-field` in `conflicts.md`; the layout stays).
`rulings.json` carries it as `retype` and the new `multi_field` key, which
`tools/laptop_gen_gp4pp_type.py` applies. The per-row decisions are in `conflicts.md`.

- **Widened, 9 fields:** CarDynamicData 0x1a8, 0x1f8 (initialiser: its only write stores 0), 0x248,
  0x2a4, 0x2bc, 0x2c0, 0x2c4, 0x2c8; TrackSector 0x15c.
- **Multi-field, 5:** CarDynamicData 0x70, 0x11c, 0x11e; TrackSector 0x0, 0x4.
- **Misread, 1:** CarDynamicData 0x0 (0x0043190d) was `car->Unknown00[0xe5]`, a byte read at +0xe5.
  `tools/laptop_field_usage.py` now resolves a constant index into a per-file array member to that
  element's offset and type (162 distinct usage rows changed; no class header status moved).
- **Open: 0.**

| status | CarDynamicData before | after | TrackSector before | after |
|---|---|---|---|---|
| confirmed | 255 | 263 | 35 | 35 |
| probable | 32 | 32 | 11 | 12 |
| partial | 14 | 6 | 4 | 3 |
| declared | 5 | 5 | 6 | 6 |
| provisional | 18 | 18 | 32 | 32 |
| pad (placeholders) | 49 | 27 | 108 | 107 |
| straddles / multi-field / narrower | 21 / 0 / 417 | 0 / 3 / 425 | 5 / 0 / 38 | 0 / 3 / 38 |

## Audit clusters checked (session 7, 2026-12-09)

The top three clusters with no shared type in `docs/types/audit.md` (by file count), each checked
for one traced base or class tie and agreeing offsets and widths before any header was written:

- **Cluster 2 (18 files, R2): one type, `CGP4Shader.h`.** All 18 are shader constructors: the base
  0x0045eeb0 and 17 derived constructors that call it first, then store their own vtable and a
  class-name string at +0x14 (checked against GP4.exe: `CGP4AdvancedCarShader` .. `CGP4WorldShader`).
  The header covers the base (0x60 bytes); the derived classes add fields from +0x60 with
  different meanings and sizes (0x60 to 0x70, 0xc4 for the todo `CGP4WheelShader`), so no derived
  layout is proposed yet. Names: `docs/names/proposed-classes.tsv` (22 rows).
- **Cluster 1 (18 files, R1/R3, `Rec20`, `MenuItem`): not one type.** The same offsets have
  different widths (+0x0 is 2 bytes in 0x0040435d and 0x004382d4 and 4 bytes in the R3 files;
  +0x10 is 1 byte in 0x00428bea and 0x0045a070 and 2 in `Rec20`), and no member has a traced base
  or class tie. It chains together at least four groups: int16 rectangle/point arrays in R1
  (0x0040435d, 0x00405e19, 0x0040e643, 0x0040e6da, 0x00431efb, 0x004382d4, 0x00524fa4,
  0x0055ae63); the `Rec20` pair 0x0051c058/0x0051c292; the menu items 0x0053d7c5, 0x0053d81f and
  0x0053dd5f (+0x0:4 +0x6:2 +0x1e:1 +0x1f:1); and the UI nodes 0x0054eb99, 0x0054ee4f and
  0x0054fee0 (a dword, then four int16s at +0x4..+0xa). Each group needs its own tie (an
  allocation, a constructor or a shared caller) before a header.
- **Cluster 3 (16 files, R1/R5, `Block`): not one type.** The bases differ: a car body in ebx
  (0x00416c72, R1), the global block at 0x00609860 (0x00425321, R1) and several unrelated R5
  objects; widths disagree (+0x8 is 1 byte in 0x005b1f80, 0x005c3a60 and 0x005d1da0 and 4 bytes
  elsewhere; +0xc is 1 byte in 0x005cafc0). The tightest subgroup is 0x005cae50 .. 0x005cbb60 (8 adjacent files,
  +0x18/+0x1c/+0x20 dwords, member names like `Capacity18`, `Max1c`, `Buffer24`, `Entries28`: a
  growable array). Three of them mention vtable 0x005fa2f8, but they are not its methods
  (`laptop_class_scan.py V0x005fa2f8`: a 31-slot class of size 0x3dc, fields at +0x3c4/+0x3c8), so
  that gives no tie. It is a candidate for a later header once a constructor or allocation ties it.

## Derived shader classes (session 8, 2026-12-09)

Owner answer of 2026-12-09 (3): a derived shader header needs a size (the factory allocation or the
constructor) **and** at least one accepted method, other than the constructor, that uses the extra
fields. Session 8 read "method" here as excluding the constructor, since the constructor alone is
the size source; the owner's answer of 2026-12-09 (4) counts it (below). Evidence: `tools/laptop_class_scan.py <Class> --vtable <vt>` for each class
(`build/types/classes/`). States: per progress/ledger.txt @ c4c3b27. Sizes: disassembly of the factory
0x0045e7e0 (todo), frozen ledger, 2026-12-08.

| class | constructor (state) | size evidence | extra offsets used (offset: function:width; * = constructor) | accepted non-constructor user | header |
|---|---|---|---|---|---|
| `CGP4AdvancedCarShader` | 0x00446a80 (accepted) | 0x6c: `push 0x6c` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x00446a80*:1; +0x61: 0x00446a80*:1; +0x64: 0x00446a80*:4; +0x68: 0x00446a80*:4 | none | `CGP4AdvancedCarShader.h` (constructor) |
| `CGP4CarShader` | 0x00448090 (accepted) | 0x68: `push 0x68` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x00448090*:1; +0x61: 0x00448090*:1; +0x64: 0x00448090*:4 | none | `CGP4CarShader.h` (constructor) |
| `CGP4CarShadowShader` | 0x00448fd0 (accepted) | 0x64: `push 0x64` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x00448fd0*:4, 0x00449050:4 | 0x00449050 | `CGP4CarShadowShader.h` |
| `CGP4CockpitShader` | 0x00449380 (accepted) | 0x64: `push 0x64` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x00449380*:1 | none | `CGP4CockpitShader.h` (constructor) |
| `CGP4HeatShader` | 0x0044e0a0 (accepted) | 0x64: `push 0x64` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x0044e0a0*:4 | none | `CGP4HeatShader.h` (constructor) |
| `CGP4LightMapShader` | 0x0044e750 (accepted) | 0x64: `push 0x64` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x0044e750*:1 | none | `CGP4LightMapShader.h` (constructor) |
| `CGP4MultiTextureShader` | 0x0045a6e0 (accepted) | 0x60: `push 0x60` before the HeapAlloc in 0x0045e7e0 | none (only base fields) | none | no |
| `CGP4NullShader` | 0x0045ac90 (accepted) | 0x60: `push 0x60` before the HeapAlloc in 0x0045e7e0 | none (only base fields) | none | no |
| `CGP4ReflectionShader` | 0x0045d930 (accepted) | 0x68: `push 0x68` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x0045d930*:1; +0x64: 0x0045d930*:4 | none | `CGP4ReflectionShader.h` (constructor) |
| `CGP4ShadowShader` | 0x0045fa70 (accepted) | 0x68: `push 0x68` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x0045fa70*:4; +0x64: 0x0045fa70*:4 | none | `CGP4ShadowShader.h` (constructor) |
| `CGP4SingleTextureShader` | 0x00460100 (accepted) | 0x64: `push 0x64` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x00460100*:1 | none | `CGP4SingleTextureShader.h` (constructor) |
| `CGP4SteeringWheelShader` | 0x00460860 (accepted) | 0x64: `push 0x64` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x00460860*:4 | none | `CGP4SteeringWheelShader.h` (constructor) |
| `CGP4TexGenShader` | 0x00460e80 (accepted) | 0x64: `push 0x64` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x00460e80*:4 | none | `CGP4TexGenShader.h` (constructor) |
| `CGP4TrackShader` | 0x00463ae0 (accepted) | 0x70: `push 0x70` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x00463ae0*:4 | none | `CGP4TrackShader.h` (constructor) |
| `CGP4VertexBlendShader` | 0x004688a0 (accepted) | 0x64: `push 0x64` before the HeapAlloc in 0x0045e7e0 | +0x60: 0x004688a0*:1 | none | `CGP4VertexBlendShader.h` (constructor) |
| `CGP4VisorShader` | 0x00468e60 (accepted) | 0x60: `push 0x60` before the HeapAlloc in 0x0045e7e0 | none (only base fields) | none | no |
| `CGP4WorldShader` | 0x0046a610 (accepted) | 0x6c: `push 0x6c` before the HeapAlloc in 0x0045e7e0 | +0x61: 0x0046a610*:1; +0x62: 0x0046a610*:1; +0x68: 0x0046a610*:4 | none | `CGP4WorldShader.h` (constructor) |
| `CGP4WheelShader` | 0x004694d0 (todo) | 0xc4: `push 0xc4` before the HeapAlloc in 0x0045e7e0 | unknown: no accepted code touches it (constructor todo) | none | no |

- **One header: `CGP4CarShadowShader.h`** (`struct CGP4CarShadowShader : CGP4Shader`, size 0x64, 1/1
  confirmed). Slot 1 (0x00449050, accepted) stores -1 at +0x60.
- In the other 13 classes with extra fields, only the constructor touches them; the slot-5 methods
  that probably use them are all `todo` (0x00446b30 .. 0x0046a700).
- **Session 9: 13 more headers** (owner answer 2026-12-09 (4): the derived-header rule counts the
  constructor; a class-tied constructor's write is confirmed evidence, as in every other header).
  `tools/laptop_gen_shader_derived.py` writes them as `struct <Class> : CGP4Shader`, with the size from
  the factory's HeapAlloc and `field_<off>` members (no string and no GP4PP declaration names any of
  them; GP4PP's only shader struct is `CGP4MeshShaderData`, a different object). Status: **22 of 22
  fields confirmed**, each written by the class's accepted constructor. Bytes no accepted code touches are padding:
  for example `CGP4TrackShader` +0x64 .. +0x6f.
  `tools/laptop_class_status.py --check` and `tools/laptop_check_layout.py` pass.
- **No header needed:** `CGP4MultiTextureShader`, `CGP4NullShader` and `CGP4VisorShader` are exactly
  0x60 bytes, the base size, and add no fields. They are `CGP4Shader` with their own vtable
  (0x005f058c, 0x005f05a4, 0x005f0710).
- `CGP4WheelShader` (0xc4) waits: it has no accepted code at all yet (constructor 0x004694d0 todo).
- `tools/laptop_check_layout.py` now accepts `struct X : Base {` (the base's size starts the offsets).

## Superseded layouts

Proposals only; `specs/` is not edited from the laptop.

| specs/layouts file | Replaced by | Note |
|---|---|---|
| `sndeng_005ac7a0.json`, `sound_005f9eb8.json` | `CAAudioDriverDX8EAX.h` | the same 0x290-byte object seen from two classes; the header has 35 named fields, against the specs' 17 and 6 |
| `oc_005b4480.json` | `SlotTable.h` (layout) | the 16-byte sound-system member with vtable 0x005fa094 is a SlotTable subclass; the spec's random +4/+8/+0xc would become count/capacity/values/tags |

No layout file exists yet for the FontManager, ResourceCache or VoiceSlotTable objects. Their
methods use inline `ptr[...]` specs in `GP4_IMPL`.

## The 29-slot family (session 9)

Seven headers, `Class_005fa374.h` (the base) and six `struct Class_<vt> : Class_005fa374`, written by
`tools/laptop_gen_class29.py` from `tools/laptop_class_scan.py V0x<vt> --vtable 0x<vt>`. The class
names are the vtable addresses, because no string names them (AGENTS.md rule 8).

- **The base, 0x005fa374.** Its constructor 0x005cad60 (accepted) zeroes +0x4 .. +0x14, and each
  derived constructor calls it first. Its destructor body 0x005cad80 (accepted) only stores the
  vtable, and every derived destructor chains to it. Every slot a derived table leaves alone holds
  the base's function. The base is never allocated alone: its size, 0x18, is inferred from its
  constructor's last write and from the derived classes' first own field.
- **The factory and the destroyer.** The factory 0x005bcd20 (todo) switches on a type index (0..5)
  and allocates each derived class with `push <size>; call 0x00446a40`. The destroyer 0x005bcc50
  (todo) switches on the same index and calls the six derived destructors, which nothing else
  calls. So there is no deleting-destructor slot.
- **Probable role (behaviour only).** One typed value per class. The base's slots 18-28 return
  false. 0x005fa4d0 formats its three floats with `"%6f"`; 0x005fa62c prints its byte as
  `"TRUE"`/`"FALSE"`. 0x005fa544 and 0x005fa5b8 own a heap buffer that their destructors free.

| class | vtable | size | constructor | destructor | slots overridden | fields | status |
|---|---|---|---|---|---|---|---|
| Class_005fa374 | 0x005fa374 | 0x18 (inferred) | 0x005cad60 accepted | 0x005cad80 accepted | (base) | 7 | 7 confirmed |
| Class_005fa3e8 | 0x005fa3e8 | 0x24 | 0x005cae50 accepted | 0x005cae70 excluded | 15 (1 todo) | 3 int32 | 3 confirmed |
| Class_005fa45c | 0x005fa45c | 0x20 | 0x005cb080 accepted | 0x005cb0a0 excluded | 4 | 2 | 2 confirmed |
| Class_005fa4d0 | 0x005fa4d0 | 0x24 | 0x005cb150 accepted | 0x005cb170 excluded | 15 (2 todo) | 3 float | 3 confirmed |
| Class_005fa544 | 0x005fa544 | 0x28 | 0x005cb440 accepted | 0x005cb460 accepted | 4 | 4 | 4 confirmed |
| Class_005fa5b8 | 0x005fa5b8 | 0x34 | 0x005cb940 accepted | 0x005cb970 accepted | 6 (3 todo) | 7 | 7 confirmed |
| Class_005fa62c | 0x005fa62c | 0x1c | 0x005cbd10 accepted | 0x005cbd30 excluded | 6 | 1 byte | 1 confirmed |

All 27 members (the vptr included) are confirmed: each is used at its width by an
accepted, class-tied method (a slot or the constructor or destructor). The derived headers
qualify under the derived-header rule as amended on 2026-12-09 (4), which counts the constructor;
every derived field is also used by an accepted slot method, except 0x005fa45c +0x1c, 0x005fa544
+0x20 and 0x005fa5b8 +0x18, +0x2c and +0x30, which only the constructor writes. Two slot functions
are shared between classes: 0x005cafc0 and 0x005cb350 (slots 13 and 14 of 0x005fa3e8 and
0x005fa4d0), and 0x005cb660 (slot 9 of 0x005fa3e8, slot 12 of 0x005fa544). Both checks pass.
Names: 16 rows in `docs/names/classes.in.tsv` (7 constructors, 7 destructors, the factory and the
destroyer, all medium).

## The 31-slot family (session 10)

There are twelve 31-slot vtables in `_vtables_split.json`, and they form one family.
- **The base is 0x005fa6b0.** Its constructor is 0x005ce0c0 (todo); its destructor body is 0x005ce1a0
  (accepted), and slot 0 is its deleting destructor 0x005ce180 (accepted).
- **The eleven derived classes.** Each derived constructor calls 0x005ce0c0 first. The factory
  0x005c0540 allocates all eleven through operator new 0x00446a40, which gives their sizes.
- **Shared slots.** Slots 26-30 are shared by 11 of the 12 tables. Several slots hold generic stubs
  that are shared with other vtables (0x005cad90, 0x005cae40, 0x00509ec0, 0x0047de10, 0x0045ef40,
  0x004a60c0), so they tie no field.

**`Class_005fa6b0.h`** is the base, size 0xe0 (inferred: the constructor's last write is +0xdc). Session 12
counts are in "The 31-slot derived headers" below.
- **7 confirmed:** the vptr; the eight dwords at +0x54 (0x005cecc0); the rectangle floats at
  +0x84..+0x90 (the point-in-rectangle test 0x005ce1f0); the four children at +0xd0 (0x005ce1a0,
  0x005ce2f0).
- **1 partial:** +0x74, the destination of 0x005cecc0's 8-dword copy.
- **23 provisional:** written only by the todo constructor (disassembly).

Probable role: a screen element with a rectangle and up to four children. The name is the vtable
address; a behaviour name will go through `docs/names/classes.in.tsv` once
`checkpoint/laptop-names-02` is merged.

| vtable | size (factory 0x005c0540) | constructor | destructor | note |
|---|---|---|---|---|
| 0x005fa6b0 | 0xe0 (base, inferred) | 0x005ce0c0 todo | 0x005ce1a0 accepted | header written |
| 0x005fa138 | 0x5e0 | 0x005bd350 todo | 0x005bd470 todo | also an embedded member type: 0x005fa9d4's constructor calls 0x005bd350, and the destructors of 0x005fa7d4, 0x005fa958 and 0x005fa9d4 call 0x005bd470 |
| 0x005fa228 | 0x3e0 | 0x005c4d50 todo | 0x005c4fb0 todo | |
| 0x005fa2f8 | 0x3dc | 0x005c9060 todo | 0x005c9200 todo | |
| 0x005fa754 | 0x3c4 | 0x005d2130 todo | 0x005d2240 accepted | |
| 0x005fa7d4 | 0x81c | 0x005d27f0 todo | 0x005d2980 todo | embeds 0x005fa138 |
| 0x005fa850 | 0x2c4 | 0x005d40b0 todo | 0x005d4150 accepted | |
| 0x005fa8cc | 0x1dc | 0x005d44f0 todo | 0x005d45d0 accepted | |
| 0x005fa958 | 0x1f54 | 0x005d5800 todo | 0x005d5980 todo | embeds 0x005fa138 (two destructor calls) |
| 0x005fa9d4 | 0x744 | 0x005d7210 todo | 0x005d72d0 todo | embeds 0x005fa138 |
| 0x005faa50 | 0x134 | 0x005d83b0 todo | 0x005d84a0 accepted | |
| 0x005faacc | 0x13c | 0x005d8da0 todo | 0x005d8e30 accepted | |

All eleven derived constructors are todo. Under the derived-header rule, a field is confirmed only
through an accepted, class-tied method, so the derived headers depend on their slot methods; the
scans are in `build/types/classes/V0x<vt>.json`.

`tools/laptop_class_status.py` now reads array suffixes before pointer stars, so `void*[4]` has its
full width. The other headers are unchanged by this fix.

## The 31-slot derived headers (session 12)

`tools/laptop_gen_class31.py` writes the eleven `struct Class_<vt> : Class_005fa6b0` and
`Class_005fa6b0_members.h`; `tools/laptop_class_status.py` derives every status word (its struct regex
now reads `struct X : Base {`, so session 9's derived headers are re-derived too: evidence text only,
no count moved). Sizes from the factory 0x005c0540. Embedded members come from each derived
constructor's `lea ecx, [this + off]; call <ctor>`:
- **0x005fa138 is embedded by type**: in 0x005fa7d4 (+0x1a8), 0x005fa9d4 (+0x120) and five times in
  0x005fa958 (`Class_005fa138 member_160[5]`, stride 0x5e0). **0x005fa8cc** is embedded in 0x005fa2f8 (+0x180).
- Eight opaque member types `Member_<ctor>`, sized by the constructor's last store and the spacing of
  consecutive members: 0x005cd290 0x40 (eleven uses), 0x005bc2e0 0x2c, 0x005c0250 0x14 (no store: spacing),
  0x005ceed0 0x44, 0x005cc800 0x20, 0x005d92b0 0xbc (constructor todo), 0x005d9fe0 0x151, 0x005bb210 0x10.
  Sizes from a last store are lower bounds; the padding after each member keeps the offsets right.
- **The base takes the derived evidence** (a derived object contains the base): +0x10, +0x18 and +0x28
  (new field) confirmed, +0x54 and the rectangle floats gain derived writers. Base: 10 confirmed,
  1 partial, 21 provisional (was 7 / 1 / 23 in 31 members).
- **+0x74 (settled in session 13).** 0x005d8700 (slot of 0x005faa50) writes `Table74[index]`, index
  0..7, over +0x74..+0x93, which overlaps the rectangle floats +0x84..+0x90: a multi-field access with no
  width. +0x74..+0x83 are `uint32_t[4]`, confirmed by 0x005cecc0's aligned block copy.

| class | size | embedded | fields c/d/p |
|---|---|---|---|
| Class_005fa138 | 0x5e0 | Member_005c0250 +0xe0, Member_005ceed0 +0xf4 | 10/0/1 |
| Class_005fa228 | 0x3e0 | 2 x Member_005cd290, 5 x Member_005bc2e0, Member_005cc800 | 7/0/8 |
| Class_005fa2f8 | 0x3dc | 2 x Member_005cd290, Class_005fa8cc +0x180 | 2/0/3 |
| Class_005fa754 | 0x3c4 | Member_005d92b0 +0xe0 | 1/0/0 |
| Class_005fa7d4 | 0x81c | 3 x Member_005cd290, Class_005fa138 +0x1a8 | 1/0/4 |
| Class_005fa850 | 0x2c4 | Member_005d9fe0 +0xe0 | 2/0/0 |
| Class_005fa8cc | 0x1dc | 2 x Member_005cd290 | 13/0/0 |
| Class_005fa958 | 0x1f54 | 2 x Member_005cd290, Class_005fa138[5] +0x160 | 18/0/3 |
| Class_005fa9d4 | 0x744 | Member_005cd290, Class_005fa138 +0x120 | 11/0/1 |
| Class_005faa50 | 0x134 | Member_005bb210 +0xe8 | 11/0/0 |
| Class_005faacc | 0x13c | Member_005cd290 +0xe0 | 7/0/0 |

Total 90 confirmed, 0 declared, 20 provisional (session 13; was 78/4/28). The own fields of 0x005fa8cc
and 0x005fa958 at the two 4-dword block copies (0x005d5280, 0x005d6dd0) are confirmed by them: each element
lies on one dword field (owner answer 2026-12-10 (3)).
Names (`docs/names/classes.in.tsv`, low): `MenuElement` for 0x005fa6b0, `MenuElement_Create` for the
factory and `Menu_Load` for 0x005b5bc0, the only caller of both factories, which opens "Menu.gpm". The
derived classes stay unnamed (no string; their slots reference none). No `ConfigValue` for 0x005fa374:
its factory's only caller is the same menu loader, and nothing reads setup or config keys; session 13 names
it `MenuValue` (owner answer 2026-12-10 (3)).

## Owner answers of 2026-12-10 (3) (session 13)

`rulings.json`: `_variable_index`, `_block_copy` (amended), `_base_derived_evidence`.
- **Variable-index loops over mixed fields are multi-field.** `laptop_field_usage.py` notes `member[expr]`
  uses with a non-constant index as `variable index` (215 rows); the class scan records them as rw
  `var-<rw>`; `laptop_class_status.py` makes such a use multi-field (no width) when its range overlaps an
  offset other accepted code uses at another type (another width, or float vs integer), "initialiser" when
  it stores constants (none yet). Two headers have such uses. **Class_005fa6b0 +0x74**: 0x005d8700's
  Table74[0..7] stores its argument, so it is not an initialiser; partial -> confirmed `uint32_t[4]` from
  the aligned copy. **CAAudioDriverDX8EAX** +0x1a4, +0x1cc, +0x1d0: 0x005a8310/0x005a8330 index the bytes
  at +0x190 with a signed char. That adds notes only; no status changes. CarDynamicData and TrackSector: no
  change (their 47 variable-index rows match header arrays or are already-ruled multi-field accesses).
- **Aligned block copies are evidence** (threshold still 3). Of the 43 element copies (12 runs), the 16 on
  class headers (0x005cecc0 8, 0x005d5280 4, 0x005d6dd0 4) all lie on one field of their width and
  regain evidence: `<addr> (w, aligned copy)`. 21 more are aligned with per-file struct members that no
  proposed header ties to; 6 (0x004251e7, 0x005279d8) have no struct. None straddles or merges fields.
- **Base takes derived evidence only when the base size has its own evidence.** `BASE_SIZE_OWN` in
  `laptop_class_status.py`: Class_005fa6b0 0xe0 (its constructor 0x005ce0c0 stores up to +0xdc..+0xdf,
  disassembly, todo) and Class_005fa374 0x18 (constructor 0x005cad60, accepted, up to +0x14..+0x17). Both
  qualify, so **no field moves**: base +0x10, +0x18, +0x28 stay, marked `via Class_005fa138` /
  `Class_005fa8cc` / `Class_005fa958` / `Class_005faacc`; Class_005fa374 +0x4, +0x8, +0xc gain `via`
  evidence from four of its derived classes (counts unchanged). Other multi-scan headers
  (CAAudioDriverDX8EAX: three vtables, one object) are not base/derived and take no `via`.
- **Names (low):** the 0x005fa374 family is now `MenuValue`, `MenuIntRangeValue`, `MenuIntValue`,
  `MenuFloatRangeValue`, `MenuWideStringValue`, `MenuClampedIntValue`, `MenuBoolValue` (the factory's only
  caller is the Menu.gpm loader). The headers keep their vtable-address names.

| header | before (c/d/p/partial) | after |
|---|---|---|
| Class_005fa6b0 | 10/0/21/1 | 11/0/21/0 |
| Class_005fa8cc | 7/2/4/0 | 13/0/0/0 |
| Class_005fa958 | 12/2/7/0 | 18/0/3/0 |
| all proposed headers | confirmed 482, probable 46, partial 12, declared 19, provisional 113 | 495, 46, 11, 15, 105 |

## Owner answers of 2026-12-10 (4) (session 14)

- **Shared tails, traced per path** (`laptop_trace_bases.py`). The tracer lists every code entry of a
  start from GP4.exe: direct `call`/`jmp`/`jcc` sites, kept only when they decode as that branch in a
  live (non-data) function, and fall-through from the previous instruction of any live decode. A start
  with a jump or fall-through entry is a tail. It is traced only when **every** entry traces through
  its predecessor's own code to an origin, on all paths (`before`/`after`: joins take every
  predecessor, and a loop that never writes the register neither proves nor blocks). A caller that is
  itself a tail is walked the same way from its entry to the call site, and a walk that crosses
  another function's tail start hands over to that start's entries. Evidence:
  `shared tail: N entries traced [...]` (or `tail:` for one entry); a failure names the entry:
  `untraced shared tail <start>: entry <site> (<kind>, in <pred>) untraced (<where the walk stopped>)`.
  Ordinary functions (call entries only) keep the old rule: one proving call site is enough.
- **The 0x0042ff39 tails: no base comes back.** 0x004302e7 has 4 entries (jumps at 0x00430296,
  0x004302a4, 0x004302d5, 0x004302e3) and 0x00430329 has 13, plus fall-through. Two blockers, each
  enough on its own:
  1. **0x0043021c has no code entry.** The jump at 0x00430296 is in both 0x0042ff39's decode and
     0x0043021c's. 0x0043021c starts one byte inside 0x0042ff39's `cmp ax, 0x400` (66 3d 00 04 at
     0x0043021b; decoded from 0x0043021c it reads `cmp eax, 0x47e0400` and swallows the `jle`). No call,
     jump or fall-through reaches it. Its only reference is the dword at 0x0083fe4c in `.data`, which
     looks like a packed pair: the records around it hold 16-bit counters 0x0042, 0x0043, 0x0044, each
     followed by 0x0081d218. So under the rule that entry fails ("no callers"). Request filed:
     `docs/laptop/REQUESTS.md`.
  2. **`call 0x42da35` before the other entries.** 0x004302a4, 0x004302e3 (after the calls at 0x00430298
     and 0x004302d7) and 0x00430329's entry 0x004301dc all follow `call 0x42da35`. `preserves()` cannot
     prove that it leaves esi or ebx alone: 0x42da35 -> 0x0042b17e -> 0x0042b318 exchanges esi and ebx
     (`xchg` at 0x0042b324, 0x0042b378, 0x0042b388, 0x0042b3ab) and copies one into the other (`mov esi, ebx`
     at 0x0042b365), and its callee 0x00431ffb writes ebx. Whether the registers come back unchanged on
     every path needs dataflow through those exchanges, which the tracer doesn't do; nothing here
     shows that they do.
  So 0x0042a1ff, 0x0042a354, 0x0042e6a5 and 0x0042ecbf (car; sector for 0x0042ecbf edi) stay untraced,
  and CarDynamicData +0x0c8 and +0x250 stay probable. Counts are unchanged: car traced 350 / untraced
  299, sector 13 / 19, and no tail anywhere else in the tool's 681 bases is traced by the new rule.
- **Adoption lists have a `kind` column** (raw / member); CarDynamicData and TrackSector also list traced
  member uses now. The counts are in `audit.md` section 4. There are no separate raw-only files.
- **Nested types in adoption** (`apply_chain_rule` in `laptop_adoption.py`, from `laptop_class_status.NESTED`).
  +0x21514 is outside FontManager (size 0x10), so it is not a manager field reached through another base.
  It is `FontNode::next`, with its own row (chain: 0x005b96d0 reads `FontManager.fonts`). +0x88 is the link of
  the `entries` list. It has a chain too, but `FontListEntry` has no header fields, so it stays "no header
  field".
- **Status counts, all headers: unchanged** (confirmed 495, probable 46, partial 11, declared 15,
  provisional 105; CarDynamicData 261/34/6/5/18, TrackSector 35/12/3/6/32). Both checks pass.

## Owner answers of 2026-12-10 (5) (session 15)

- **Known tracer limit: register exchanges.** `laptop_trace_bases.py` does not follow `xchg` or
  register-swap dataflow. A callee that exchanges the traced register with another one (or copies one
  into the other) and may swap it back is treated as clobbering it, because `preserves()` can't prove
  that the register survives. The case that showed it (session 14): the four bases behind the
  0x0042ff39 shared tails 0x004302e7 / 0x00430329 (0x0042a1ff, 0x0042a354, 0x0042e6a5, 0x0042ecbf).
  Three of their entries follow `call 0x42da35`, whose chain 0x0042b17e -> 0x0042b318 exchanges esi and
  ebx (`xchg` at 0x0042b324, 0x0042b378, 0x0042b388, 0x0042b3ab), copies one into the other (`mov esi,
  ebx` at 0x0042b365), and calls 0x00431ffb, which writes ebx. **These four bases stay probable** (and
  CarDynamicData +0x0c8 and +0x250 with them). Revisit only if the desktop absorbs or excludes
  0x0043021c (request filed 2026-12-10), or if more swap cases appear.
- **`FontListEntry` is a nested type** (`FontManager.h`), following FontNode's pattern and listed in
  `laptop_class_status.NESTED` with parent field `FontManager.entries` (0x008). Its link `next` at +0x88
  is confirmed through the chain (0x005b96d0 reads `FontManager.entries`, which is confirmed). +0x84 is
  provisional, from 0x005b96d0's emulator layout only. There is no size evidence (0x90 is only the
  emulator input size), so the struct has no `SIZE` annotation and no `sizeof` assert. FontManager.h
  goes from 5 confirmed / 1 provisional to 6 / 2. **R5 adoption: offsets with no header field 1 -> 0**;
  header fields used / named 33 / 57 -> 34 / 59; files with a mismatch 5 -> 4.
- **Member rows stay** in the CarDynamicData and TrackSector adoption lists, split by the `kind` column
  (noted in `audit.md` section 4).

## The 0x006380d8 array (session 15)

`include/gp4/types/proposed/Rec300_006380d8.h`, generated by `tools/laptop_rec300.py --header` from the
evidence the same tool collects (`python tools/laptop_rec300.py`, about 100 s: trace, scan, evidence).

- **Size 0x300, count 4.** The original steps the array by 0x300 (12 `add ebx, 0x300` in tied
  functions), and 16 accepted files assert a 0x300-byte per-file struct. The next global any function
  refers to is 0x00638cd8 = 0x006380d8 + 4 * 0x300 (28 functions use it on its own); the element starts
  0x006383d8 / 0x006386d8 / 0x006389d8 are referred to directly; accepted loops run k = 0..3
  (0x0041f805, 0x004190d7, 0x004200a7); the largest constant offset is 0xbc8 (element 3, +0x2c8).
- **Ties.** *global*: the group `g:0x006380d8` (GP4_ARRAY or a constant base, constant offsets folded
  modulo 0x300; 25 files). *traced*: kind `rec300` in `docs/types/traced-rec300.tsv`, the tracer's walk
  with one more origin, `mov/lea reg, 0x006380d8 + k*0x300` (element starts only), and `add/sub reg,
  k*0x300` passes. 8 of 1,058 R1 register bases trace (all ebx, e.g. 0x0041e156 through 0x00417f6b from
  0x00417fc5's `mov ebx, 0x6380d8`; 8 files). None of them is also traced as car or sector. *alias*: a
  per-file struct pointer bound in the same function only to the array (0x004178e0, 0x0041f805,
  0x0041c145, 0x004200a7, 0x004190d7; hand-checked in session 15. Session 16 replaced the list with a proof
  from the source, which keeps 4 of the 5: see "Owner answers of 2026-12-10 (6)").
- **Fields: 95 confirmed, 5 declared** (+0x14, +0x1cc, +0x200, +0x204, +0x208, declared by 0x0041fbef,
  0x0041fdd5, 0x0041c228 and never used through a tie). All uses agree on width: 0 conflicts, 0 overlaps.
  Signedness differs at 21 offsets (int32_t / uint32_t); the header takes the type most uses read and
  notes the other. One cross-element use: 0x0041bc3a reads ebx + 0x55c with ebx = element 0, which is
  element 1's +0x25c (the adoption list folds it, `fold_all`).
- **Car index: none.** Scanning every live function for operands in 0x006380d8..0x00638cd7 and for
  `imul ..., 0x300` finds one computed index: 0x0041e069 (`imul edx, edx, 0x300`, then
  `[edx + 0x6383a4]`, element offset +0x2cc), where edx is the global [0x0062789c], checked `< 4`. That
  is a wheel-sized index, not a car index (the car array has 26 records). The two other `imul 0x300`
  (0x00541914, 0x00541949) don't touch this array. The element is not merged with CarDynamicData.
- **Name: `WheelState`, low, proposed, not applied** (no string, no GP4PP entry, no ledger name). The
  evidence is behaviour: four elements; 0x0041062a stores into elements 2/3 at +0x2c4/+0x2c8 when it
  clears the car's GP4PP per-wheel `tyreLoad_0x2EC` wheels 2/3 (+0x2f4/+0x2f8), and into elements 0/1
  with wheels 0/1; 0x004190d7 pairs element i with byte i of car +0x240 (a GP4PP placeholder). The
  header keeps the address name until the owner rules.
- **Adoption** (`docs/types/adoption-Rec300_006380d8.tsv`): 38 files (21 raw / 17 member), 166 accesses
  (69 / 97), 95 offsets, 0 with no header field, 95 of 100 header fields used, 0 mismatches.
- **Not tied** (left out of the evidence): files that refer to the array only to pass it on (`r->ebx =
  0x006380d8u` before an original call: 36 sites), and per-file declarations in files whose uses go
  through an untraced base (0x0041fbef, 0x0041c228, 0x0041c027, 0x0041f613: their declarations count
  only as `declared`).

## Owner answers of 2026-12-10 (6) (session 16)

- **`WheelState` (low).** The struct keeps the name `Rec300_006380d8`. `WheelState` is proposed at `low` in
  `docs/names/classes.in.tsv` (kind `struct`, address 0x006380d8; generated row in `proposed-classes.tsv`),
  with the behaviour evidence: 0x0041062a pairs elements 0-3 with GP4PP's per-wheel `tyreLoad_0x2EC` wheels,
  and 0x004190d7 pairs element i with byte i of car +0x240. The header is renamed only when a string or a
  source naming the array itself gives medium.
- **Alias ties are proved by the tool** (`AliasProver` in `tools/laptop_rec300.py`; the hand `ALIASES` list is
  gone). A per-file struct pointer is a tie only if, in the function that declares it:
  - every assignment is the array's base (`GP4_ARRAY(..., 0x006380d8)`, an element-start constant, a call to a
    file-local function whose every `return` is one) plus a constant element index, or `&p[k]` with k a
    constant 0..3 or a `for` counter bounded to 0..3 that nothing else writes, or another pointer proved
    the same way;
  - every step (`++`, `--`, `+= k`, `-= k`, k constant) moves a pointer to a struct whose size is 0x300
    (`static_assert` or computed from the per-file layout), so it is a whole element;
  - its address is never taken and no other operator writes it;
  - a parameter is proved through every call site in the file; a register copy (`c.ebx`) counts only if
    the `Regs` object is never passed to a call and never copied whole.
  **The check proves 4 of the 5 hand aliases**: 0x004178e0 (`a`, `b`: parameters of `processPair`, bound at
  both call sites to `&rec[0..3]`, rec = `recordBase()` = `GP4_ARRAY`), 0x004190d7 (`wheel` = 0x006380d8,
  `++wheel` over a 0x300-byte struct), 0x0041f805 (`w = &rec[k]`, k = 0..3) and 0x004200a7 (`rec = records`,
  whole-element steps). **0x0041c145 drops out**: its `records` is re-read from `c.ebx` after `c` is passed
  to seven `gp4::call_regs` calls, so a callee could have written ebx (the tie needs a proof that the
  callees preserve ebx, which the source alone does not give). Its five uses become untied; it no
  longer adopts the header.
  - Header: **confirmed 95 -> 94, declared 5 -> 6** (+0x004 is now declared only; +0x258, +0x25c, +0x260,
    +0x264 keep other tied users). Tied files 38 -> 37 (25 global, 8 traced, 4 alias).
  - Adoption: 38 -> 37 files (21 raw / 16 member), 166 -> 161 accesses, 95 -> 94 offsets, 0 without a
    field, 94 / 100 fields used, 0 mismatches.
  - Audit: traced ties 67 -> 66, layout-only matches 27 -> 28 (0x0041c145 is now a possible adopter).
- **Class 0x005f9c08 waits** (cluster #2). Its header is deferred until constructor 0x005aa160 is accepted
  (todo in `progress/ledger.txt` on 2026-12-10) or the five `self` methods are tied. Known now: size 0xb0
  (both allocations, `HeapAlloc(heap, 0, 0xb0)` in 0x004d2150 and the 0xb0 allocation in 0x004d5540);
  vtable 0x005f9c08 has one slot, 0x005aa470 (accepted, the deleting destructor).

## Audit clusters #1-#3 again (session 14, recorded in session 15)

- **#1 (18 files, `Rec20` / `MenuItem`): still split.** These are the same 18 files that session 7 ruled
  not one type (see "Audit clusters checked"). None has gained a traced base or class tie.
- **#2 (9 files, R5 0x005aada0..0x005ab3c0, span 0xa2): widths agree, no tie, no header.** Four files
  (0x005aada0, 0x005aaef0, 0x005aafc0, 0x005ab070) use only +0x0 / +0x4c of *other* objects (voice,
  device, target) and joined through declared layouts. The five `self` methods (0x005aaf70, 0x005ab000,
  0x005ab360, 0x005ab390, 0x005ab3c0) agree: +0x1c pointer, +0x3a / +0x3b u8, +0x54 16-bit, +0x56 / +0x57
  u8. They are non-virtual thiscall methods that pass the object on (`mov ecx, esi`); no vtable,
  constructor, allocation or static instance ties them, and the +0x1c writers 0x005ab4c0 / 0x005ab7b0
  store vtables 0x005f9c0c / 0x005f9c24 at +0, so they construct other classes. Candidate ties: the
  accessor whose return 0x005a7740 passes in ecx, and 0x004d22a0's esi.
- **#2's tie, checked in session 15: a class found, the methods not tied, no header.**
  - *0x004d22a0's esi.* 0x004d22a0 and 0x004d1470 call the methods with ecx = `[esi + 0x6c]`. In
    0x004d0000..0x004d4000, +0x6c is written by 0x004d1310 (a constructor storing vtable 0x005f0ebc, 0),
    0x004d1470 and 0x004d22a0 (0, right after `push 1; call [vtbl + 0]` on the old value: a deleting
    destructor), **0x004d2150** (`HeapAlloc(heap, 0, 0xb0)`, then `call 0x5aa160`, result stored) and
    0x004d3af0 (the result of `call 0x4cd5f0`, not checked).
  - *The class.* 0x005aa160 (todo) calls 0x005ab660, then stores vtable **0x005f9c08** at +0 and
    0x005f9c00 at +0xc, +0x1c from an argument, and clears +0x3a / +0x3b / +0x3c: the cluster's own
    fields. `laptop_class_scan.py C5f9c08 --vtable 0x005f9c08`: one slot (0x005aa470, accepted, the
    deleting destructor), constructors 0x005aa160 (allocation 0xb0 at 0x004d5610 in 0x004d5540) and
    0x005aa490 (todo). Size evidence: 0xb0 (both allocations).
  - *Why no header.* The five `self` methods are not slots of 0x005f9c08 (nor of 0x005f9c00), and no
    tied method calls them with its own `this`. Their ecx comes from `[owner + 0x6c]` (the owner class
    isn't traced for 0x004d22a0 / 0x004d1470, and 0x004d3af0 stores a second object kind there) or from
    the handle lookup 0x005b1b70 (`[[this + 8]]->vtbl[2]` out-parameter, so no constructor shows). To tie
    them: trace 0x004d22a0's and 0x004d1470's `this` to the class that 0x004d2150 also belongs to, and
    rule out 0x004d3af0 (another owner, or another class at +0x6c). The accessor route stops at a
    virtual lookup.
  - *Deferred (owner answer 2026-12-10 (6), session 16):* no header until constructor 0x005aa160 is
    accepted or the five methods are tied. Size 0xb0; vtable 0x005f9c08's one slot is 0x005aa470 (accepted,
    the deleting destructor).
- **#3 (8 files, span 0x258): four bases, not one type.** The global array 0x006380d8 (0x0041ccd0,
  0x0041f1de, 0x0041f28d, 0x0041f2f1), the global 0x00621aa0 (0x00423987), an ebx `body` (0x0041e156)
  and R2 objects (0x004d8a40, 0x004f2d70). The first base is now `Rec300_006380d8.h`, and session 15's
  `rec300` trace ties 0x0041e156's ebx to the same array (via 0x00417f6b from 0x00417fc5), so five of
  the eight files adopt that header. 0x00423987 (0x00621aa0) and the two R2 files stay without a type.

## The 0x005f0850 family (session 17)

The top uncovered game family in `vtable-coverage.md` (R2, three 12-slot vtables). Headers:
`Class_005f0850.h` (the base), `GP4ScreenTextObject.h`, `GP4ScreenPosObject.h`, and
`Class_005f0850_members.h` (the member type `CountedString`). Scans: `laptop_class_scan.py V0x<vt> --vtable 0x<vt>`
for 0x005f0850, 0x005f0884 and 0x005f08b4.

- **The base, 0x005f0850, is abstract.** Slots 0 and 3-5 are the pure-virtual stub 0x005dd3f1 (excluded). Its
  constructor 0x0047dba0 (todo, `ret 0x1c`) is called first by both derived constructors; its destructor body
  0x0047dcd0 (todo) is the vtable's other storer. Neither derived class has a destructor: their slot 0 is the empty
  `ret` 0x005ae990.
- **Size 0xc0 (inferred).** The farthest base field is the float at +0xbc, and both derived constructors store
  their first own field at +0xc0 right after the base constructor. Nothing in the family uses +0x20 .. +0x9f
  (`pad_020[0x80]`).
- **Fields: 5 confirmed, 6 provisional.** The confirmed ones come from the shared slots 6-11 (all accepted):
  +0xb0 u8, +0xb1 u8, +0xb4 u32, +0xb8 float, +0xbc float (slots 8-11 move the point by the constant 0.001 at
  0x005f0880). The provisional ones come from the constructor and destructor (todo, disassembly): the vtable, two
  `CountedString`s (+0x04 and +0xa0), and three argument dwords (+0x14, formatted with "%d" into the +0xa0 text,
  and +0x18 / +0x1c, read by the four draw slots).
- **`CountedString`** (16 bytes, low, behaviour only) is the reference-counted text holder that the accepted
  0x00471df0 releases and clears (count byte at data[-1]; a count of 0 or 0xff frees the block with
  `HeapFree(GetProcessHeap(), 0, ...)`). The layout matches VC6's `std::basic_string`, but no string names it.
  The type sits in a members header that `laptop_class_status.py` does not rewrite, so its members stay provisional.
- **`GP4ScreenTextObject` (0x005f0884, size 0xc4)** and **`GP4ScreenPosObject` (0x005f08b4, size 0xc8).** The class
  names come from the `Class::Method` strings of their Load slots (0x0047e180 and 0x0047e740, each referenced only by
  its own vtable). This follows the CAAudioDriverDX8EAX precedent (`high`). The sizes come from the factory 0x0047edb0
  (`HeapAlloc` 0xc4 at 0x0047effc and 0xc8 at 0x0047f0ec). Own fields are provisional: +0xc0 is a pointer that slots 4/5
  pass as `this` to 0x004778f0 / 0x004778c0 / 0x004779c0, and the Pos class adds +0xc4, an argument of 0x004778c0.
- **The base name is `GP4ScreenObject` (low)**, proposed in `classes.in.tsv` from the two derived names. The header
  keeps the address name, as `Rec300_006380d8.h` keeps its own.
- **`laptop_vtable_coverage.py` reads two more allocation shapes:** `push n; push 0; call [GetProcessHeap]; push eax;
  call [HeapAlloc]` (instructions that do not touch esp may sit between the pushes), and, when another call sits
  between the allocation and the constructor (a by-value string copy through 0x00477bb0), the constructor's
  `mov ecx, R` traced back to an allocation followed by `mov R, eax`. Five vtables gained a size: 0x005f05f0 0x114,
  0x005f0884 0xc4, 0x005f08b4 0xc8, 0x005f0f64 0x274 and 0x005f9e7c 0x10. No other row changed.
- **Coverage:** 42 -> 45 covered, 66 -> 63 uncovered game vtables, 40 -> 39 uncovered game families.

## The 0x005f0cec family (session 17)

`Class_005f0cec.h`, size 0x14, **5 confirmed** (0 provisional). This is a forwarding wrapper: each method runs the
empty routine 0x005ae990, then calls a method of the object at +0x4. Slots 1-3 also keep their argument at +0x8,
+0xc and +0x10. The constructor 0x004caaf0 and the destructor body 0x004cab40 are accepted.

- **The derived 0x005f0d14 adds no field**, so it is covered as a `NEED_NONE` row (like the fieldless shaders). It is
  allocated with 0x14 bytes (`push 0x14; push 0; call esi; mov edi, [HeapAlloc]; push eax; call edi` in 0x00509f00),
  the base already reaches +0x10, and the derived methods touch only +0x0 and +0x4. Its constructor 0x004cac70 (todo)
  creates the object at +0x4 (0x274 bytes, constructor 0x004d87e0, vtable 0x005f0f64 in family 0x005f0f4c), and its
  destructor body 0x004cad20 (accepted) deletes it.
- **Name: `F1AudioDataReceiver` (medium)** for 0x005f0d14. Its only creator 0x00509f00 stores it in 0x00b1d3d8 and
  prints "ERROR - F1 Audio Data Receiver Class not created\n" (0x0066d6d8) when it is null. The base has no name.
  The same creator then builds the "F1 Audio Data Transfer" object (0x17d8 bytes, constructor 0x004cb7d0, vtable
  0x005f0d78, family 0x005f0d3c, the next family on the list) and passes it the receiver.
- **`laptop_vtable_coverage.py`:** the GetProcessHeap/HeapAlloc shape also accepts calls through registers loaded from
  the IAT, with a quiet instruction between the two calls. This gives 31 more vtable rows a size, all of them empty before (107 of the 196 now have one). Where a
  header already proves a size, they agree (CGP4AdvancedCarShader 0x6c, CGP4CarShader 0x68, CGP4CarShadowShader 0x64,
  the fieldless shaders 0x60).
- **Coverage:** 45 -> 47 covered, 63 -> 61 uncovered game vtables, 39 -> 38 uncovered game families.

## Owner answers of 2026-12-10 (7) and (8) (session 18)

- **0x0041c145 stays out.** The tracer's `preserves(g, "ebx")` over the seven `call_regs` targets
  (0x0041bc3a, 0x0041bd56, 0x0041bbef, 0x0041befb twice, 0x0041c027, 0x0041c00c): five pass, two fail.
  0x0041c00c writes `mov ebx, 0x6380d8` itself, and 0x0041bd56 fails through its callee 0x0041bce9, which
  does the same. In both, the only write reloads the array's own base, so `ebx` still holds 0x006380d8
  afterwards. But `preserves()` does not hold, so under the ruling the tie is not restored (Rec300 stays
  94/6 over 37 files). Open question: may a callee whose only write to the register is the same constant
  base count as preserving it?
- **The family rule stands** (primary-base tree; the 1-2 slot and utility roots excluded; a class derived
  from a utility base is its own family, with the utility base named in the header comment).
- **The vtable split is now the desktop's.** `tools/laptop_vtables_split.py` regenerates
  `build/types/classes/_vtables_split.json` with `gp4re.clusters.split_tables` over `docs/t3/vtables.json`,
  with references from the frozen ledger's `func_globals`: **195 tables** (session 4's one-off split had
  196). The one difference: session 4 cut the library table 0x005f1aa8 (27 slots, D3DX region, slot
  functions of kind `lib`) at 0x005f1ae8 into 16 + 11 slots, but no ledger function and no dword in GP4.exe
  references 0x005f1ae8 (the only byte match, at 0x00447371, is inside a `call` displacement). Every other
  table has the same start and slot count. Storers (the functions that store a vtable) are kept from session
  4's scan: `func_globals` also lists functions that only compare or read a vtable, and taking them would
  change the method counts of 8 tables. Coverage re-run: 47 covered, 61 uncovered game (38 families), 87
  library (was 88); the game side is unchanged.
- **Names** (`docs/names/README.md`): (a) a `Class::Method` string in the class's own vtable slot is
  `high`, and a base named only from its derived classes is `low`; (b) a prose error string is `medium`
  (`F1AudioDataReceiver` stands); (c) the binary's own string beats a community name, which changed one
  name (0x0046f850 `CGP4Cockpit::LoadMesh`, with GP4PP's `CockpitLoadMesh` as an alias).
- **`CountedString`** keeps its neutral name (comment in `Class_005f0850_members.h`: the layout matches VC6's
  reference-counted `std::basic_string<char>`; replacing it is a later modernisation decision).
- **Scope**: `docs/LAPTOP-TASKS.md` "Remaining work".

## The 0x005f0d3c family (session 18)

- **`Class_005f0d3c.h`** (abstract base, 0xc; 3 confirmed). The constructor 0x004cad80 (accepted) is called only by
  the derived constructor, and its farthest store (+0x8) is the base's size evidence. Slots 3-11 are the empty
  0x005ae990. Its own slots 12/13 (0x004caf30, 0x004cb050, todo) also fill +0x1578.. and +0x16c4..; under the
  derived-evidence rule those blocks stay in the derived header until the slots are accepted.
- **`F1AudioDataTransfer.h`** (vtable 0x005f0d78, 0x17d8 from `HeapAlloc` in the creator 0x00509f00; 1 confirmed, 1
  declared, 3 provisional, one pad). The receiver pointer at +0x17d4 is confirmed by 11 accepted methods. The
  blocks at +0xc, +0x16c4 and +0x17a4 are only passed by address to the receiver's slots 1-3, so the status tool
  does not count them as uses (declared / provisional); their bounds come from those addresses. Name `medium` from
  the creator's error string "F1 Audio Data Transfer Class not created" (rule (b)).
- Coverage: 47 -> 49 covered vtables, 38 -> 37 uncovered game families.

## The 0x005fa068 family (session 18)

- **`Class_005fa068.h`** (0xc; 3 confirmed, all 13 methods accepted): a forwarding wrapper. Slots 0-4 call slots
  +0x30..+0x40 of the object at +0x4, slots 5-9 the same slots of the object at +0x8. Its size is the `new(0xc)` in
  its only creator 0x005b18c0 (todo, constructor of vtable 0x005f9e7c), which also creates the CAAudioDriverDX8EAX
  at its own +0x4 and stores this wrapper at the driver's +0xc. No name (no string).
- Coverage: 49 -> 50 covered vtables, 37 -> 36 uncovered game families.

## The rest of the 0x005f9a10 family, and the 0x005fa05c family (session 18)

- **0x005fa094** (the third SlotTable vtable) adds no field: its only creator 0x005b4200 allocates it with
  `new(0x10)`, SlotTable's size. It is a `NEED_NONE` row of `SlotTable.h`, like VoiceSlotTable (slot 11 0x005b44a0 is
  its deleting destructor). The 0x005f9a10 family is now fully covered.
- **`Class_005fa05c.h`** (0x10; 1 confirmed, 2 declared, 1 provisional). 0x005b4200 (todo) is its constructor: it
  creates the 0x005fa094 table at +0xc. The derived 0x005f9e7c (HeapAlloc(0x10) in 0x004d8840) adds no field
  (`NEED_NONE`). Its constructor 0x005b18c0 fills +0x4 with a CAAudioDriverDX8EAX and +0x8 with the Class_005fa068
  wrapper, and links the wrapper into the driver's +0xc. So these four headers describe one audio object graph:
  Class_005fa05c -> CAAudioDriverDX8EAX, Class_005fa068, SlotTable.
- **Tool finding (not fixed this session).** `laptop_class_scan.py` takes any field-usage row whose `base_origin`
  starts with `self` as a use of the class. A pointer loaded from a field (`target = self->Target04`, then
  `target->Vtable00`) is therefore credited as a read of the class's own +0x0. The vtable members of
  Class_005fa068 and Class_005fa05c list such reads (their statuses still hold: Class_005fa068's vtable has
  its constructor's writes; Class_005fa05c's has real writes in 0x005b4290 that the scan misses). In the other
  direction, the load itself (`self->Target04`, a read of +0x4) is recorded only as a declaration, which is why
  `driver` and `table` are `declared`. Fixing both changes evidence across all class headers, so it goes first next
  session, followed by a full `laptop_class_status.py` re-run.
- Coverage: 50 -> 53 covered vtables, 36 -> 34 uncovered game families.

## Owner answers of 2026-12-10 (9) (session 19)

- **(a) 0x0041c145 is restored.** A register now counts as preserved across a call if each callee either leaves it
  unchanged or rewrites it only with the identical constant origin (for example `mov ebx, 0x6380d8`).
  - `tools/laptop_trace_bases.py`: `preserves(g, reg, const=C)` also accepts `mov reg, C`.
  - The walk across a call (`across_call`) uses it when every `mov reg, imm` in the callee and its callees has one
    immediate C, and the traced origin before the call is that same immediate on one straight path. The evidence
    then ends `[0x<callee> rewrites <reg> = 0x<C> only, 9a]`.
  - `tools/laptop_rec300.py`'s alias proof accepts a Regs object passed to `gp4::call_regs(<addr>, c)` when every
    assignment of `c.<reg>` is one constant C and every target preserves `<reg>` with `const=C`. It also accepts
    the Regs object's own declaration (`gp4::Regs c = *r;`) before the first assignment of `c.<reg>`.
  - **Rec300: 94/6 over 37 files -> 95/5 over 40 files** (traced 8 -> 10, alias 4 -> 5, global 25; 0 untied
    rows, was 5). 0x0041c145's `records` is an alias again: it is re-read from `c.ebx`, kept across all seven
    `call_regs`, with 0x0041c00c and 0x0041bd56 (through 0x0041bce9) only reloading 0x6380d8. Adoption: 40 files,
    0 mismatches.
  - **Other bases that gain a trace:** two, both Rec300 bases (`traced-rec300.tsv` 8 -> 10): 0x0041bbef `ebx` and
    0x0041befb `ebx`, called from 0x0041c145 after `call 0x41bd56`. **No car or sector base gains one**: in
    `traced-bases.tsv` the same two rows (named as car candidates) now walk past `call 0x41bd56` and stop at
    `mov ebx, 0x6380d8`, which is not a car origin. Car 350 / sector 13 traced, unchanged.

- **(b) A base's own todo slots are not base-size evidence.** The blocks at +0x1578 and +0x16c4 (written by
  Class_005f0d3c's slots 12 and 13, todo) stay in `F1AudioDataTransfer` as provisional. Revisit if slots 12 and 13
  are accepted, or if a base allocation larger than 0xc appears. Nothing changed in the headers.
- **(c) The class-scan `base_origin` fix is applied** (session 18's finding), in three places:
  - `tools/laptop_class_scan.py`: a row counts as the class's own only when its base or its origin is `this`
    itself, possibly cast (`self_alias()`). A pointer loaded from a field (`self->Target04`), an element
    (`&self->Entries[i]`), an adjusted pointer (`self - 0xc`), a call result or a `multi|` origin is another object.
  - `tools/laptop_field_usage.py` (the other half): parameter names inside a `typedef` (function-pointer types) no
    longer type a variable, and a method's own first parameter always wins. Before, `typedef ...(T* self, ...)`
    above the method typed the method's `self` as `T`, so its own member loads (`self->Target04`) were missing.
    Field usage: 48,236 rows, **+456 rows in 67 files, 0 removed**.
  - `tools/laptop_adoption.py` used the same `THIS` test for class families. It now uses `self_alias()`; without it,
    class31 showed 3 straddles that were list-node reads.
  - New `tools/laptop_class_rescan.py` re-runs every class scan from its JSON (one shared scan, 25 s for 57 classes).
  - **Per-header deltas.** The re-run also picks up phase 3's accepts, so each change was checked with the old tools
    on the same states. Only "fix" rows are caused by the fix.

    | header | before (c / d / p / partial) | after | cause |
    |---|---|---|---|
    | `Class_005fa05c.h` | 1 / 2 / 1 / 0 | 3 / 0 / 1 / 0 | fix: `driver` (+0x4, 0x005b42b0/0x005b42d0 r) and `table` (+0xc, 0x005b4290 rw) declared -> confirmed; the vtable keeps only 0x005b4290 (w) |
    | `CAAudioDriverDX8EAX.h` | 26 / 3 / 5 / 1 | 27 / 2 / 5 / 1 | fix: `object_1cc` declared -> confirmed (0x005b3a20 r); the vtable's +0x0 readers 36 -> 21 (field-loaded pointers removed); `link_00c`, `listener`, `buffers`, `buffers3d`, `unk_264` gain readers |
    | `Class_005fa6b0.h` | 11 / 0 / 21 / 0 | 9 / 0 / 23 / 0 | fix: `field_10`, `field_18` confirmed -> provisional. Their only evidence, 0x005bff00 "via Class_005fa138", reads `node->Target10` / `node->Next18` of the list at +0x174, so it was a false credit. (The old tool on today's states also drops them, but only because more false node reads give mixed widths.) |
    | `Class_005fa068.h` | 3 / 0 / 0 / 0 | 3 / 0 / 0 / 0 | fix, evidence only: vtable readers 11 -> 3; `field_004`/`field_008` gain the slot methods that load them |
    | `Class_005f0cec.h` | 5 / 0 / 0 / 0 | 5 / 0 / 0 / 0 | fix, evidence only: 0x004cad20 (rw) -> (w) |
    | `Class_005fa138.h` | 10 / 0 / 1 / 0 | 34 / 0 / 1 / 0 | phase 3 accepts (18 more of its methods accepted), the same with or without the fix; the fix only rewrites evidence lists |
    | `F1AudioDataTransfer.h` | 1 / 1 / 3 / 0 | 1 / 0 / 3 / 1 | not the fix (the old tools give the same): `block_00c` declared -> partial. 0x004cb830 passes `self->Sub0c` (a `uint8_t[0x17c8]` in its per-file struct) by array decay, which is recorded as a read at another width |

    All proposed headers: **confirmed 609 -> 634** (+3 from the fix, +22 from phase 3's accepts), probable 46,
    declared 23 -> 19, partial 11 -> 12, provisional 123 -> 125 (counted after (a)). CarDynamicData, TrackSector,
    Rec300 and the tracer outputs are unchanged by (c). Layout check: 62 OK.
  - Adoption lists: R5 59 files / 139 accesses -> 54 / 121 (false credits gone); class31 58 / 171 -> 101 / 293
    (phase 3 accepts plus the loads the fix adds), mismatches unchanged (multi-field 3, narrower 2); CGP4Shader and
    class29 unchanged. Audit: per-file structs 1,762 -> 1,771, traced ties 66 -> 67 (0x0041c145), layout-only 28 -> 27.
    Coverage: tied files of 0x005f9c80 72 -> 78, 0x005f9eb8 53 -> 54, 0x005fa138 7 -> 23; covered counts unchanged.
  - **Re-adoption:** all 8 headers changed this session go on the list (the 7 above plus `Rec300_006380d8.h` from (a)).

## Class families, session 19

- **Family 0x005f9e9c: `Class_005f9e9c.h`** (0x28; 8 confirmed, 1 declared, 3 provisional), with the fieldless derived
  class 0x005f9c2c (`NEED_NONE`, allocated with 0x28 bytes).
  - The base chain is two 1-slot roots, which the family rule excludes, so they are named only in the header
    comment: 0x005ac6b0 (vtable 0x005f9c48: `id` word at +0x4, `value` at +0x8), then 0x005ab660 (vtable 0x005f9c18,
    a secondary base at +0xc over the utility 0x005f9a04, +0x10 cleared). Their fields stay provisional, because
    those constructors are not tied to this class. Class 0x005f9c08 (cluster #2, deferred) derives from 0x005ab660 too.
  - The secondary vtable at +0xc is 0x005f9e94 (0x005f9c24 in the derived class).
  - The derived constructor 0x005ab7b0 writes only +0x14 and +0x1c, so its uses are in the shared layout (both JSONs
    are listed for the header in `laptop_class_status.py`, as for 0x005fa05c).
  - No string names either class; the name is the vtable address, and no name rows are added.
  - Coverage: 53 -> 55 covered, uncovered game families 34 -> 33. Audit: class ties 272 -> 280, clusters with a
    header 280 -> 288, multi-file clusters without a type 37 -> 36.
  - The adoption families (`laptop_adoption.py`) still lack the headers of sessions 17-19 (0x005f0850, 0x005f0cec,
    0x005f0d3c, 0x005fa068, 0x005fa05c, 0x005f9e9c); the desktop's own check covers them at adoption.

## Owner answers of 2026-12-10 (10) (session 20)

- **(1) Array decay is an address use.** An array member used without an index, i.e. passed or assigned as a
  pointer, counts as an `a` use of the member's start offset. It confirms the member exists there and gives no
  width evidence (the declared type stands).
  - `tools/laptop_field_usage.py`: a per-file struct member of array type, read with no subscript, is written with
    rw `a` and note `array decay`. That is **63 rows in 42 files**.
  - `tools/laptop_class_scan.py` records them as `dec-a`.
  - `tools/laptop_class_status.py` accepts a decay use at a member's start whatever its declared width. A `partial`
    member that such a use reaches is re-derived; any other `partial` is still kept.
  - `tools/laptop_gen_gp4pp_type.py`: a decay row at a field's start confirms the field with no width. Elsewhere
    it counts as another width.
  - `tools/laptop_adoption.py`: no mismatch at a member's start; `narrower` inside a member.
  - **Status changes:**
    - `F1AudioDataTransfer::block_00c` partial -> **confirmed** (0x004cb830 passes `self->Sub0c`).
    - All headers: confirmed 642 -> 643, partial 12 -> 11 (declared 20, probable 46 and provisional 128 are
      unchanged).
    - The evidence text of 11 class headers (Class_005fa138, the 29-slot base and its derived classes 0x005fa3e8,
      0x005fa4d0 and 0x005fa62c, Class_005fa6b0, 0x005fa754, 0x005fa850, 0x005fa8cc, 0x005faa50 and 0x005faacc)
      now says `(a)` instead of `(r)` for decay uses. Their statuses are unchanged: those uses already had the
      member's width.
    - TrackSector `posY`: 0x00431ffb's `uint8_t[1]` at +0x8 is now an address use, not a narrower conflict
      (conflicts 38 -> 37 narrower; TrackSector adoption narrower 13 -> 12). CarDynamicData and Rec300 are
      unchanged.
- **(2) Adoption lists for the session 17-19 headers.** `tools/laptop_adoption.py` has three new families, named by
  what they hold:
  - `screen_objects`: Class_005f0850, GP4ScreenTextObject, GP4ScreenPosObject.
  - `audio_transfer`: Class_005f0cec (covering F1AudioDataReceiver), Class_005f0d3c, F1AudioDataTransfer.
  - `audio_engine`: Class_005fa05c (covering 0x005f9e7c), Class_005fa068, Class_005f9e9c (covering 0x005f9c2c).

  Their lists are `docs/types/adoption-<family>.tsv`, with totals in section 4 of `audit.md`: 6, 21 and 19 files,
  all member rows, with 0 mismatches and 0 offsets that fall in no field.

  `class31` is now an explicit list (0x005fa6b0 and its 11 derived classes). Its old `Class_*` test had silently
  included five of these headers, so it goes 101 -> 71 files.

  **From now on, every new class header gets its adoption family in the session that writes it.** The tool exits
  with an error while any header of `laptop_class_status.py` HEADERS belongs to no family.

## Class families, session 20

- **0x005f0758: `Class_005f0758.h`** (0x30; 5 confirmed, 2 provisional), plus the fieldless derived 0x005f0818
  (`NEED_NONE`).
  - A time value shown as text. Slot 0 stores a raw count at +0x2c, and slot 3 splits it into +0x10 / +0x0c /
    +0x08 with the divisors 3,600,000, 60,000 and 6,000 as the code has them (the derived class also keeps the
    rest at +0x04).
  - Slot 2 formats the parts: "%02d:%02d" in the base, "%01d:%02d.%03d" or "-:--.---" in the derived class.
  - Size 0x30: the two objects are embedded 0x30 apart in the owner built by 0x004798b0 (+0x130 and +0x160).
    They are never allocated on their own, and there is no deleting destructor.
  - No string names the class, so there are no name rows.
  - Adoption family `time_values`: 4 files, 1 multi-field (the slot-1 copy loop).
- **0x005f0f38** (14 vtables): one base and 13 derived classes on the same root chain as `Class_005f9e9c`
  (root 0x005ac6b0 with id and value; a secondary base at +0xc through 0x005a7360).
  - **`Class_005f0f38.h`** (0x68; 2 confirmed, 25 provisional). The constructor 0x004d4800 (todo) fills
    +0x10..+0x66: a `SlotTable` at +0x54, a `VoiceSlotTable` at +0x5c, and a dword array at +0x60. The base's own
    methods are todo or deferred, so its fields are provisional. The vtables at +0x0 and +0xc are confirmed through
    derived destructors (`BASE_SIZE_OWN`: 0x68 from the constructor).
  - **Derived headers**, for the three classes with an accepted use of their own fields:
    - `Class_005f0e00.h` (0x98, allocation in 0x004d6cb0; 5 confirmed): five child slots built by sibling
      constructors of this family (0x005f0e6c, 0x005f0f20 x4, 0x005f0db8, 0x005f0e3c).
    - `Class_005f0ed4.h` (0x90, exact since session 21; 1 confirmed): one 0x005f9c2c object (`new(0x28)`) at +0x8c.
    - `Class_005f0eec.h` (0xa4, exact since session 21; 2 confirmed): two 0x005f9c2c objects at +0x9c and +0xa0.
  - The other ten derived classes have no accepted use of their own fields, so they get no header yet.
  - No string names any of them, so there are no name rows. Adoption family `sound_objects`: 3 files, 0 mismatches.
- Coverage 55 -> 61 covered; uncovered game families 33 -> 32 (0x005f0f38 still counts for its ten uncovered
  tables). Layout check: 68 OK.
- `laptop_adoption.py` gives array types their whole width now (see `audit.md`, session 20).

## Owner answers of 2026-12-10 (11) (session 21)

- **(1) No headers from disassembly alone.** A derived class with no accepted method using its own fields gets no
  header, like class 0x005f9c08. The desktop's accept-time types cover it. The notes below are for the desktop. They
  come from `tools/laptop_ctor_stores.py`, which lists each constructor's stores into `this`, with values forgotten
  at branch joins. Every row is a disassembly note and nothing more: it is not evidence of a field's type.
- **(2) 0x005f0758 keeps neutral names** (`part_008`, `rest_004`, ...). `Class_005f0758.h` now has a comment: the
  code divides the rest by 6,000, while the derived class prints "m:ss.mmm". No accepted source calls slot 0
  0x0046bbe0 directly, so no caller shows the unit of +0x2c yet, and the names stay neutral.

### The ten derived classes of 0x005f0f38 without a header (notes for the desktop)

All ten have the same shape:
- The constructor runs the base constructor 0x004d4800 (`Class_005f0f38.h`, 0x68), then stores the vtable pair at
  +0x0 and +0xc.
- The destructor body stores the pair and tail-jumps to 0x004d4990.
- Own fields start at +0x68.
- Sizes are the `HeapAlloc(GetProcessHeap(), 0, n)` request before the constructor call. The allocating owners are:
  - 0x004cc8b0: the constructor of `Class_005f0e00`;
  - 0x004d3af0: the constructor of 0x005f0f08 below;
  - 0x004d6cb0: the factory.

  All three are todo.
- "arg" means a stack argument of the constructor. Its esp offset is the one written in the code, so it is a hint
  only.

| vtable (pair) | size, allocated in | constructor | destructor body | fields the constructor stores |
|---|---|---|---|---|
| 0x005f0cc4 / 0x005f0cbc | 0xb8, 0x004d3af0 | 0x004c9460 todo | 0x004c9540 accepted | +0x98 byte 0; +0x9a, +0xa2 word 0x1388 (5,000); +0x9c dword 0; +0xa0 word 0; +0xa4 dword 0; +0xa8 word 0; +0xaa, +0xae dword (same register, not traced) |
| 0x005f0cdc / 0x005f0cd4 | 0x70, 0x004d6cb0 | 0x004ca200 todo | 0x004ca2a0 accepted | +0x68 dword arg; +0x6c dword 0 |
| 0x005f0db8 / 0x005f0db0 | 0x98, 0x004cc8b0 | 0x004cb8f0 todo | 0x004cb980 accepted | +0x84..+0x90 seven words, 0 |
| 0x005f0e18 / 0x005f0e10 | 0x88, 0x004d3af0 | 0x004ccd60 todo | 0x004ccdc0 accepted | none (the base's fields only) |
| 0x005f0e3c / 0x005f0e34 | 0x114, 0x004cc8b0 | 0x004cd220 todo | 0x004cd2f0 todo | +0x108 dword 0; +0x10c word 0xffff |
| 0x005f0e54 / 0x005f0e4c | 0x3d0, 0x004d3af0 | 0x004cd5f0 todo | 0x004cd690 todo | a member object at +0x78, constructor 0x004d3940 (accepted, vtable 0x005f0efc), destructor 0x004d39c0; +0x3cc byte 0 |
| 0x005f0e6c / 0x005f0e64 | 0x2a0, 0x004cc8b0 | 0x004ce340 todo | 0x004ce7c0 todo | see below |
| 0x005f0ebc / 0x005f0eb4 | 0x84, 0x004d6cb0 | 0x004d1310 todo | 0x004d13d0 todo | +0x68 byte 0; +0x6c dword 0; +0x74 dword arg; +0x78 byte (register); +0x79 byte 0; +0x7c dword 0; +0x80 byte 1 |
| 0x005f0f08 / 0x005f0f00 | 0x78, 0x004d6cb0 | 0x004d3af0 todo | 0x004d3c50 todo | +0x68, +0x6c, +0x70: pointers to new child objects (or null); +0x74 dword arg. It also allocates the 0x005f0cc4, 0x005f0e54 and 0x005f0e18 objects and passes each to 0x004d4b50 on `this` |
| 0x005f0f20 / 0x005f0f18 | 0x8c, 0x004cc8b0 (four objects) | 0x004d3cf0 todo | 0x004d3d60 accepted | +0x68 dword arg (the four calls pass 0, 1, 2, 3) |

0x005f0e6c's constructor 0x004ce340 stores:
- +0x7c..+0xb0: 27 words, 0;
- +0xb4 dword: -1 on one path, a register on the other;
- +0xb8 byte arg; +0xbc dword 0; +0xc0 byte 0; +0xc2 byte 1; +0xc4, +0xc8 dwords (a register, not traced);
  +0xcc, +0xcd bytes 0; +0xce byte 2; +0xd0 word 0; +0xd2, +0xd3 bytes 0; +0xd4 byte 1; +0xd6, +0xd8 words 0;
  +0xdc dword 0; +0xe0 dword 0x49742400 (1,000,000.0f); +0xe4 byte 0; +0xe8 dword arg (an object whose +0x238 it
  reads);
- +0x27c byte 0;
- +0x280..+0x29c: eight pointer slots. When the byte argument stored at +0xb8 is 0, seven new 0xa4 objects
  (`Class_005f0eec`, constructor 0x004d2980) go at +0x280..+0x298, then +0x298 = +0x280 and +0x29c = 0. Otherwise
  one new 0x90 object (`Class_005f0ed4`, constructor 0x004d2330) goes at +0x29c and the seven slots are 0.

These two allocations make the sizes of `Class_005f0eec.h` (0xa4) and `Class_005f0ed4.h` (0x90) exact. Both
headers had them as "at least". No field changes.

## The 0x005f0548 family (session 21)

There are four 7-slot tables: one base and three derived classes. The factory 0x00450cb0 (todo) builds all four, with
HeapAlloc sizes 0x298, 0x2fc, 0x2a8 and 0x354. Each derived constructor runs the base constructor 0x00454370 first and
then stores its own vtable at +0x0. There is no secondary vtable. Each derived destructor body is an 11-byte compiler
stub (excluded) that stores its vtable and jumps to the base's stub 0x004544b0, which jumps to the cleanup 0x004545e0
(todo).

- **`Class_005f0548.h`** (0x298; 3 confirmed, 35 provisional). The constructor 0x00454370 (todo) has no base class.
  It stores +0x1ac (the first argument), +0x18 (the second), four dwords of 3 at +0x22c, 1.0f at +0x224 and +0x280,
  and 1 at +0x294, and clears the rest.
  - Confirmed: `mode` +0x18 (slot 6 0x004596b0), `records` +0x1f0 (0x004596b0, and 0x00454290 via 0x005f0524) and
    `flag_23c` (0x004523d0 and 0x00454290, both via 0x005f0524). This derived evidence is allowed because the base
    constructor itself reaches +0x294 (`BASE_SIZE_OWN` 0x298).
  - +0x1f0 is an array of 0x1cc-byte objects. Methods index it 0..7, and the cleanup deletes it through its slot 0
    with 3 (a vector delete).
  - The other members come from the todo constructor and cleanup: owned objects, heap blocks, two counted lists and
    two heap chains. All of them are provisional.
- **`Class_005f0524.h`** (0x354; 5 confirmed, 2 provisional). It is a per-call recorder. Slot 0 0x004523d0
  (accepted) uses +0x298 (the last index), +0x2a0 (a 4,800,000-byte block of 16-byte entries), +0x2a4 (the call
  count), +0x2a8 (int32[32], the count at the first call with each index) and +0x328 (record points into
  0x009fb0c0 and widen the box at 0x0063ede4).
  - The member at +0x32c (0x28 bytes) is an object of class 0x005f05cc, built by 0x0045c200 and destroyed by
    0x0045c290 (both accepted).
  - The constructor 0x004522b0 (todo) sets +0x298 = +0x29c = -1, +0x2a0 = 0 and +0x328 = 1.
- **No header (owner answer 2026-12-10 (11.1)).** Two derived classes have no accepted method that uses a field of
  their own. Their only accepted own slot is the deleting destructor. Notes for the desktop:

  | vtable | size, allocated in | constructor | own slots | fields the constructor stores |
  |---|---|---|---|---|
  | 0x005f0464 | 0x2fc, 0x00450cb0 | 0x00448ea0 todo | 2 0x00448f90 (accepted, deleting destructor); destructor body 0x00448fc0 (stub) | +0x2a4..+0x2ac three dwords 0; +0x2b4..+0x2bc three floats 1.0f; +0x2c4..+0x2cc, +0x2d4..+0x2dc three dwords 0 each; +0x2e4 dword 0; +0x2e8, +0x2ec dwords 0; +0x2f0 byte 0; +0x2f4 dword: the result of 0x00450b20, called on the object at +0x4 of an argument |
  | 0x005f060c | 0x2a8, 0x00450cb0 | 0x0045f150 todo | 2 0x0045f190 (accepted, deleting destructor); 3 0x0045f210 and 4 0x0045f900 (todo); destructor body 0x0045f1c0 (stub) | +0x298 dword 0; +0x29c float -0.707; +0x2a0 float 0.707 |

- Both new headers are in the adoption family `record_owners`: 3 files, 10 accesses, 9 offsets, 0 mismatches.
- Coverage: 61 -> 63 covered. Uncovered game families stay at 32, because 0x005f0548 still counts for 0x005f0464
  and 0x005f060c. Layout check: 70 OK.
- No string names any of the four, so there are no name rows.

## Owner answers of 2026-12-10 (12) (session 22)

- **(1) A field the base constructor initialises belongs to the base**, as long as it lies inside the base's own
  size evidence (`BASE_SIZE_OWN` in `tools/laptop_class_status.py`), even when only one derived class uses it
  later. `Class_005f0548::flag_23c` stays in the base. A field moves down to a derived class only when the base
  size is inferred. That is already how `laptop_class_status.py` works, so no tool change was needed.
- **(2) Clusters with no traced base or class tie get README notes only, not a header.** This is the standing
  cluster rule. For clusters #3, #5 and #11, the tracer is run on their bases first. Any base that traces to a car
  origin is a CarDynamicData user and goes into that adoption list instead. Layout-only matches still don't count.
  If the clusters finish early, the session moves straight on to the flag enums. Results are in "Audit clusters
  #3-#12 (session 22)" below.

## Audit clusters #3-#12 (session 22)

Under owner answer (12.2), every register base of the 35 files was traced first with
`tools/laptop_trace_clusters.py`, as a car and as a sector. That tool asks `laptop_trace_bases.Tracer` the same
question the main trace does. The main trace never asks it for these bases, because it skips per-file struct members
whose struct name does not say car. The results are in `docs/types/cluster-traces.tsv` (38 (function, register) bases, 76 rows).

- **How the traces are used.** `laptop_gen_gp4pp_type.load_traced` reads `cluster-traces.tsv` together with
  `traced-bases.tsv`. A car-traced base is therefore CarDynamicData evidence and an adoption-list row under the
  existing rules.
- **Audit ties are per register.** `laptop_audit.py` ties these structs per (function, struct), not per function.
  For example, 0x00427579 has a car in esi (struct `Mode`) and a sector in edi (struct `Pair`). Ties from the main
  trace file stay per function.
- **CarDynamicData:**
  - Confirmed 261 -> 276, probable 34 -> 21, partial 6 -> 7, over 453 -> 462 functions.
  - The wheel arrays +0x2cc..+0x35c (`wddSprings`, `wddRideHeight`, `actualRideHeight`, `susensionTravel`, ...)
    go from probable or provisional to confirmed. `unk_0d0` is new (confirmed by 0x0042a6dc and 0x0042a792).
    `unk_30c` becomes partial (0x0041073d writes a dword in it).
  - Narrower conflicts 424 -> 438.
  - Adoption list: 375 -> 385 files (member files 65 -> 75), 0 offsets in no field, files with a mismatch 99 -> 102.
    All of the new mismatches are `narrower`: per-file structs that read a 16-bit half of `speed` or a byte of
    `pitLaneState`.
- **Audit:** traced ties 67 -> 75; clusters with a header 304 -> 307; multi-file clusters with no type 36 -> 33.

| # | files | result | evidence |
|---|---|---|---|
| 3 | 0x004105c7, 0x0041073d, 0x00410841, 0x0041f805 | **CarDynamicData (all 4)**, in its adoption list | esi traced to the car array in all four (for example 0x00408d7d `mov esi, 0x66fef0`; 0x00436349 `add esi, 0x66fef0`). The common layout is the 16-byte per-wheel arrays +0x2cc..+0x37c |
| 4 | 0x0042a533, 0x0042a6dc, 0x0042a792, 0x0042d665 | **CarDynamicData (3)**, adoption list; 0x0042d665 gets notes only | `self` esi traced through 0x0042ff39 / 0x00430339 / 0x00430c8e to 0x00430e6e `add esi, 0x66fef0`. `other` (ebx) is untraced in all four (0x0042e8a5 loads it from a table at 0x00604294). 0x0042d665 stops at `call 0x42ff39` |
| 5 | 0x00431a5a, 0x00431b00, 0x00444f84, 0x00444ff1 | notes only | untraced: the first two stop at `jmp 0x5221c9` (0x005221c2), 0x00444f84 at `or esi, esi` (0x0052239b). 0x00444ff1 loads its base from the global 0x0066d828, which is not a traced car origin. The 4 CarDynamicData matches are layout only (common +0x60:2 +0x70:1 +0x7c:1 +0x7f:1 +0x136:1 +0x198..+0x19a:1) |
| 6 | 0x004f3f90, 0x004f4070, 0x004f40c0, 0x004f4120 | notes only | R2 thiscall methods. Every caller loads ecx from the global 0x00a539bc (a single object), and no vtable ties them. Common +0x18:4 +0x650:4 +0x654:4 |
| 7 | 0x0050ba49, 0x0050bbe1, 0x0050bd93, 0x0051f2e9 | notes only; a TrackSector candidate (question 1) | the sources describe "0x160-byte track-segment records of the ring at 0x8943a0". The bases are the array 0x008943a0 and the record pointers [0x00891500] and [0x00866ed0], with no register to trace. 0x0051f2e9 (`Lane`, edi) stops at 0x0040bff5 `add edi, 0x8943a0`. Common +0x48, +0x60, +0x62, +0x88, +0x8a, +0x9c, +0x138, +0x13e (all words) |
| 8 | 0x0040226b, 0x004022b5, 0x0041d795 | notes only | untraced: edx stops at calls to 0x00401e2e / 0x00401f02, and 0x0041d795 has no callers. Common: six doubles +0xa0..+0xc8 |
| 9 | 0x004038a0, 0x004038ec, 0x00427579 | notes only | the cluster's struct is 0x00427579's `Pair` (edi), traced as a **sector** (0x00435b61 `mov edi, [esi+0x1c]`). Its common layout reaches +0x1c2, past a sector's 0x160, so it is not one TrackSector. `Owner` (edi) in 0x004038a0 / 0x004038ec stops at `mov edi, [esi+0x1c]` with esi untraced. (0x00427579's `Mode`, esi, is car-traced and is in the CarDynamicData list) |
| 10 | 0x00406303, 0x0040cee7, 0x00553a5e | notes only; a TrackSector candidate (question 1) | 0x0040cee7's `body` (edi) is traced as a sector, and its offsets +0xec, +0xf0 and +0xf8 are TrackSector's `absoluteAngleA`, `absolutePosX` and `absolutePosY`. The audit ties it to TrackSector. 0x00406303 stops at 0x00406b32 `add eax, esi`; 0x00553a5e at 0x00555904 `mov edi, 0x8943a0` (the segment ring) |
| 11 | 0x0041d22c, 0x0041d338, 0x00424fab | **CarDynamicData (2)**, adoption list; 0x0041d338 gets notes only | 0x0041d22c is traced through 0x0041d645 / 0x00418138 to 0x00436349 `add esi, 0x66fef0`; 0x00424fab is traced through 0x004250a6 `mov esi, 0x66fef0`. They confirm `massCentroidX/Y/Z` (+0x58..+0x5c). 0x0041d338 stops at 0x00418540 `pop esi` |
| 12 | 0x005b1d00, 0x005b1e60, 0x005b5600 | notes only | R5 thiscall. 0x005b1d00 is reached right after `new` (0x005a80e2), 0x005b1e60 from a table (0x005a920f), and 0x005b5600 on a member at +0x18 (0x005b57fa). There is no vtable or class tie. Common: seven fields +0x2a..+0x38 |

## GP4PP flag enums (session 22)

`tools/laptop_gen_flags.py` writes `include/gp4/types/proposed/GP4PPFlags.h` (one typed enum per flag field) and
`docs/types/flags.md` (the per-field table). The source is GP4PP's `Utils/CarDynamicDataFlags.h`, derived from René
Smit's work with contributions by Paulo Blanco.

- **Masks.** Each mask comes from GP4PP's comment ("bit n (mask)") and is checked against the bit position counted
  from the declared widths. There are 8 disagreements, and the comment's mask is used:
  - `CarLedsFlags` is off by one from `driverName` on, because the member for bit 1 is missing.
  - `CarFlags7A.noDriver`: the position gives 0x10, the comment 0x20. The code tests both.
  - `CarRaceFlagsFlags` declares 9 bits in a uint8_t.
- **Evidence.** The scan runs on the original code of the functions on the CarDynamicData / TrackSector adoption
  lists, so the code is accepted and the base is traced. It looks for `test/and/or/xor` with an immediate on the
  field at its width (and `cmp/mov` for value enums). Only masks that cover at most half the field's bits count:
  `test 0xffffffff` (a nonzero check) or `and 0x80` name no single bit.
  - **99 of 159 enumerators are confirmed** in that sense, over 34 fields.
  - "Confirmed" is about the mask only. The names and meanings are GP4PP's, so as names they stay provisional
    (AGENTS.md rule 8).
- **Findings for the owner** (`flags.md` has the detail):
  - **18 fields use bits that GP4PP does not name.** Examples: `CarFlags86` 0xfc, `CarFlags162` 0xeb,
    `CarPartsFlags` 0xff800001 (only from wide masks), `SegFlags51` 0xa8.
  - **`pitLaneState` (+0x9c) is not the value enum GP4PP gives** (`CarPitLaneState`, 0-4). No code compares it
    with a value or stores one. It is tested and set bit by bit: `test 0x2` 29 times, `test 0x10` 9 times, plus
    0x1, 0x20 and 0x40. Its enum is kept as GP4PP has it, with every value provisional. (Superseded by owner
    answer (13.3), session 23: a bit enum, `CarPitLaneStateBits`.)
  - `CarPitSequence` (+0xe4): all 9 values are confirmed, and the code also stores a 10th value, 9.
  - Three fields have no mask at their width in the scanned code: `CarLCDRenderFlags8A`, `SegPitFlags` and
    `SegFlags70`. `SegPitFlags` is 32-bit, and byte accesses to it are not scanned. `CarFlags122`'s one named bit
    is never used, though four other bits are.
- Neither `CarDynamicData.h` nor `TrackSector.h` changes: their fields keep their integer types. Typing them with
  these enums is for the desktop's adoption.

## Owner answers of 2026-12-10 (13) (session 23)

- **(1) Sector-traced bases count for TrackSector**, in its evidence and its adoption list, as car-traced bases do
  for CarDynamicData. The segment ring is a global origin, like 0x006380d8.
  - **The ring's extent.** 0x00554531 asserts `edi < 0x922060` right after `sub edi, 0x160` (`int3` otherwise), and
    0x0055453a then stores edi into the sector pointer 0x00866ecc. So the ring is 0x160-byte records from 0x008943a0
    to 0x00922060: 1,650 records of `sizeof(TrackSector)`.
  - **0x00891500 is a sector pointer.** Cluster #7's 0x0050bbe1 reads the ring through it, so it had to come in
    for the cluster. 0x0055458e stores `[0x866ecc] + 0x420` (three records on) into it, its only direct store.
    0x00891504 has no direct store, so it stays out.
  - **Tracer** (`tools/laptop_trace_bases.py`): `mov/lea/add reg` from the ring is a sector origin;
    `add/sub reg, k*0x160` steps it; `mov reg,[0x00891500]` joins the sector pointers.
  - **Generator and adoption** (`TRACK_ORIGIN` in `tools/laptop_adoption.py`, the README command above):
    - TrackSector now uses `--traced-kind sector`.
    - The groups `g:0x008943a0` and `g:0x00891500` are added.
    - New origins: the ring as a constant base (`0x008943a0u`, `(Rec*)0x008943a0+index`) and a sector pointer plus
      an index (`GP4_GLOBAL(Rec*,0x00891500)+index`, the 0x00866ec0..0x00866f08 pointers).
    - `<base>+1` next to such a base in the same function is the next record (0x0050ba49..0x0050bd93 `rec+1`).
    - The struct pattern also takes `Unknown_008943a0`, the workers' name for the ring's record. Its untraced
      uses are only probable.
  - **With `--traced-kind`, a register base counts only when it is traced as that kind.** Before this, any traced
    kind counted. CarDynamicData is unchanged by this.
  - **The offsets agree with the header.** There are no new straddles. The two new beyond-size rows are
    0x00427579's two-record `Pair`: +0x1c0/+0x1c2 are the next record's `widthLeft`/`widthRight`.
  - **0x0040cee7** (cluster #10): `body` (edi) was already traced as a sector. Its +0xec, +0xf0 and +0xf8 now
    confirm `absoluteAngleA`, `absolutePosX` and `absolutePosY`.
  - **Cluster #7:**
    - 0x0050ba49 reads the ring.
    - 0x0050bbe1 reads it through [0x00891500], and 0x0050bd93 through [0x00866ed0].
    - 0x0051f2e9's `lane` (edi) now traces to `add edi, 0x8943a0` at 0x0040bff5.
    - 0x00553a5e (cluster #10) traces to `mov edi, 0x8943a0` at 0x00555904.

| TrackSector (answer 13.1 only, names-only trace) | confirmed | probable | partial | declared | provisional | pad | functions | adoption files |
|---|---|---|---|---|---|---|---|---|
| before (session 22) | 35 | 12 | 3 | 6 | 32 | 107 | 69 | 35 |
| after | 47 | 13 | 2 | 7 | 29 | 97 | 92 | 51 |

  The 16 new adoption files are 0x0040c680, 0x0040c69b, 0x0040cee7, 0x0040d9e6, 0x00427579, 0x0043d5d8,
  0x0043f987, 0x0043fd0f, 0x00441c92, 0x0050ba49, 0x0050bbe1, 0x0050bd93, 0x0050ffe3, 0x0051f2e9, 0x00553a5e and
  0x005593ef. New fields: `unk_02a`, `unk_073`, `unk_088`, `unk_08a`, `unk_09c` and `unk_0a9` (GP4PP
  placeholders that accepted code reads with their width). `absoluteAngleA` and `flags_0x09F` go from
  provisional to confirmed, `nr` from probable to confirmed, and `pitFlags` from partial to confirmed (as a
  word, by cluster #7).

- **(2) The trace sweep is the standing rule.** `tools/laptop_trace_bases.py` now asks the cluster tool's question,
  as a car and as a sector, of every R1 per-file struct member base, whatever the struct is called. It no longer
  depends on struct names. `traced-bases.tsv` has 1,295 (function, register, kind) rows (was 681): car traced 476
  (was 350), sector traced 38 (was 15). No register traces as both kinds.
  - **Register test.** The sweep takes only entry registers, using the cluster tool's test (`r->esi`, `s.edi`,
    `param1:ecx`). A callee's result does not count: 0x00418afe's `slot` is `find.eax`, the eax that 0x00418901
    returns (the 0xa8-byte slot at 0x00625abc), and with the old loose match it traced as the car.
  - **`struct` column.** A row that comes only from member bases names its structs. The audit ties those per
    (function, struct), as it does the cluster traces.
  - **`_variable_index` in the GP4PP tools.** The sweep brings in the first GP4PP-type rows that the owner's rule
    `_variable_index` (answer (3)) covers. A loop over a per-file array that crosses fields is a multi-field access
    with no width. `laptop_gen_gp4pp_type.py` and `laptop_adoption.py` now apply it:
    - 0x00409162: the whole car, `uint32_t[0x107]` at +0x0;
    - 0x00418afe: `uint32_t[4]` at +0x38 .. +0x78;
    - 0x0043c36e: `uint8_t[0x100]` at +0x198;
    - 0x0041bb36: `uint8_t[127]` at +0x1c6.
  - **Straddle rule, one field widened.** TrackSector +0xd0 becomes `uint16_t` (`rulings.json` retype). 0x00405ad0
    reads it as a word (its `obj`, edi, is traced to the ring). GP4PP has only the placeholders `field_0x0D0` and
    `field_0x0D1` there, and no accepted code reads either one as a byte. Straddles open: 0.

| answer 13.2 (after 13.1) | confirmed | probable | partial | declared | provisional | pad | functions | adoption files (member) |
|---|---|---|---|---|---|---|---|---|
| CarDynamicData before | 276 | 21 | 7 | 5 | 17 | 25 | 462 | 385 (75) |
| CarDynamicData after | 290 | 17 | 9 | 3 | 11 | 21 | 570 | 499 (189) |
| TrackSector before | 47 | 13 | 2 | 7 | 29 | 97 | 92 | 51 (20) |
| TrackSector after | 64 | 11 | 2 | 7 | 25 | 85 | 111 | 73 (42) |

  - **CarDynamicData: 14 more confirmed fields and 114 more adoption files.**
    - Newly confirmed: `failureWheel` 0x75, `failureLapNr` 0x9e, `failureSeg` 0x9f, `flags_0x134`, `unk_138`,
      `unk_13a`, `maxLock` 0x1d0, `steerRWS` 0x1d1, `timerPitSeq3`, `timerPitSeq2`, `unk_1e0`, `unk_20c`,
      `arTimer_0x2AC` and `unk_418`.
    - `wheelsB_0x218` and `wddWheelSpeed` 0x39c go from provisional to partial (narrower reads).
  - **TrackSector: 17 more confirmed fields and 22 more adoption files.** Newly confirmed: `rightSideX`,
    `rightSideY`, `flags_0x010`, `pitSegIndexStart`, `pitSegIndexEnd`, `unk_0a6`, and 11 placeholders read with
    their width (+0xa4, +0xb8, +0xba, +0xc0, +0xc2, +0xd0, +0xd2, +0x100, +0x104, +0x10c, +0x110).
  - **Audit:** traced ties went from 77 to 135, and multi-file clusters without a type from 32 to 25.
  - **Found on the way, not changed:** 18 functions have older name-based rows on bases that are not entry
    registers (`c.esi`, `saved.esi`, a local `esi`). Two examples are 0x004154d5 and 0x0042e783. The main
    trace counts those through the register name, as it always has. 0x0041cde4 is already excluded. (Open
    question 2 of session 23.)

- **(3) `pitLaneState` gets a flags enum named by bit.** `GP4PPFlags.h` now has `CarPitLaneStateBits : uint8_t`,
  with one confirmed enumerator for each bit tested in accepted code on the adoption list. `tools/laptop_gen_flags.py`
  does this for any GP4PP value enum that the code never compares or stores, and `pitLaneState` is the only one.
  - **The bits are `bit_01`, `bit_02`, `bit_04`, `bit_10`, `bit_20` and `bit_40`.** `bit_04` is new. The larger
    adoption list of answer (2) brings in 0x00415ef6 and 0x004161fb, which test 0x4. The code still never compares
    or stores a value.
  - **GP4PP value names are provisional comments**, and only for values that are exactly one bit: 1
    `PITSTATE_IN_PITLANE`, 2 `PITSTATE_ENTERING_PITS` and 4 `PITSTATE_UNKNOWN`. GP4PP's own comments swap 2 and 3:
    `ENTERING_PITS` says "leaving pits" and `LEAVING_PITS` says "entering pits". Values 0 and 3 name no bit.
  - **GP4PP's `CarPitLaneState` stays in `docs/types/flags.md`** as a reference table, not as the field's type.
    `CarDynamicData.h`'s comment on +0x9c says so (`rulings.json` note).
  - **Totals in `flags.md`:** 159 → 160 enumerators, and 99 → 108 confirmed. `pitLaneState` goes from 0/5 to 6/6,
    and 3 more masks are confirmed through the larger adoption lists.

## The 0x005f0f38 derived headers (session 29)

L10, first family. Seven proposed headers for the derived classes of `Class_005f0f38` that still had open
methods (the two without open methods, 0x005f0ebc and 0x005f0f08, keep none). Ranked by `tools/laptop_r2_rank.py`
(open methods and bytes per vtable cluster over `docs/t3/vtables.json` + `progress/`); this family leads with
~21 KB open over the seven classes.

- `Class_005f0e6c.h` (0x2a0; 2 confirmed, 29 provisional): `Class_005f0e00`'s `child_070`. The mode byte at +0xb8
  (a constructor argument) chooses six `Class_005f0eec` children at +0x280..+0x294 (with
  `Samples\EngineData\Preset{2..5}_*\Engine.txt` path strings) or one `Class_005f0ed4` at +0x29c; on the
  six-child path +0x298 holds a copy of the first child. This supersedes the session-21 note, which counted a
  seventh child at +0x298: the constructor has six `0x004d2980` calls, then stores `+0x280` into +0x298. Slot 3
  0x004cfc50 (todo) reaches +0x218.
- `Class_005f0db8.h` (0x98; 1 confirmed, 4 provisional): `Class_005f0e00`'s `child_084`.
- `Class_005f0cc4.h` (0xb8; 9 confirmed, 5 provisional, 1 declared): a +0x68 child of class 0x005f0f08; its slot 2
  is its own `return 0` (0x004a60c0), not the shared 0x004d4b00.
- `Class_005f0f20.h` (0x8c; 1 confirmed, 2 provisional): `Class_005f0e00`'s `children_074[4]` (+0x68 is the index
  argument, 0..3 at the four calls).
- `Class_005f0e54.h` (0x3d0; 7 confirmed): a +0x6c child of class 0x005f0f08; embeds `Member_004d3940` (vtable
  0x005f0efc) at +0x78 in the new `Class_005f0f38_members.h`.
- `Class_005f0e18.h` (0x88; 3 confirmed): a +0x70 child of class 0x005f0f08; slot 1 caches seven owner-chain
  pointers.
- `Class_005f0cdc.h` (0x70; 2 confirmed): built by the factory 0x004d6cb0 into +0x228; the smallest derived class.

Sizes are the `HeapAlloc(GetProcessHeap(), 0, n)` requests in the allocating constructors (0x004cc8b0, 0x004d3af0,
0x004d6cb0, all todo). No string names any class; names stay `Class_<vtable>` (AGENTS.md rule 8). Fields a tied
accepted method writes through `reinterpret_cast` (13 accepted files still use that form; the extractor only
counts `GP4_FIELD` and per-file struct members) are marked confirmed with the function cited by hand:
`Class_005f0cdc` +0x68/+0x6c (0x004ca200), `Class_005f0e54` +0x68..+0x74/+0x3cd (0x004cd6f0) and the +0x78 member
(0x004cd5f0, address use).

Adoption family `sound_objects`: 20 files, 132 accesses, 0 mismatches (was 3 files). Layout check: 8 headers OK
plus `Class_005f0f38_members.h`. `Class_005f0f38.h`'s derived-list comment updated.

## The 0x005f0b44 / 0x005f0b48 pair (session 30)

L10, second family. Two proposed headers for the adjacent single-slot vtables `tools/laptop_r2_rank.py`
ranked next with open methods (1,738 and 1,472 open bytes; 76 R2 clusters, 67 open methods at export
1c864e1). Both are root classes: the constructors store the vtable themselves and the one slot is each
deleting destructor.

- `CReflectedScene.h` (0x13c; 12 confirmed, 17 provisional): the renderer's reflected-scene object, in the
  global `g_reflectedScene` 0x00a519e8 — allocated inside the `"CReflectedScene"` memory section of
  0x00495f00 (`push 0x13c` HeapAlloc at 0x004968b5, the tag 0x0064a538 bracketing exactly that allocation,
  the way the parallel `"Haze manager"` tag wraps the next one) and deleted through slot 0 by 0x00497d10.
  The accepted destructor 0x004b00a0 gives the confirmed core: six COM interfaces at +0xc/+0x10/+0x14/+0x30/
  +0x34/+0x38 (spec `com=IDirect3DTexture8`), two intrusive-list nodes at +0x58/+0xf0 (unlinked through the
  owner's +0x4), seven heap blocks at +0x100..+0x134 and the owner at +0x4 (the 0x00a4dc28 object). The
  constructor 0x004af130 (todo) fills two D3DVIEWPORT8-shaped blocks (+0x18/+0x3c, X = Y = MinZ = 0,
  MaxZ = 1.0f; the second's Width/Height are the ints 0x004afbd0 reads at +0x44/+0x48) — the first
  embedded SDK value type in a proposed header, for which `tools/laptop_check_layout.py` gained an
  EXTERNAL table. The name is medium: the section tag names the one allocation inside it
  (`docs/names/classes.in.tsv`).
- `Class_005f0b44.h` (0x2c; 6 confirmed, 5 provisional): the stack-only draw helper CReflectedScene's
  method 0x004b13b0 builds in its frame. The constructor 0x004ae740 (todo) takes the element count from its
  owner argument's +0x1b0, allocates four arrays (+0x18 64-byte records, +0x1c dwords, +0x20 flag bytes,
  +0x24 twelve-byte `{pad, index, float key}` records) and fills them through owner calls
  (CollisionMesh_QueryPoint 0x00453330 and friends); 0x004aed60 (todo) keeps flagged elements, appends the
  12-byte records and qsorts them descending on the key (comparator 0x004aa920, accepted); 0x004aee80
  (todo) issues the result through the owner's +0x1b0/+0x1b4 record table. The destructor body 0x004aed10
  is unlisted code between the extents of 0x004aed01 and 0x004aed60, reachable only from the frame's SEH
  funclet 0x005ed8b0; the deleting destructor 0x004aeca0 (accepted, slot 0) inlines it.

Adoption family `reflected_scene` (new): 2 files, 23 accesses, 18 of 40 header fields used, 0 mismatches.
Names: `CReflectedScene` and `g_reflectedScene` at medium; `Class_005f0b44` stays the vtable address (no
string names it). One trap for the next reader: 0x0048a7a0 / 0x0048a880 run with ecx = the 0x00a519e8
object and look like CReflectedScene methods, but their `this` is an element of the table 0xa51fd8 — the
class the `"Haze manager"` section allocates, a separate family not in this header pair.

## The 0x005f04b8 / 0x005f0504 pair (session 31)

L10, third family. Two proposed headers for the next adjacent single-slot vtables `tools/laptop_r2_rank.py`
ranked with open methods (1,425 and 543 open bytes). Both are root classes: the constructors store the vtable
themselves and the one slot is each deleting destructor.

- `Class_005f04b8.h` (0x2ba0; 26 confirmed, 25 provisional): the renderer's device-state manager, the object
  the global 0x00a4dc28 holds (~53 referencing functions). Allocated at the top of D3D_Init() (`push 0x2ba0`
  HeapAlloc at 0x00498251, constructor arg = the IDirect3DDevice8 at 0x00a6c0fc), again on the second
  creation path in 0x005b5050 (`push 0x2ba0` at 0x005b508d, stored in 0x00b2e810), deleted through slot 0 by
  0x00497d10 (D3D_GameToMenuUnInit). The class is a D3D state cache: methods queue `SetRenderState` /
  `SetTextureStageState` calls into two 8-byte-record pending lists (+0x674 count +0xe74, +0x1778 count
  +0x1f78) keyed by per-index slot tables (+0x574, +0x1378) over applied-value and flag tables (+0x34/+0x434,
  +0xe78/+0x1278), plus the per-stage texture pointer table +0x1f7c with dirty bytes +0x1f9c/+0x1fa4 and a
  pending material +0x1fa8/+0x1fac. Accepted methods give the confirmed core: `DeviceQueueRenderState`
  0x0044d290 and `DeviceGetRenderState` 0x0044d3b0, the TSS lookup twin 0x0044d3f0, `D3DStateCache_Flush`
  0x0044d440 (replays both queues through the device), the viewport setter 0x0044cad0 (+0x1c is a cached
  `D3DVIEWPORT8`), the 4-dword setter 0x0044cfd0 (+0x55c..+0x568) and the flag_24b9 setters 0x0044c970 /
  0x0044c980. 0x004c86d0 (accepted) pushes light 0 through the object: `lightEnabled_534[0]` and a 26-dword
  `D3DLIGHT8` copy at +0x20e0 behind validity byte +0x20d8 (EXTERNAL gained `D3DLIGHT8` (104, 4)). The tail
  (+0x24ac cap, +0x24b0/+0x24b4 blocks, +0x2ac8 intrusive-list node in handles_004) and the range
  +0x2148..+0x24a4 stay provisional: only open functions touch them.
- `Class_005f0504.h` (0xbb0; 4 confirmed, 35 provisional): the manager's +0x4 member (`Handles04` in
  accepted code), its handle registry and file/path service. Allocated inside the manager constructor
  (`push 0xbb0` at 0x0044a372 + ctor 0x0044ed00), deleted through its own slot 0 inside the manager
  destructor. Three 0xc-byte-record slot pools (+0xb90/+0xb94/+0xba8, cap 0x400 each, "last freed" sentinels
  +0xb98/+0xb9c/+0xbac), two scratch blocks (+0x24 0x26000, +0x28 0x2a000), a dword table +0x2c (cap +0x44),
  drive letter + working-directory paths at +0x48/+0x4b and four more path buffers. The accepted unlink
  0x0044f350 confirms +0xb80/+0xb90/+0xb98; the accepted slot 0 (0x0044ef20) confirms the vtable. Methods
  0x00451b20 / 0x00451bb0 / 0x00451c90 (all todo) are the menu<->game transition re-init passes called from
  0x00498220 and 0x00495f00.
- `Class_005f04b8_members.h`: the two 8-byte pending-record layouts (`PendingRenderState_005f04b8`
  `{value, state}`, `PendingStageState_005f04b8` `{value, stage, type}`), matching the `Queued`/`Pending`/
  `Entry` structs the accepted files declared.

Sizes are the `HeapAlloc(GetProcessHeap(), 0, n)` requests at 0x00498251 and 0x0044a372. No string names
either class; names stay `Class_<vtable>` (AGENTS.md rule 8) and `docs/names/classes.in.tsv` gained the
class/ctor/dtor/deleting-dtor rows for both. Same extractor caveat as session 29, wider: the confirmed marks
cite accepted uses that `laptop_class_scan.py` does not tie to the class — the accepted methods declare
per-offset `Unknown_*` structs and the global users declare per-file wrappers — so `laptop_class_status.py`
re-derives all 30 confirmed fields as provisional if re-run (the headers carry the caveat note).

Adoption family `device_manager` (new): 0 files, 0 accesses — every accepted user goes through its own
per-file struct, so there is nothing to convert until the headers are adopted. Layout check: both headers
plus `Class_005f04b8_members.h` OK (full run clean).

## The zero-open vtables (session 32)

L10's tail. The eleven zero-open, no-header vtables the ranker (`tools/laptop_r2_rank.py`) still listed. Ten
headers; the three secondary vtables 0x005f0e34 / 0x005f0eb4 / 0x005f0f00 keep none — they are the +0xc
subobject tables of 0x005f0e3c (adopted), 0x005f0ebc and 0x005f0f08 (below). Every member of every cluster
is accepted, so each layout is evidenced end to end.

- `RenderTextureManager.h` (0x114; 13 confirmed): **the first named R2 class.** The memory-section tag
  "Render texture manager" (0x0064a02c, pushed to 0x0046b080) wraps exactly the `push 0x114` HeapAlloc and
  the `call 0x0045df90` in 0x00495c30 — the CReflectedScene precedent, so the name is **medium**. The
  instance is the global 0x00a51f9c that GP4PP's Assets.cpp dereferences as a "valid dynamic address". The
  ctor takes the device-state manager (`Class_005f04b8`, the global 0x00a4dc28 — a typed pointer field,
  the first cross-reference between two proposed headers of this region) and builds a tile grid over the
  backbuffer: +0x108/+0x10c = size >> 5 (0x14/0x0f on GetBackBuffer failure), +0x110 = a zeroed
  w*h byte grid, plus an eight-entry 0x1c-record pool at +0xc and a cap*0x20 table at +0x14.
- `Class_005f04e8.h` (0x8c; 3 confirmed, 2 provisional): a named-transform record — element of the array
  the loader 0x00456190 (todo) builds at the owner's +0x1d8. A 0x40-byte name block at +0x48 (last byte
  forced 0), the owner at +0x88, a parser dword at +0x4, the 4x4 at +0x8 (identity). `name_48`/`owner_88`
  are provisional: their only writes are the todo loader's.
- `Class_005f05c8.h` (0x54; 6 confirmed): the same transform-record shape at the owner's +0x1e0, filled by
  the **accepted** loader 0x00455d50 — owner +0x4, three parser dwords +0x8/+0xc/+0x10, the 4x4 +0x14.
- `Class_005f05bc.h` (0x34; 5 confirmed): an element of the owner's +0x1b4 array; a *view* — +0x4 the
  owner, +0x8 the owner's +0x1b8 seven-parallel-arrays block, +0xc its own index, +0x18 an owned block the
  dtor frees. The accepted method 0x0045afc0 (ret 0xc, named `Init` at low) sets the three and tail-calls
  0x0045ad10, which writes the element's slots in the seven arrays.
- `Class_005f0580.h` / `Class_005f0584.h` / `Class_005f0588.h` (0xc / 0x10 / 0x14; all confirmed): three
  parser-owned containers among the 0x0045axxx script readers. +0x4 is a node chain the dtors free through
  node+0x44 (0x005f0580) or node+0x68 (0x005f0584), or a single freed block (0x005f0588). No construction
  site is known — dead code or inlined member construction; the sizes are lower bounds except
  0x005f0588's 0x14 (highest store +0x12).
- `Class_005f0f48.h` (0x150 inferred; 5 confirmed): a scoped guard — the ctor (0x004d4f20, ret 4) saves
  the target's +0x70 byte at +0xe and zeroes it (0x005a9d80 / 0x005a9d70 are its get/set); the dtor
  restores it and, when +0x131 is set, runs the target's slot+0x74 then slot+0x18(1). Both callers
  (0x00509ca0, 0x00509d80) build it on the stack in 0x158-byte frames with the target
  [[0x00b1d3d8]+0x04]+0x238.
- `Class_005f0ebc.h` (0x84; 7 confirmed) and `Class_005f0f08.h` (0x78; 4 confirmed): the two
  `Class_005f0f38`-derived classes session 29 left without headers ("keep none") because their ctors/dtors
  were still todo; all are accepted now, so the family is 12 of 13 headers. 0x005f0e3c was adopted by the
  desktop directly (`include/gp4/types/Class_005f0e3c.h`). 0x005f0ebc stores a flag, a deletable child
  +0x6c, an arg and a 0..2 `seed_078` (`(0x005a7a60() & 0xffff) % 3`); 0x005f0f08 composes a
  Class_005f0cc4, a Class_005f0e54 and a Class_005f0e18 as children and registers each through
  0x004d4b50.

Adoption families: `loader_records` (new: the three records + the three containers; 15 files, 61 accesses,
0 mismatches), `render_texture` (new; 2 files, 19 accesses), `scoped_guards` (new; 3 files, 13 accesses),
`sound_objects` extended (24 files, 153 accesses, 0 mismatches). `tools/laptop_vtable_coverage.py` gained
the scan-name mapping `V0x005f05f0 -> RenderTextureManager`; coverage 72 -> 82 covered, 26 game vtables
left. Layout check: all 96 headers OK.

Same extractor-gap caveat as sessions 29/31: fields evidenced through callers the scan does not tie (the
todo loader 0x00456190 for `name_48`/`owner_88`, the accepted 0x0045afc0 for `aux_08`/`index_0c`, the
0x00509ca0/0x00509d80 frames for the guard) are cited by hand; `laptop_class_status.py` prints them
provisional if re-run.

## The sample-bank cluster (session 36)

The last three headerless families with open work in `laptop_r2_rank.py --all`; they turn out to be one
subsystem — GP4's sample-bank codec — evidenced end to end by the fourccs and the "Sample Bank" title.

- `SampleBank.h` (0x10; 4 confirmed): the in-memory bank behind vtable **0x005f9e88** — count + two
  SlotTables of the same capacity (+0x8 index -> voice; +0xc unused by the accepted methods, the likely
  name -> voice map). Entries are the 0xb0 voices below. Name **medium**: the save writes the fixed
  0x20-byte title "Sample Bank" (0x009ed56c) into the "head" section.
- `Class_005f9e74.h` (0x8; 2 confirmed): the file codec, a stack local in **GPAudio**'s slot 1
  (0x004d77e0). Load 0x005b0f10 (todo) checks "HIAS"/"samb"/"head" + big-endian version >= 0xa and news a
  voice per "samh" or "gsmh" record; save 0x005b1540 (todo, slot 1) writes the same chunks. +0x4 is the
  bank, extracted through the getter 0x005b17a0 before the codec is destroyed.
- `Class_005f9c08.h` (0xb0; 45 confirmed, 2 declared, 1 provisional): **the voice** of
  `voice_005aaf70.json` — sound object at +0x1c (CAAudioDriverDX8EAX*, the `sound_005f9eb8` layout),
  channel +0x54 (0xffff = none), state +0x56, the five labelled parameters ("A - Enable/Play" ..
  "E - Priority") in a VoiceSlotTable at +0x14, and the owned "samd" block at +0xa8. Primary vtable
  0x005f9c08 (1 slot, the deleting dtor 0x005aa470); secondary interface **0x005f9c00** at +0xc (slot 0
  0x005aabd0 todo — the family's one open method; slot 1 the 0x005ab4b0 adjustor). Base chain
  0x005ac6b0 -> 0x005ab660 -> 0x005aa160: session 16 deferred this header until ctor 0x005aa160 was
  accepted, which it now is. Name stays low ("voice" is the project's name, not a string's).

Coverage 88 -> 91 (game vtables left 20 -> 17; the families left without a header have no open methods
except the +0xc-slot 0x005aabd0, covered by Class_005f9c08.h). `laptop_vtable_coverage.py` gained the
mapping `Class_005f9e88 -> SampleBank`. Layout check: all 103 headers OK.

## Not done yet

- The flag fields of `CarDynamicData.h` and `TrackSector.h` stay plain integers, with the GP4PP type named in the
  comment. Their bit-level enums are in `GP4PPFlags.h` (session 22, below), which neither header includes yet.
- The R1 role-named bases that the tracer could not tie (231 (function, register) pairs, most
  stopped at a call it cannot prove preserves the register) stay out of the evidence.

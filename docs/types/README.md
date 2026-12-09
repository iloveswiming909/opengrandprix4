# Proposed shared types (laptop, C3)

These are drafts. Nothing here is compiled on the laptop. The desktop's first compile of each
header proves its layout (every named field has a `static_assert(offsetof(...))`, plus a `sizeof`
assert). Until then, `tools/laptop_check_layout.py` recomputes every offset from the field types and
`pad_` sizes and checks them against the comments and asserts.

| Type | Header | Size | Confirmed | Probable | Partial | Declared | Provisional | GP4PP placeholders left as padding | Accepted functions that would switch | Open conflicts |
|---|---|---|---|---|---|---|---|---|---|---|
| `CarDynamicData` | `include/gp4/types/proposed/CarDynamicData.h` | 0x41c (stride confirmed) | 212 | 45 | 8 | 10 | 31 | 67 fields | 266 (e.g. 0x00402db6, 0x004035c3, 0x00408359, 0x00444419) | 0x70 snapshot noted; 11 straddles, 300 narrower reads |
| `TrackSector` | `include/gp4/types/proposed/TrackSector.h` | 0x160 (stride confirmed) | 35 | 11 | 4 | 6 | 32 | 108 fields | 69 (e.g. 0x00402db6, 0x00405e6e, 0x00405efa, 0x004094e3) | 5 straddles, 38 narrower reads |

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
| `FontManager` + `FontNode` | `FontManager.h` | 0x10 (ctor zeroes 4 dwords; next global 0x00b2ec38); node 0x21518 | instance 0x00b2ec28; "Fonts\\", ".gpf" | 5/0/0/1 | 3 / 6 |
| `CAAudioDriverDX8EAX` (3 classes, 1 object) | `CAAudioDriverDX8EAX.h` | 0x290 (`push 0x290` before ctor 0x005ac7a0 in 0x004d5140) | vtables 0x005f9a40 → 0x005f9eb8 → 0x005f9c80; ctors 0x005a7f80, 0x005b2b70, 0x005ac7a0; name from the string "CAAudioDriverDX8EAX::GetEAXAvailablity" (bases unnamed) | 26/0/3/5 + 1 partial | 90 / 105 slots accepted |
| `ResourceCache` + `ResourceRecord` | `ResourceCache.h` | 0x218 (getters' `ptr[0x218]`; next global 0x00b2e7c8); record 0x2c | instance 0x00b2e5b0; name provisional | 8/0/1/0 + 1 partial | 5 / 10 |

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
| `tools/laptop_trace_bases.py` | `traced-bases.tsv`: for each register-passed `car`/`seg`/`segment` base, the caller chain that loads it from a traced origin, or where the walk stopped (CarDynamicData: 85 of 119 traced; sectors: 8 of 19). It reads GP4.exe and the frozen ledger copy (call edges, extents) read-only. |
| `tools/laptop_gen_gp4pp_type.py` | a header from a GP4PP struct plus the evidence; rewrites its own section of `conflicts.md` and `summary.json` |
| `tools/laptop_check_layout.py` | offset, pad, assert and status check for every proposed header |
| `tools/laptop_class_status.py` | re-derives the status words of the hand-written R5 class headers from `build/types/classes/*.json` (rerun `laptop_class_scan.py` first) |

Regenerate (the commands used for the current headers; the first one rebuilds the gitignored
`build/types/field-usage.tsv` that the others read):

    python tools/laptop_field_usage.py --groups
    python tools/laptop_trace_bases.py
    python tools/laptop_gen_gp4pp_type.py CarDynamicData --stride 0x41c --group g:0x0066fef0 \
      --group name:R1:car --group name:R3:car --group g:0x00679d30 \
      --struct-re 'Unknown_0066fef0|_Car$' --forward TrackSector \
      --stride-evidence '0x00408359 and 0x00445267 step the 0x0066fef0 array by 0x41c'
    python tools/laptop_gen_gp4pp_type.py TrackSector --stride 0x160 \
      --group g:0x00866ec0 --group g:0x00866ecc --group g:0x00866ed0 --group g:0x00866ed4 \
      --group g:0x00866ef0 --group g:0x00866ef8 --group g:0x00866f00 --group g:0x00866f04 \
      --group g:0x00866f08 --group name:R1:seg --group name:R1:segment \
      --origin-re '^GP4_FIELD\((uint8_t\*|uint32_t),(car|rec|record),0x(1c|1b8)\)' \
      --struct-re 'Segment|Sector' \
      --stride-evidence 'accepted code steps records by 0x160 (e.g. GP4_GLOBAL(uint32_t,0x00866ef8)-0x160)'
    python tools/laptop_class_status.py   # after laptop_class_scan.py for each class
    python tools/laptop_check_layout.py

## Superseded layouts

Proposals only; `specs/` is not edited from the laptop.

| specs/layouts file | Replaced by | Note |
|---|---|---|
| `sndeng_005ac7a0.json`, `sound_005f9eb8.json` | `CAAudioDriverDX8EAX.h` | the same 0x290-byte object seen from two classes; the header has 35 named fields, against the specs' 17 and 6 |
| `oc_005b4480.json` | `SlotTable.h` (layout) | the 16-byte sound-system member with vtable 0x005fa094 is a SlotTable subclass; the spec's random +4/+8/+0xc would become count/capacity/values/tags |

No layout file exists yet for the FontManager, ResourceCache or VoiceSlotTable objects. Their
methods use inline `ptr[...]` specs in `GP4_IMPL`.

## Not done yet

- More R5 classes. Split by constructor stores, the next vtables are a family of seven 29-slot
  tables (0x005fa374, 0x005fa3e8, 0x005fa45c, 0x005fa4d0, 0x005fa544, 0x005fa5b8, 0x005fa62c;
  26-29 accepted each), then 0x005fa6b0, 0x005fa850, 0x005faacc, 0x005faa50 and 0x005fa754 (31
  slots each). The split list is in `build/types/classes/_vtables_split.json`; the README of the
  next session should regenerate it.
- GP4PP's flag types (`CarPartsFlags`, `SegPitFlags`, ...) are reduced to plain integers with the
  GP4PP type named in the comment. Bit-level enums are a follow-up.
- The R1 groups `record`, `rec`, `body`, `self` and `other` match GP4PP's car widths at 63 to 88%.
  They are probably cars in many files, but they are not counted as evidence until each is tied
  to a car base.

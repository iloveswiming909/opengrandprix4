# Proposed shared types (laptop, C3)

These are drafts. Nothing here is compiled on the laptop. The desktop's first compile of each
header proves its layout (every named field has a `static_assert(offsetof(...))`, plus a `sizeof`
assert). Until then, `tools/laptop_check_layout.py` recomputes every offset from the field types and
`pad_` sizes and checks them against the comments and asserts.

| Type | Header | Size | Confirmed | Probable | Partial | Provisional | GP4PP placeholders left as padding | Accepted functions that would switch | Open conflicts |
|---|---|---|---|---|---|---|---|---|---|
| `CarDynamicData` | `include/gp4/types/proposed/CarDynamicData.h` | 0x41c (stride confirmed) | 187 | 26 | 4 | 69 | 88 fields | 259 (e.g. 0x00402db6, 0x004035c3, 0x00408359, 0x00444419) | 0x9c width (unruled); 0x70 snapshot noted; 119 narrower reads |
| `TrackSector` | `include/gp4/types/proposed/TrackSector.h` | 0x160 (stride confirmed) | 27 | 8 | 2 | 44 | 115 fields | 62 (e.g. 0x00402db6, 0x00405e6e, 0x00405efa, 0x004094e3) | 15 narrower reads |

The owner's rulings of 2026-12-08 (0x58 rename, widened straddles, pitFlags, the evidence rule)
are in `rulings.json` and the generator applies them. Before the rulings the counts were 206/11/69
and 36/2/44: the evidence rule moved 26 + 8 fields from confirmed to probable. Widening absorbed 17
single-byte GP4PP placeholders, so the CarDynamicData field count changed too.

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
- **provisional**: named by a community source (GP4PP) and not yet seen in accepted code.
- GP4PP placeholders (`field_0x...`) that no accepted code touches are left as `pad_<off>`. Their
  types are not guessed. A placeholder read with an exact width becomes `unk_<off>` (confirmed).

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
    python tools/laptop_check_layout.py

## Superseded layouts

None yet. The R5 class headers come next (see `docs/LAPTOP-TASKS.md`). When one replaces a
`specs/layouts/` file, it will be listed here.

## Not done yet

- The R5 classes behind the vtables (`docs/t3/vtables.json`, `docs/t3/boundaries-r5.json`): the
  font manager 0x00b2ec28, the resource cache 0x00b2e5b0, the voice manager (vtable 0x5f9c4c).
- GP4PP's flag types (`CarPartsFlags`, `SegPitFlags`, ...) are reduced to plain integers with the
  GP4PP type named in the comment. Bit-level enums are a follow-up.
- The R1 groups `record`, `rec`, `body`, `self` and `other` match GP4PP's car widths at 63 to 88%.
  They are probably cars in many files, but they are not counted as evidence until each is tied
  to a car base.

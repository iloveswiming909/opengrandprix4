# Type conflicts (open)

Generated sections are rewritten by tools/laptop_gen_gp4pp_type.py; hand-written sections stay.

## Settled by the owner (2026-12-08; applied through `rulings.json`)

- **CarDynamicData 0x058/0x05a/0x05c** are `massCentroidX/Y/Z` (GP4PP: `extCameraPosX/Z/Y`). Writers:
  0x00444419 (from 0x0062a064..6c) and 0x004094e3 (defaults from 0x0060135c..64). No accepted
  function reads car+0x58..0x5c through a car base. The uint16 readers at +0x58 that exist belong to
  other objects (0x00444008 uses the object at 0x00854414, and 0x0053bc07 a menu item), so no camera
  code reads the slot.
- **Straddles widened**: uint32_t at 0x254, 0x258, 0x290, 0x29c and 0x2a8; uint16_t at 0x182;
  int16_t at 0x296. GP4PP's byte split is noted in each comment. Under the evidence rule below,
  0x258 (0x00432b7e) and 0x29c (0x0042fb30) are **probable**, not confirmed: the ledger has no direct
  call edge to 0x00432b7e, and the tracer's walk back from the callers of 0x0042fb30 stops at a call
  (0x00430aef) that it cannot prove preserves esi.
- **CarDynamicData 0x070 currentLap stays uint8_t.** 0x00516792 does `mov esi,[0x679d30]; mov
  eax,[esi+0x70]; mov [0xa69880],eax` (then +0x28 into 0x00a6987c). That is a 4-byte snapshot of
  currentLap, flags_0x71, currentGear and teamIndex. Every other access to 0x70..0x73 is per byte.
  The row stays in the generated table below as the only known straddle at 0x70.
- **TrackSector pitFlags** is uint16_t at 0x48 plus `pad_04a[0x2]` ("GP4PP: 4 bytes, SegPitFlags").
  It stays partial: the only word access (0x00559c37) is through a `multi|` base (the sector
  pointer 0x00866ef8 or the one before it), which is not counted.
- **Evidence rule**: "confirmed" needs the base's origin traced. A base that the worker only named
  car/seg/segment makes the field "probable". 0x0041cde4 and 0x004265a9 are no longer TrackSector
  evidence. Note: `tools/laptop_trace_bases.py` does find edi = [car+0x1c] at the entry of
  0x0041cde4 (through 0x00418138, then 0x00435b61). So the "beyond" rows probably come from edi
  being reassigned inside the function, not from a wrong base at entry. It stays excluded.

## Still open

- **CarDynamicData 0x09c pitLaneState** (GP4PP: 1 byte, CarPitLaneState) is read and written as
  uint16_t by 0x0043e26c. This case was not in the ruling list.
- **Narrower reads** (the generated tables): 119 CarDynamicData and 15 TrackSector accesses read
  part of a GP4PP field (the high word of a 16.16 value, or the low byte of flags). These are not
  conflicts in layout, so the fields keep the GP4PP width.
- **R1 groups record/rec/body/self/other** are still not evidence. The tracer handles any register
  base, so they could be tied to the car the same way in a later pass.

<!-- BEGIN CarDynamicData (generated) -->
## CarDynamicData: accepted code vs GP4PP widths

122 accesses: narrower 119, straddle 3; 0 accesses beyond 0x41c on the same bases (other objects or a larger record).

| kind | GP4PP field | accepted access | functions |
|---|---|---|---|
| straddle | 0x070 uint8_t currentLap (1 B) | uint32_t @0x70 | 0x00516792 (r) |
| straddle | 0x09c CarPitLaneState pitLaneState (1 B) | uint16_t @0x9c | 0x0043e26c (rw) |
| narrower | 0x000 int32_t posX (4 B) | uint16_t @0x0 | 0x0052566e (r) |
| narrower | 0x004 int32_t posY (4 B) | int16_t @0x6 | 0x0052659d (r) |
| narrower | 0x00c int32_t angleZ (4 B) | uint16_t @0xe | 0x004094e3 (w), 0x0040f6d0 (rw), 0x0041416e (r), 0x0041464c (r) +11 |
| narrower | 0x010 int32_t angleX (4 B) | uint16_t @0x12 | 0x004094e3 (w) |
| narrower | 0x014 int32_t angleY (4 B) | uint16_t @0x16 | 0x004094e3 (w) |
| narrower | 0x066 uint16_t segNrDist_0x066 (2 B) | int8_t @0x67 | 0x0043b482 (r) |
| narrower | 0x098 int32_t speed (4 B) | uint16_t @0x9a | 0x00413ea0 (r), 0x0041416e (r), 0x0041464c (r), 0x004147d6 (r) +6 |
| narrower | 0x098 int32_t speed (4 B) | int16_t @0x9a | 0x0041e500 (r), 0x004205a0 (r), 0x00426b30 (r), 0x00428a53 (r) +7 |
| narrower | 0x0a4 int32_t speedX (4 B) | uint16_t @0xa6 | 0x00437a74 (rw) |
| narrower | 0x0a8 int32_t speedY (4 B) | uint16_t @0xaa | 0x00437a74 (rw) |
| narrower | 0x0bc uint32_t field_0x0BC (4 B) | uint16_t @0xbc | 0x004266dc (w) |
| narrower | 0x0bc uint32_t field_0x0BC (4 B) | uint16_t @0xbe | 0x004266dc (w) |
| narrower | 0x0ca uint16_t field_0x0CA (2 B) | uint8_t @0xca | 0x0041e500 (rw), 0x0042ecbf (rw), 0x0042f16d (rw), 0x00430ddd (r) |
| narrower | 0x0ca uint16_t field_0x0CA (2 B) | uint8_t @0xcb | 0x00430ddd (rw) |
| narrower | 0x148 uint32_t field_0x148 (4 B) | uint16_t @0x148 | 0x0040db6c (rw) |
| narrower | 0x148 uint32_t field_0x148 (4 B) | uint16_t @0x14a | 0x0040db6c (w) |
| narrower | 0x14c uint32_t field_0x14C (4 B) | uint16_t @0x14c | 0x0040db6c (rw) |
| narrower | 0x14c uint32_t field_0x14C (4 B) | uint16_t @0x14e | 0x0040db6c (w) |
| narrower | 0x21c uint16_t field_0x21C (2 B) | uint8_t @0x21c | 0x0041e500 (rw), 0x00420a21 (r), 0x00420bf9 (rw) |
| narrower | 0x21c uint16_t field_0x21C (2 B) | uint8_t @0x21d | 0x0042e5bf (r) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | uint32_t @0x2ec | 0x0041d645 (r), 0x00420a21 (rw) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | uint32_t @0x2f0 | 0x00420a21 (rw) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | uint32_t @0x2f4 | 0x0041d645 (r), 0x00420a21 (rw) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | uint32_t @0x2f8 | 0x0041d645 (r), 0x00420a21 (rw) |
<!-- END CarDynamicData (generated) -->

<!-- BEGIN TrackSector (generated) -->
## TrackSector: accepted code vs GP4PP widths

15 accesses: narrower 15; 2 accesses beyond 0x160 on the same bases (other objects or a larger record).

| kind | GP4PP field | accepted access | functions |
|---|---|---|---|
| narrower | 0x01a uint16_t nr (2 B) | uint8_t @0x1b | 0x0043552d (r) |
| narrower | 0x02c uint32_t flagsTexture (4 B) | uint16_t @0x2c | 0x00559b91 (a) |
| narrower | 0x034 uint32_t flags34 (4 B) | uint8_t @0x34 | 0x0055aae1 (rw) |
| narrower | 0x048 uint16_t pitFlags (2 B) | uint8_t @0x48 | 0x00405e6e (r), 0x00414cc2 (r), 0x00558d9b (r), 0x00559591 (rw) +2 |
| narrower | 0x0a6 uint16_t field_0x0A6 (2 B) | uint8_t @0xa6 | 0x00559591 (rw) |

Beyond the record: 0x160 x1, 0x162 x1
<!-- END TrackSector (generated) -->

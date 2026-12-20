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
  The row stays in the generated table below, now as kind `multi-field` (straddle rule, 2026-12-10).
- **TrackSector pitFlags** is uint16_t at 0x48 plus `pad_04a[0x2]` ("GP4PP: 4 bytes, SegPitFlags").
  It stays partial: the only word access (0x00559c37) is through a `multi|` base (the sector
  pointer 0x00866ef8 or the one before it), which is not counted.
- **Evidence rule**: "confirmed" needs the base's origin traced. A base that the worker only named
  car/seg/segment makes the field "probable". 0x0041cde4 and 0x004265a9 are no longer TrackSector
  evidence. Note: `tools/laptop_trace_bases.py` does find edi = [car+0x1c] at the entry of
  0x0041cde4 (through 0x00418138, then 0x00435b61). So the "beyond" rows probably come from edi
  being reassigned inside the function, not from a wrong base at entry. It stays excluded.

- **CarDynamicData 0x09c pitLaneState** (2026-12-09): widened to uint16_t like the other
  straddles (0x0043e26c reads and writes it as uint16_t). Status from the tracer: probable, since
  0x0043e26c's base is untraced; the byte accesses (0x00405e6e, 0x00405efa, ...) are now narrower reads.
- **0x258, 0x29c** (2026-12-09): no status by ruling; they stay probable on the evidence.

## Settled by the owner (2026-12-10): the straddle rule

**Rule.** Widen a field when the narrower layout is only a GP4PP placeholder, or when no other
accepted code uses those offsets at the narrower width. When accepted code does use the narrower
fields, the wide access is a **multi-field access**: it is noted in the field comment and listed
below as kind `multi-field`, and the layout does not change. A widened field whose every write
stores the same constant is marked "initialiser". Applied through `rulings.json` (`retype`,
`multi_field`).

Every straddle in the tables before this session (CarDynamicData 12 rows, TrackSector 3):

| type | offset | access | functions | narrower users of the covered bytes | result |
|---|---|---|---|---|---|
| CarDynamicData | 0x1a8 | uint32_t | 0x00420c87 (rw), 0x00420d3f (rw) | none | widened to uint32_t |
| CarDynamicData | 0x1f8 | uint32_t | 0x00428fd3 (w, stores 0) | none | widened to uint32_t, initialiser |
| CarDynamicData | 0x248 | int16_t | 0x00428bea (rw) | none | widened to int16_t |
| CarDynamicData | 0x2a4 | uint32_t | 0x004350f1 (rw) | none | widened to uint32_t (owner) |
| CarDynamicData | 0x2bc, 0x2c0, 0x2c4, 0x2c8 | int32_t | 0x0041062a (w; computed values or 0, not one constant) | none | widened to int32_t (owner) |
| CarDynamicData | 0x070 | uint32_t | 0x00516792 (r) | 0x70..0x73 as bytes: 12 + 39 + 13 + 6 functions | multi-field (ruled 2026-12-08) |
| CarDynamicData | 0x11c | uint32_t | 0x00425bed (r) | +0x11c as a word: 8 functions | multi-field (owner) |
| CarDynamicData | 0x11e | uint32_t | 0x00425bed (r) | +0x11e as a word: 8; gear_0x121 as a byte: 2 | multi-field (owner) |
| CarDynamicData | 0x000 | uint8_t[0x62] | 0x0043190d | - | **not a straddle**: `car->Unknown00[0xe5]` is a byte read at +0xe5 through a padding array. `tools/laptop_field_usage.py` now resolves a constant index into a per-file array member to the element's offset and type |
| TrackSector | 0x15c | uint16_t | 0x00440474 (rw) | none | widened to uint16_t |
| TrackSector | 0x000 | uint32_t | 0x00431ffb (r) | angleZ: 13; angleXChase: 5 | multi-field |
| TrackSector | 0x004 | uint32_t | 0x00431ffb (r) | posX: 4; posZ: 1 | multi-field |

Counts: **9 fields widened** (CarDynamicData 8, TrackSector 1), **5 multi-field accesses** kept
(CarDynamicData 3, TrackSector 2), **1 misread** removed (CarDynamicData 0x000), **0 left open**.

## Still open

- **Narrower reads** (the generated tables): 425 CarDynamicData and 38 TrackSector accesses read
  part of a GP4PP field (the high word of a 16.16 value, the low byte of flags, or one element of a
  per-wheel `WheelsD`). These are not conflicts in layout, so the fields keep the GP4PP width.
- No straddle is left in either table.

<!-- BEGIN CarDynamicData (generated) -->
## CarDynamicData: accepted code vs GP4PP widths

698 accesses: multi-field 7, narrower 674, straddle 7, width 10; 16 accesses beyond 0x41c on the same bases (other objects or a larger record).

| kind | GP4PP field | accepted access | functions |
|---|---|---|---|
| straddle | 0x070 uint8_t currentLap (1 B) | uint32_t @0x70 | 0x00443db0 (r) |
| straddle | 0x080 CarDamageFlags1 flagsDamage1 (1 B) | uint32_t @0x80 | 0x00516399 (a) |
| straddle | 0x0a0 uint16_t field_0x0A0 (2 B) | uint32_t @0xa0 | 0x00516399 (r) |
| straddle | 0x0b0 uint16_t field_0x0B0 (2 B) | uint32_t @0xb0 | 0x00516399 (a) |
| straddle | 0x0e0 uint16_t field_0x0E0 (2 B) | uint32_t @0xe0 | 0x00516399 (r) |
| straddle | 0x100 uint16_t field_0x100 (2 B) | uint32_t @0x100 | 0x00425027 (r) |
| straddle | 0x268 uint8_t field_0x268 (1 B) | int16_t @0x268 | 0x0041b852 (r) |
| multi-field | 0x000 int32_t posX (4 B) | uint32_t[0x107] @0x0 | 0x00409162 (w) |
| multi-field | 0x070 uint8_t currentLap (1 B) | uint32_t @0x70 | 0x00516792 (r) |
| multi-field | 0x11c uint16_t field_0x11C (2 B) | uint32_t @0x11c | 0x00425bed (r) |
| multi-field | 0x11e uint16_t field_0x11E (2 B) | uint32_t @0x11e | 0x00425bed (r) |
| multi-field | 0x198 uint8_t numScheduledPitstops (1 B) | uint8_t[0x100] @0x198 | 0x0043c36e (r) |
| multi-field | 0x1c6 uint8_t gearRatios (7 B) | uint8_t[127] @0x1c6 | 0x0041bb36 (r) |
| width | 0x000 int32_t posX (4 B) | uint8_t[?] @0x0 | 0x004036ca (r), 0x00408659 (r), 0x0040b2a1 (w), 0x00413ea0 (r) +2 |
| width | 0x000 int32_t posX (4 B) | Unknown_0041f1c1_Esi[?] @0x0 | 0x0041f1c1 (r) |
| width | 0x000 int32_t posX (4 B) | const Unknown_00433d52[?] @0x0 | 0x00433d52 (r) |
| width | 0x000 int32_t posX (4 B) | const uint8_t[?] @0x0 | 0x0043b83d (r) |
| narrower | 0x000 int32_t posX (4 B) | uint16_t @0x2 | 0x0040435d (r) |
| narrower | 0x000 int32_t posX (4 B) | uint16_t @0x0 | 0x0040435d (r), 0x0052566e (r) |
| narrower | 0x000 int32_t posX (4 B) | uint8_t @0x1 | 0x0043bee0 (r) |
| narrower | 0x000 int32_t posX (4 B) | uint8_t @0x3 | 0x0043bee0 (r) |
| narrower | 0x000 int32_t posX (4 B) | uint8_t @0x0 | 0x0043bee0 (r) |
| narrower | 0x000 int32_t posX (4 B) | const uint8_t @0x0 | 0x004086bc (r) |
| narrower | 0x004 int32_t posY (4 B) | uint16_t @0x6 | 0x0040435d (r) |
| narrower | 0x004 int32_t posY (4 B) | uint16_t @0x4 | 0x0040435d (r) |
| narrower | 0x004 int32_t posY (4 B) | uint8_t @0x4 | 0x0043bee0 (r) |
| narrower | 0x004 int32_t posY (4 B) | int16_t @0x6 | 0x0052659d (r) |
| narrower | 0x00c int32_t angleZ (4 B) | uint16_t @0xe | 0x00402db6 (r), 0x004094e3 (w), 0x0040f6d0 (rw), 0x0040f794 (a) +26 |
| narrower | 0x00c int32_t angleZ (4 B) | int16_t @0xe | 0x00411109 (r), 0x004133e8 (r), 0x00413666 (r), 0x004136b1 (r) +8 |
| narrower | 0x010 int32_t angleX (4 B) | uint16_t @0x12 | 0x00409456 (w), 0x004094e3 (w) |
| narrower | 0x014 int32_t angleY (4 B) | uint16_t @0x16 | 0x00409456 (w), 0x004094e3 (w) |
| narrower | 0x014 int32_t angleY (4 B) | int16_t @0x16 | 0x0043aed0 (r) |
| narrower | 0x038 uint32_t timePrevBest (4 B) | uint16_t @0x38 | 0x00413064 (r), 0x00414562 (r) |
| narrower | 0x048 uint32_t field_0x048 (4 B) | int16_t @0x48 | 0x00402f8a (r) |
| narrower | 0x064 uint16_t carHeight (2 B) | const uint8_t @0x64 | 0x00442f34 (r) |
| narrower | 0x066 uint16_t segNrDist_0x066 (2 B) | uint8_t @0x67 | 0x00408d6d (r), 0x00409467 (r), 0x004094e3 (r) |
| narrower | 0x066 uint16_t segNrDist_0x066 (2 B) | int8_t @0x67 | 0x0043b482 (r), 0x0043b51c (r) |
| narrower | 0x098 int32_t speed (4 B) | int16_t @0x9a | 0x00402fcd (r), 0x0040304d (r), 0x0040e9ac (r), 0x00411109 (r) +50 |
| narrower | 0x098 int32_t speed (4 B) | uint16_t @0x9a | 0x0040f19d (r), 0x00413dd5 (r), 0x00413ea0 (r), 0x00413fb0 (r) +23 |
| narrower | 0x09c uint16_t pitLaneState (2 B) | uint8_t @0x9c | 0x0040312c (r), 0x00405e6e (rw), 0x00405efa (rw), 0x00409416 (r) +49 |
| narrower | 0x09c uint16_t pitLaneState (2 B) | const uint8_t @0x9c | 0x0040dc8a (r), 0x00426fa5 (r), 0x0042e494 (r) |
| narrower | 0x09c uint16_t pitLaneState (2 B) | uint8_t @0x9d | 0x004155c7 (r), 0x004266dc (rw), 0x00428efb (rrw), 0x00428fd3 (rw) +1 |
| narrower | 0x0a4 int32_t speedX (4 B) | uint16_t @0xa6 | 0x00437a74 (rw) |
| narrower | 0x0a8 int32_t speedY (4 B) | uint16_t @0xaa | 0x00437a74 (rw) |
| narrower | 0x0bc uint32_t field_0x0BC (4 B) | uint16_t @0xbc | 0x004266dc (w), 0x00429fcd (w) |
| narrower | 0x0bc uint32_t field_0x0BC (4 B) | uint16_t @0xbe | 0x004266dc (w), 0x00429fcd (w) |
| narrower | 0x0c6 uint16_t field_0x0C6 (2 B) | uint8_t @0xc6 | 0x0042dfd2 (r), 0x0042f8bf (w) |
| narrower | 0x0ca uint16_t field_0x0CA (2 B) | uint8_t @0xca | 0x004136b1 (r), 0x00414f29 (r), 0x0041e500 (rw), 0x004257c9 (r) +10 |
| narrower | 0x0ca uint16_t field_0x0CA (2 B) | uint8_t @0xcb | 0x00412af5 (r), 0x004136b1 (r), 0x00414f29 (r), 0x004257c9 (r) +10 |
| narrower | 0x148 uint32_t field_0x148 (4 B) | uint16_t @0x148 | 0x0040db6c (rw) |
| narrower | 0x148 uint32_t field_0x148 (4 B) | uint16_t @0x14a | 0x0040db6c (w) |
| narrower | 0x14c uint32_t field_0x14C (4 B) | uint16_t @0x14c | 0x0040db6c (rw) |
| narrower | 0x14c uint32_t field_0x14C (4 B) | uint16_t @0x14e | 0x0040db6c (w) |
| narrower | 0x188 WheelsD wheelsD_0x188 (16 B) | uint16_t @0x188 | 0x00415cef (r) |
| narrower | 0x188 WheelsD wheelsD_0x188 (16 B) | uint32_t @0x188 | 0x004413b7 (w), 0x004414a8 (r) |
| narrower | 0x188 WheelsD wheelsD_0x188 (16 B) | uint32_t @0x18c | 0x004413b7 (w), 0x004414a8 (r) |
| narrower | 0x188 WheelsD wheelsD_0x188 (16 B) | uint32_t @0x190 | 0x004413b7 (w), 0x004414a8 (r) |
| narrower | 0x188 WheelsD wheelsD_0x188 (16 B) | uint32_t @0x194 | 0x004413b7 (w), 0x004414a8 (r) |
| narrower | 0x1a0 uint32_t field_0x1A0 (4 B) | int16_t @0x1a0 | 0x005254ac (r) |
| narrower | 0x1a8 uint32_t field_0x1A8 (4 B) | uint16_t @0x1a8 | 0x00444ae9 (r) |
| narrower | 0x1b4 uint16_t field_0x1B4 (2 B) | const uint8_t @0x1b4 | 0x00444ae9 (r) |
| narrower | 0x1b8 uint32_t pSeg_0x1B8 (4 B) | const uint8_t @0x1b8 | 0x00444ae9 (r) |
| narrower | 0x1bc uint16_t carOS_0x1BC (2 B) | const uint8_t @0x1bc | 0x00444ae9 (r) |
| narrower | 0x1c0 uint16_t field_0x1C0 (2 B) | const uint8_t @0x1c0 | 0x0040f112 (r), 0x005254ac (r) |
| narrower | 0x1e8 uint32_t timer1E8 (4 B) | const uint8_t @0x1e8 | 0x0040837c (r), 0x0044107d (r), 0x00442c82 (r), 0x00442ed6 (r) +4 |
| narrower | 0x1ec uint32_t timer1EC (4 B) | const uint8_t @0x1ec | 0x0041b852 (r), 0x0044360a (r), 0x0051915c (r), 0x00521f6e (r) |
| narrower | 0x1f0 uint32_t timer1F0 (4 B) | const uint8_t @0x1f0 | 0x0040ee7b (r), 0x0040f0dd (r), 0x0040f112 (r), 0x0041adbd (r) +10 |
| narrower | 0x204 uint16_t physicsRelated_0x204 (2 B) | const uint8_t @0x204 | 0x0041b852 (r), 0x00442ed6 (r), 0x0051637d (r) |
| narrower | 0x208 uint16_t physicsRelated_0x208 (2 B) | const uint8_t @0x208 | 0x00514981 (r), 0x00516399 (r), 0x005165cd (r) |
| narrower | 0x214 WheelsB wheelsB_0x214 (4 B) | const uint8_t @0x214 | 0x005165cd (r) |
| narrower | 0x218 WheelsB wheelsB_0x218 (4 B) | uint8_t @0x218 | 0x00435854 (w) |
| narrower | 0x218 WheelsB wheelsB_0x218 (4 B) | uint8_t @0x219 | 0x00435854 (w) |
| narrower | 0x218 WheelsB wheelsB_0x218 (4 B) | uint8_t @0x21a | 0x00435854 (w) |
| narrower | 0x218 WheelsB wheelsB_0x218 (4 B) | uint8_t @0x21b | 0x00435854 (w) |
| narrower | 0x21c uint16_t field_0x21C (2 B) | uint8_t @0x21d | 0x00408d6d (rw), 0x00409467 (rw), 0x004094e3 (rw), 0x0040f1d1 (rw) +6 |
| narrower | 0x21c uint16_t field_0x21C (2 B) | const uint8_t @0x21d | 0x0040dc8a (r) |
| narrower | 0x21c uint16_t field_0x21C (2 B) | uint8_t @0x21c | 0x004198c7 (rw), 0x0041b600 (r), 0x0041b950 (r), 0x0041e49e (rw) +5 |
| narrower | 0x240 uint32_t field_0x240 (4 B) | uint16_t @0x240 | 0x00403497 (r) |
| narrower | 0x2c8 int32_t field_0x2C8 (4 B) | int16_t @0x2c8 | 0x00413397 (r) |
| narrower | 0x2c8 int32_t field_0x2C8 (4 B) | uint16_t @0x2c8 | 0x00405759 (r) |
| narrower | 0x2cc WheelsD wddSprings (16 B) | uint16_t @0x2d0 | 0x0041a1a0 (r) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | uint32_t @0x2f4 | 0x0041325b (r), 0x004132e5 (r), 0x0041d645 (r), 0x00420a21 (rw) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | uint32_t @0x2f8 | 0x0041325b (r), 0x004132e5 (r), 0x0041d645 (r), 0x00420a21 (rw) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | uint32_t @0x2ec | 0x0041325b (r), 0x004132e5 (r), 0x0041d645 (r), 0x00420a21 (rw) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | uint32_t @0x2f0 | 0x0041325b (r), 0x004132e5 (r), 0x00420a21 (rw) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | int32_t @0x2f4 | 0x0041062a (w), 0x004171f9 (r), 0x00419220 (r) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | int32_t @0x2f8 | 0x0041062a (w), 0x004171f9 (r), 0x00419220 (r) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | int32_t @0x2ec | 0x0041062a (w) |
| narrower | 0x2ec WheelsD tyreLoad_0x2EC (16 B) | int32_t @0x2f0 | 0x0041062a (w) |
| narrower | 0x2fc WheelsD actualRideHeight (16 B) | int32_t @0x2fc | 0x0040fdfb (r), 0x0041a10d (r), 0x0041f805 (r) |
| narrower | 0x2fc WheelsD actualRideHeight (16 B) | int32_t @0x300 | 0x0040fdfb (r), 0x0041a10d (r), 0x0041f805 (r) |
| narrower | 0x2fc WheelsD actualRideHeight (16 B) | int32_t @0x304 | 0x0040fdfb (r), 0x0041a10d (r), 0x0041f805 (r) |
| narrower | 0x2fc WheelsD actualRideHeight (16 B) | int32_t @0x308 | 0x0040fdfb (r), 0x0041a10d (r), 0x0041f805 (r) |
| narrower | 0x2fc WheelsD actualRideHeight (16 B) | uint32_t @0x2fc | 0x0041073d (r), 0x0041f489 (rw) |
| narrower | 0x2fc WheelsD actualRideHeight (16 B) | uint32_t @0x300 | 0x0041073d (r), 0x0041f489 (rw) |
| narrower | 0x2fc WheelsD actualRideHeight (16 B) | uint32_t @0x304 | 0x0041073d (r), 0x0041f489 (rw) |
| narrower | 0x2fc WheelsD actualRideHeight (16 B) | uint32_t @0x308 | 0x0041073d (r), 0x0041f489 (rw) |
| narrower | 0x30c WheelsD field_0x30C (16 B) | uint32_t @0x30c | 0x0041073d (w) |
| narrower | 0x31c WheelsD field_0x31C (16 B) | const uint8_t @0x328 | 0x0041a1a0 (r) |
| narrower | 0x33c WheelsD field_0x33C (16 B) | const uint8_t @0x33c | 0x0041a265 (r) |
| narrower | 0x34c WheelsD field_0x34C (16 B) | uint32_t @0x34c | 0x0041073d (w) |
| narrower | 0x37c WheelsD field_0x37C (16 B) | int32_t @0x37c | 0x0041a10d (r), 0x0041f805 (r) |
| narrower | 0x37c WheelsD field_0x37C (16 B) | int32_t @0x380 | 0x0041a10d (r), 0x0041f805 (r) |
| narrower | 0x37c WheelsD field_0x37C (16 B) | int32_t @0x384 | 0x0041a10d (r), 0x0041f805 (r) |
| narrower | 0x37c WheelsD field_0x37C (16 B) | int32_t @0x388 | 0x0041a10d (r), 0x0041f805 (r) |
| narrower | 0x38c WheelsD field_0x38C (16 B) | const uint8_t @0x390 | 0x004081fc (r), 0x00408216 (r) |
| narrower | 0x38c WheelsD field_0x38C (16 B) | const uint8_t @0x398 | 0x00413606 (r) |
| narrower | 0x38c WheelsD field_0x38C (16 B) | const uint8_t @0x394 | 0x00415f79 (r) |
| narrower | 0x38c WheelsD field_0x38C (16 B) | int32_t @0x394 | 0x0041e417 (rw) |
| narrower | 0x38c WheelsD field_0x38C (16 B) | int32_t @0x398 | 0x0041e417 (rw) |
| narrower | 0x38c WheelsD field_0x38C (16 B) | int32_t @0x38c | 0x0041e417 (rw) |
| narrower | 0x38c WheelsD field_0x38C (16 B) | int32_t @0x390 | 0x0041e417 (rw) |
| narrower | 0x38c WheelsD field_0x38C (16 B) | uint32_t @0x390 | 0x0041f489 (r) |
| narrower | 0x38c WheelsD field_0x38C (16 B) | uint32_t @0x38c | 0x0041f489 (r) |
| narrower | 0x38c WheelsD field_0x38C (16 B) | uint32_t @0x398 | 0x0041f489 (r) |
| narrower | 0x38c WheelsD field_0x38C (16 B) | uint32_t @0x394 | 0x0041f489 (r) |
| narrower | 0x39c WheelsD wddWheelSpeed (16 B) | int32_t @0x39c | 0x00435854 (r) |
| narrower | 0x39c WheelsD wddWheelSpeed (16 B) | int32_t @0x3a0 | 0x00435854 (r) |
| narrower | 0x39c WheelsD wddWheelSpeed (16 B) | int32_t @0x3a4 | 0x00435854 (r) |
| narrower | 0x39c WheelsD wddWheelSpeed (16 B) | int32_t @0x3a8 | 0x00435854 (r) |
| narrower | 0x3ac WheelsD wddSlowRebound (16 B) | uint16_t @0x3b8 | 0x00415f79 (r), 0x0044360a (r) |
| narrower | 0x3bc WheelsD wddFastRebound (16 B) | uint32_t @0x3c0 | 0x00408316 (r) |
| narrower | 0x3bc WheelsD wddFastRebound (16 B) | uint16_t @0x3c0 | 0x00444d97 (r) |
| narrower | 0x3bc WheelsD wddFastRebound (16 B) | uint16_t @0x3c8 | 0x00444d97 (r) |
| narrower | 0x3ec WheelsD wddSlowRebound2 (16 B) | const uint8_t @0x3f8 | 0x00403a1e (r), 0x00411017 (r) |
| narrower | 0x3ec WheelsD wddSlowRebound2 (16 B) | const uint8_t @0x3f4 | 0x0043207c (r), 0x004322d9 (r) |

Beyond the record: 0x488 x1, 0x58c x3, 0x5e4 x2, 0x734 x1, 0x808 x1, 0x8c0 x1, 0x8d4 x1, 0x8e8 x1, 0x900 x1, 0x978 x1, 0x990 x1, 0x1054 x2
<!-- END CarDynamicData (generated) -->

<!-- BEGIN TrackSector (generated) -->
## TrackSector: accepted code vs GP4PP widths

67 accesses: multi-field 3, narrower 55, straddle 5, width 4; 15 accesses beyond 0x160 on the same bases (other objects or a larger record).

| kind | GP4PP field | accepted access | functions |
|---|---|---|---|
| straddle | 0x010 uint8_t flags_0x010 (1 B) | int16_t @0x10 | 0x0040a217 (r) |
| straddle | 0x020 uint8_t field_0x020 (1 B) | int16_t @0x20 | 0x0040a217 (r) |
| straddle | 0x050 uint8_t field_0x050 (1 B) | uint16_t @0x50 | 0x0040a217 (r) |
| straddle | 0x068 uint8_t speedLimitBlackFlagLeft (1 B) | uint16_t @0x68 | 0x00409467 (r), 0x00440e25 (r) |
| multi-field | 0x000 uint16_t angleZ (2 B) | uint32_t @0x0 | 0x00431ffb (r) |
| multi-field | 0x004 uint16_t posX (2 B) | uint32_t @0x4 | 0x00431ffb (r) |
| width | 0x004 uint16_t posX (2 B) | const Unknown_00402db6_Segment @0x4 | 0x00402db6 (a) |
| width | 0x004 uint16_t posX (2 B) | Rec_0050ba49 @0x4 | 0x0050ba49 (a) |
| width | 0x004 uint16_t posX (2 B) | Rec_0050bbe1 @0x4 | 0x0050bbe1 (a) |
| width | 0x004 uint16_t posX (2 B) | Rec_0050bd93 @0x4 | 0x0050bd93 (a) |
| narrower | 0x01a uint16_t nr (2 B) | uint8_t @0x1b | 0x0043552d (r) |
| narrower | 0x02c uint32_t flagsTexture (4 B) | uint8_t @0x2c | 0x00402db6 (r), 0x005593ef (r) |
| narrower | 0x02c uint32_t flagsTexture (4 B) | uint16_t @0x2c | 0x00559b91 (a) |
| narrower | 0x034 uint32_t flags34 (4 B) | uint8_t @0x34 | 0x00441e25 (rw), 0x0055aae1 (rw) |
| narrower | 0x038 uint32_t flags38 (4 B) | uint8_t @0x38 | 0x00441e25 (rw) |
| narrower | 0x048 uint16_t pitFlags (2 B) | uint8_t @0x48 | 0x00405e6e (r), 0x0040adc2 (rw), 0x004136b1 (r), 0x00414cc2 (r) +5 |
| narrower | 0x048 uint16_t pitFlags (2 B) | const uint8_t @0x48 | 0x0040f1d1 (r) |
| narrower | 0x0a6 uint16_t field_0x0A6 (2 B) | uint8_t @0xa6 | 0x00559591 (rw) |
| narrower | 0x144 uint16_t leftVergeWidth (2 B) | const uint8_t @0x144 | 0x004127b3 (r), 0x004266dc (r), 0x0042a300 (r), 0x0042bdec (r) +2 |

Beyond the record: 0x160 x1, 0x162 x4, 0x190 x2, 0x1c0 x2, 0x1c2 x2, 0x204 x1, 0x206 x1, 0x248 x2
<!-- END TrackSector (generated) -->

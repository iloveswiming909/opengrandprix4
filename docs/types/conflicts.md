# Type conflicts (open)

Generated sections are rewritten by tools/laptop_gen_gp4pp_type.py; hand-written sections stay.

## Hand-checked (not settled; the owner or the desktop rules)

- **CarDynamicData 0x058/0x05a/0x05c: name.** GP4PP calls these `extCameraPosX/Z/Y`. The accepted
  0x00444419 (R1, debris-part mass update) writes the mass model's centroid there (0x0062a064..6c,
  as uint16_t), with the inertias at +0x204.. and the mass at +0x168. 0x004094e3 also writes them.
  The widths agree but the meaning does not. Either GP4PP's name is wrong, or the slot is reused.
  The header keeps the GP4PP name as written; rename only after a ruling.
- **CarDynamicData 0x0b2 weight / 0x19c fuel: agreement, not a conflict.** In 0x00444419,
  +0xb2 = max(mass + [+0x19c]*[0x602b4c] >> 28, [0x62a0a0]). That matches GP4PP's "weight = 502 + fuel".
- **Straddles into GP4PP placeholders** (0x254, 0x258, 0x290, 0x29c, 0x2a8 read or written as
  uint32_t, and 0x182, 0x296 as 16-bit): GP4PP splits these into single bytes, but accepted code
  uses wider fields. The header keeps GP4PP's split, as `unk_<off>` marked partial. The likely
  fix is one wider field at each offset.
- **CarDynamicData 0x070 currentLap (1 byte) read as uint32_t by 0x00516792**: check whether
  it is a 4-byte copy or a real field.
- **TrackSector 0x048 pitFlags (GP4PP: 4 bytes, SegPitFlags)**: 6 functions read only its low
  byte, and 0x00559c37 a 16-bit word. Accepted code never reads 4 bytes, so the field may be narrower.
- **Base grouping limits.** Evidence comes from bases that are the car (array 0x0066fef0, car
  pointer 0x00679d30, a base the accepting worker named `car`) or the sector (`seg`/`segment`,
  car+0x1c / +0x1b8, pointer globals 0x00866ec0..0x00866f08). A worker's name can be wrong.
  TrackSector "beyond" rows 0x186, 0x204 and 0x206 (0x0041cde4, 0x004265a9) suggest those two
  "segment" bases are something else.

<!-- BEGIN CarDynamicData (generated) -->
## CarDynamicData: accepted code vs GP4PP widths

137 accesses: narrower 119, straddle 18; 0 accesses beyond 0x41c on the same bases (other objects or a larger record).

| kind | GP4PP field | accepted access | functions |
|---|---|---|---|
| straddle | 0x070 uint8_t currentLap (1 B) | uint32_t @0x70 | 0x00516792 (r) |
| straddle | 0x09c CarPitLaneState pitLaneState (1 B) | uint16_t @0x9c | 0x0043e26c (rw) |
| straddle | 0x182 uint8_t field_0x182 (1 B) | uint16_t @0x182 | 0x00434e7d (r), 0x0043d194 (w) |
| straddle | 0x254 uint8_t field_0x254 (1 B) | uint32_t @0x254 | 0x00418d27 (r) |
| straddle | 0x258 uint8_t field_0x258 (1 B) | uint32_t @0x258 | 0x00432b7e (rrww) |
| straddle | 0x290 uint8_t field_0x290 (1 B) | uint32_t @0x290 | 0x0040362e (r), 0x00429431 (w), 0x004298e4 (r) |
| straddle | 0x296 uint8_t field_0x296 (1 B) | uint16_t @0x296 | 0x00429431 (w) |
| straddle | 0x296 uint8_t field_0x296 (1 B) | int16_t @0x296 | 0x00429431 (r) |
| straddle | 0x29c uint8_t field_0x29C (1 B) | uint32_t @0x29c | 0x0042fb30 (w) |
| straddle | 0x2a8 uint8_t field_0x2A8 (1 B) | int32_t @0x2a8 | 0x00418756 (r) |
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

15 accesses: narrower 15; 6 accesses beyond 0x160 on the same bases (other objects or a larger record).

| kind | GP4PP field | accepted access | functions |
|---|---|---|---|
| narrower | 0x01a uint16_t nr (2 B) | uint8_t @0x1b | 0x0043552d (r) |
| narrower | 0x02c uint32_t flagsTexture (4 B) | uint16_t @0x2c | 0x00559b91 (a) |
| narrower | 0x034 uint32_t flags34 (4 B) | uint8_t @0x34 | 0x0055aae1 (rw) |
| narrower | 0x048 SegPitFlags pitFlags (4 B) | uint8_t @0x48 | 0x00405e6e (r), 0x00414cc2 (r), 0x00558d9b (r), 0x00559591 (rw) +2 |
| narrower | 0x0a6 uint16_t field_0x0A6 (2 B) | uint8_t @0xa6 | 0x00559591 (rw) |

Beyond the record: 0x160 x2, 0x162 x1, 0x186 x1, 0x204 x1, 0x206 x1
<!-- END TrackSector (generated) -->

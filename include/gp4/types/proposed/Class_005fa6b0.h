// Class_005fa6b0: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ 5ce4537. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// The base of the twelve 31-slot vtables (laptop session 10). Its constructor 0x005ce0c0 is called first by
// the constructors of the eleven derived classes, which the factory 0x005c0540 allocates through operator new
// 0x00446a40 (sizes in docs/types/README.md, "The 31-slot family"). Their destructors end in the base
// destructor body 0x005ce1a0.
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8). Probable role
// (behaviour only): a screen element with a rectangle (+0x84 left, +0x88 top, +0x8c width, +0x90 height;
// slot 21 is a point-in-rectangle test) and up to four child objects at +0xd0.
//   constructor          0x005ce0c0 todo: stores the vtable, writes +0x4 .. +0xdc
//   destructor           0x005ce1a0 accepted: stores the vtable, releases and frees the four children
//   deleting destructor  0x005ce180 accepted (slot 0): runs 0x005ce1a0, frees through 0x00446a60 when bit 0 is set
// Evidence: tools/laptop_class_scan.py V0x005fa6b0 --vtable 0x005fa6b0 (build/types/classes/).
//
// Size 0xe0, inferred: the base is never allocated alone, and its constructor's last write is +0xdc.
//
// VTABLE: GP4 0x005fa6b0 (31 slots). Accepted slot functions: 0 0x005ce180, 1/3/8/9/10 0x005cad90,
//   2 0x005ae990, 4/14/15 0x00509ec0, 11 0x0045ef40, 12 0x005cecc0, 16 0x004a60c0, 18/22 0x0047de10,
//   19 0x005cae40, 20 0x005ceea0, 21 0x005ce1f0, 23 0x005ce2f0, 27 0x005cee70, 29 0x005ceaa0, 30 0x005ceeb0;
//   todo: 5 0x005ce320, 6 0x005ce4e0, 7 0x005ce880, 13 0x005ced00, 17 0x005ced80, 24 0x005ce930,
//   25 0x005cebf0, 26 0x005ceab0, 28 0x005ce250. 0x005cad90, 0x005cae40, 0x00509ec0, 0x0047de10, 0x0045ef40
//   and 0x004a60c0 are generic stubs shared with other vtables, so they tie no field.
// SIZE 0xe0
#ifndef GP4_TYPES_PROPOSED_CLASS_005FA6B0_H
#define GP4_TYPES_PROPOSED_CLASS_005FA6B0_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005fa6b0 {
    const void* vtable;     // 0x000 confirmed: 0x005bd350 (w) via Class_005fa138, 0x005bd470 (w) via Class_005fa138, 0x005bdb20 (r) via Class_005fa138, 0x005bdff0 (r) via Class_005fa138 +39; also another width: 0x005c4d50 (a), 0x005c4fb0 (a) +13 | vtable; the deleting destructor (slot 0, 0x005ce180) runs the body 0x005ce1a0
    uint32_t field_04;      // 0x004 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint8_t field_08;       // 0x008 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint8_t pad_09[3];
    uint32_t field_0c;      // 0x00c provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_10;      // 0x010 provisional: no accepted use or declaration | zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_14;      // 0x014 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_18;      // 0x018 provisional: no accepted use or declaration | zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_1c;      // 0x01c provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_20;      // 0x020 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_24;      // 0x024 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    int32_t field_28;       // 0x028 confirmed: 0x005bd540 (r) via Class_005fa138, 0x005bdb20 (r) via Class_005fa138, 0x005bdef0 (r) via Class_005fa138, 0x005bdff0 (r) via Class_005fa138 +14 | read by three derived classes' slots (session 12); not written by the base constructor
    uint8_t pad_2c[4];
    uint32_t field_30;      // 0x030 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_34;      // 0x034 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_38;      // 0x038 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_3c;      // 0x03c provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_40;      // 0x040 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_44;      // 0x044 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_48;      // 0x048 provisional: set to 2 by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_4c;      // 0x04c provisional: set to 2 by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_50;      // 0x050 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint32_t field_54[8];   // 0x054 confirmed: 0x005bde80 (w) via Class_005fa138, 0x005bdef0 (w) via Class_005fa138, 0x005be620 (w) via Class_005fa138, 0x005ca3e0 (w) via Class_005fa2f8 +15 | the source of slot 12 (0x005cecc0)'s 8-dword block copy to +0x74; each element lies on one dword of this array, so the copy is evidence (owner answer 2026-12-10 (3)); the constructor (todo) sets +0x54..+0x60 to -1 and zeroes +0x64..+0x70
    uint32_t field_74[4];   // 0x074 confirmed: 0x005bd540 (r) via Class_005fa138, 0x005bdef0 (r) via Class_005fa138, 0x005be620 (a) via Class_005fa138, 0x005be6e0 (r) via Class_005fa138 +9; also another width: 0x005d6c90 (a); multi-field: variable index by 0x005ca3e0 (uint32_t[4] at +0x74, via Class_005fa2f8); multi-field: variable index by 0x005ce0c0 (uint32_t[4] at +0x74); multi-field: variable index by 0x005d5220 (uint32_t[4] at +0x74, via Class_005fa8cc); multi-field: variable index by 0x005d8700 (int32_t[8] at +0x74, via Class_005faa50) | +0x74..+0x83 take their width from 0x005cecc0's 8-dword block copy (+0x54..+0x70 -> +0x74..+0x90), whose elements each lie on one dword field (owner answer 2026-12-10 (3)). 0x005d8700 (slot of 0x005faa50) writes Table74[index] (int32_t[8], index 0..7) over +0x74..+0x93, which overlaps the rectangle floats +0x84..+0x90: a variable-index multi-field access with no width (owner answer 2026-12-10 (3)); it stores its argument, so it is not an initialiser. The constructor (todo) sets +0x74..+0x80 to -1
    float field_84;         // 0x084 confirmed: 0x005bd540 (r) via Class_005fa138, 0x005bde80 (w) via Class_005fa138, 0x005bdef0 (r) via Class_005fa138, 0x005be6e0 (r) via Class_005fa138 +19; multi-field: variable index by 0x005d8700 (int32_t[8] at +0x74) | left edge: slot 21 (0x005ce1f0) tests x strictly between +0x84 and +0x84 + +0x8c; also the 5th element of 0x005cecc0's block copy and inside 0x005d8700's Table74 range (multi-field)
    float field_88;         // 0x088 confirmed: 0x005bd540 (r) via Class_005fa138, 0x005bde80 (w) via Class_005fa138, 0x005bdef0 (r) via Class_005fa138, 0x005be6e0 (r) via Class_005fa138 +20; multi-field: variable index by 0x005d8700 (int32_t[8] at +0x74) | top edge (y test against +0x88 .. +0x88 + +0x90)
    float field_8c;         // 0x08c confirmed: 0x005bd540 (r) via Class_005fa138, 0x005bdef0 (r) via Class_005fa138, 0x005be6e0 (r) via Class_005fa138, 0x005be7b0 (r) via Class_005fa138 +17; multi-field: variable index by 0x005d8700 (int32_t[8] at +0x74) | width
    float field_90;         // 0x090 confirmed: 0x005bd540 (r) via Class_005fa138, 0x005bdef0 (r) via Class_005fa138, 0x005be6e0 (r) via Class_005fa138, 0x005be7b0 (r) via Class_005fa138 +19; multi-field: variable index by 0x005d8700 (int32_t[8] at +0x74) | height
    uint32_t field_94;      // 0x094 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint8_t field_98;       // 0x098 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint8_t field_99;       // 0x099 provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint8_t field_9a;       // 0x09a provisional: zeroed by the constructor 0x005ce0c0 (todo, disassembly)
    uint8_t pad_9b[1];
    uint32_t field_9c[13];  // 0x09c provisional: zeroed by the constructor 0x005ce0c0 (`rep stosd`, 13 dwords; todo, disassembly)
    void* field_d0[4];      // 0x0d0 confirmed: 0x005ce0c0 (w), 0x005ce1a0 (a), 0x005ce2f0 (r), 0x005ce930 (r) +3 | four child objects: the destructor body releases and frees each (0x005d1dd0, 0x005d1dc0, 0x00446a60); slots 23, 27, 30 (0x005ce2f0, 0x005cee70, 0x005ceeb0) call into the set ones
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa6b0, vtable) == 0x0, "Class_005fa6b0::vtable");
static_assert(offsetof(Class_005fa6b0, field_04) == 0x4, "Class_005fa6b0::field_04");
static_assert(offsetof(Class_005fa6b0, field_08) == 0x8, "Class_005fa6b0::field_08");
static_assert(offsetof(Class_005fa6b0, field_0c) == 0xc, "Class_005fa6b0::field_0c");
static_assert(offsetof(Class_005fa6b0, field_10) == 0x10, "Class_005fa6b0::field_10");
static_assert(offsetof(Class_005fa6b0, field_14) == 0x14, "Class_005fa6b0::field_14");
static_assert(offsetof(Class_005fa6b0, field_18) == 0x18, "Class_005fa6b0::field_18");
static_assert(offsetof(Class_005fa6b0, field_1c) == 0x1c, "Class_005fa6b0::field_1c");
static_assert(offsetof(Class_005fa6b0, field_20) == 0x20, "Class_005fa6b0::field_20");
static_assert(offsetof(Class_005fa6b0, field_24) == 0x24, "Class_005fa6b0::field_24");
static_assert(offsetof(Class_005fa6b0, field_28) == 0x28, "Class_005fa6b0::field_28");
static_assert(offsetof(Class_005fa6b0, field_30) == 0x30, "Class_005fa6b0::field_30");
static_assert(offsetof(Class_005fa6b0, field_34) == 0x34, "Class_005fa6b0::field_34");
static_assert(offsetof(Class_005fa6b0, field_38) == 0x38, "Class_005fa6b0::field_38");
static_assert(offsetof(Class_005fa6b0, field_3c) == 0x3c, "Class_005fa6b0::field_3c");
static_assert(offsetof(Class_005fa6b0, field_40) == 0x40, "Class_005fa6b0::field_40");
static_assert(offsetof(Class_005fa6b0, field_44) == 0x44, "Class_005fa6b0::field_44");
static_assert(offsetof(Class_005fa6b0, field_48) == 0x48, "Class_005fa6b0::field_48");
static_assert(offsetof(Class_005fa6b0, field_4c) == 0x4c, "Class_005fa6b0::field_4c");
static_assert(offsetof(Class_005fa6b0, field_50) == 0x50, "Class_005fa6b0::field_50");
static_assert(offsetof(Class_005fa6b0, field_54) == 0x54, "Class_005fa6b0::field_54");
static_assert(offsetof(Class_005fa6b0, field_74) == 0x74, "Class_005fa6b0::field_74");
static_assert(offsetof(Class_005fa6b0, field_84) == 0x84, "Class_005fa6b0::field_84");
static_assert(offsetof(Class_005fa6b0, field_88) == 0x88, "Class_005fa6b0::field_88");
static_assert(offsetof(Class_005fa6b0, field_8c) == 0x8c, "Class_005fa6b0::field_8c");
static_assert(offsetof(Class_005fa6b0, field_90) == 0x90, "Class_005fa6b0::field_90");
static_assert(offsetof(Class_005fa6b0, field_94) == 0x94, "Class_005fa6b0::field_94");
static_assert(offsetof(Class_005fa6b0, field_98) == 0x98, "Class_005fa6b0::field_98");
static_assert(offsetof(Class_005fa6b0, field_99) == 0x99, "Class_005fa6b0::field_99");
static_assert(offsetof(Class_005fa6b0, field_9a) == 0x9a, "Class_005fa6b0::field_9a");
static_assert(offsetof(Class_005fa6b0, field_9c) == 0x9c, "Class_005fa6b0::field_9c");
static_assert(offsetof(Class_005fa6b0, field_d0) == 0xd0, "Class_005fa6b0::field_d0");
static_assert(sizeof(Class_005fa6b0) == 0xe0, "sizeof Class_005fa6b0");

#endif  // GP4_TYPES_PROPOSED_CLASS_005FA6B0_H

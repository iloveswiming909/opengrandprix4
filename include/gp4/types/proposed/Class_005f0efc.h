// Class_005f0efc: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 33).
// No base class: the constructor 0x004d3940 stores vtable 0x005f0efc (a 1-slot table) and calls
// nothing. The only known instance is a member object: +0x78 of the 0x005f0f38-derived Class_005f0e54
// (its constructor 0x004cd5f0 calls 0x004d3940 on it; session 21 notes). For each of 0x15 entries the
// constructor clears a dword (+0x8) and a 0x20-byte block (+0xb0) and sets two words (+0x5c, +0x86)
// to 0xffff: four parallel per-entry arrays.
//   constructor          0x004d3940 accepted (member form, this in ecx): the array init above
//   destructor body      0x004d39c0 accepted: stores 0x005f0efc only
//   deleting destructor  0x004d39a0 accepted (slot 0): stores 0x005f0efc; frees the object through
//                        0x00446a60 (operator delete) on bit 0
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0efc --vtable
// 0x005f0efc (build/types/classes/) and the three accepted sources.
//
// Size 0x350: the constructor writes blocks to +0xb0 + 0x15*0x20 - 1 = +0x34f.
//
// VTABLE: GP4 0x005f0efc (1 slot). 0 0x004d39a0 (accepted, scalar deleting destructor).
// SIZE 0x350
#ifndef GP4_TYPES_PROPOSED_CLASS_005F0EFC_H
#define GP4_TYPES_PROPOSED_CLASS_005F0EFC_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f0efc {
    const void* vtable;             // 0x000 confirmed: 0x004d3940 (w), 0x004d39a0 (w), 0x004d39c0 (w) | vtable 0x005f0efc
    uint8_t pad_004[0x4];
    uint32_t words_008[0x15];       // 0x008 confirmed: 0x004d3940 (w) | cleared per entry by the constructor
    uint16_t marks_05c[0x15];       // 0x05c confirmed: 0x004d3940 (w) | 0xffff per entry from the constructor
    uint16_t marks_086[0x15];       // 0x086 confirmed: 0x004d3940 (w) | 0xffff per entry from the constructor
    uint8_t blocks_0b0[0x15][0x20]; // 0x0b0 provisional: no accepted use or declaration | a 0x20-byte block cleared per entry by the constructor
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0efc, vtable) == 0x0, "Class_005f0efc::vtable");
static_assert(offsetof(Class_005f0efc, words_008) == 0x8, "Class_005f0efc::words_008");
static_assert(offsetof(Class_005f0efc, marks_05c) == 0x5c, "Class_005f0efc::marks_05c");
static_assert(offsetof(Class_005f0efc, marks_086) == 0x86, "Class_005f0efc::marks_086");
static_assert(offsetof(Class_005f0efc, blocks_0b0) == 0xb0, "Class_005f0efc::blocks_0b0");
static_assert(sizeof(Class_005f0efc) == 0x350, "sizeof Class_005f0efc");

#endif  // GP4_TYPES_PROPOSED_CLASS_005F0EFC_H

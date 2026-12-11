// Class_005f0d3c: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0d3c.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 18).
// Abstract base of F1AudioDataTransfer (vtable 0x005f0d78): slots 3-11 are the empty routine 0x005ae990.
//   constructor          0x004cad80 accepted: stores the vtable, clears +0x8 and +0x4; called only by the derived
//                        constructor 0x004cb7d0 (the base is never allocated on its own)
//   deleting destructor  0x004cada0 todo (slot 2): stores the vtable, HeapFree(GetProcessHeap(), 0, this) when
//                        bit 0 of the argument is set; ret 4
//   destructor body      0x004cadd0 accepted: stores the vtable
// Slots 12 and 13 (0x004caf30, 0x004cb050, todo, shared with the derived table) also write +0x1578.. and
// +0x16c4..; under the derived-evidence rule (owner answer 2026-12-10 (3)) those blocks stay in the derived
// header, because the base's own size evidence (its constructor) reaches only +0x8..+0xb. If the two slots are
// accepted, the blocks can move here.
// Name: none. No string names the base; the name is the vtable address (AGENTS.md rule 8; a base named only from
// its derived class is low, owner answer 2026-12-10 (8) A4 (a)).
// Evidence: tools/laptop_class_scan.py V0x005f0d3c --vtable 0x005f0d3c (build/types/classes/).
//
// Size 0xc: the constructor's farthest store is the dword at +0x8.
//
// VTABLE: GP4 0x005f0d3c (14 slots). 0 0x004cb7c0 (excluded: `jmp [vtable+0x28]`, slot 10); 1 0x004cb7b0
//   (excluded: `jmp [vtable+0x24]`, slot 9); 2 0x004cada0 (todo, deleting destructor); 3-11 0x005ae990
//   (accepted, empty); 12 0x004caf30 (todo: clears 8 words at +0x16c4 step 0x1c, copies and frees the list behind
//   +0x4, clears the list head); 13 0x004cb050 (todo: clears 16 bytes at +0x157a step 0x14, fills 0x14-byte records
//   at +0x1578 from the items of the object at +0x8).
// SIZE 0xc
#ifndef GP4_TYPES_CLASS_005F0D3C_H
#define GP4_TYPES_CLASS_005F0D3C_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f0d3c {
    const void* vtable;  // 0x000 confirmed: 0x004cad80 (w), 0x004cadd0 (w) | vtable 0x005f0d3c (0x005f0d78 in F1AudioDataTransfer)
    void* field_004;     // 0x004 confirmed: 0x004cad80 (w) | pointer to a list head: slot 12 (0x004caf30, todo) walks the nodes behind *(+0x4) (next at +0x0, a heap block at +0x20), frees them and clears *(+0x4)
    void* field_008;     // 0x008 confirmed: 0x004cad80 (w) | source object: slot 13 (0x004cb050, todo) reads its count at +0xc and its items through 0x004e4510 / 0x004e44b0
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0d3c, vtable) == 0x0, "Class_005f0d3c::vtable");
static_assert(offsetof(Class_005f0d3c, field_004) == 0x4, "Class_005f0d3c::field_004");
static_assert(offsetof(Class_005f0d3c, field_008) == 0x8, "Class_005f0d3c::field_008");
static_assert(sizeof(Class_005f0d3c) == 0xc, "sizeof Class_005f0d3c");

#endif  // GP4_TYPES_CLASS_005F0D3C_H

// Class_005f05cc: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f05cc.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 33).
// No base class: the constructor 0x0045c200 stores vtable 0x005f05cc (a 1-slot table) and calls
// nothing. The only known instance is a member object: +0x32c of Class_005f0524 (constructed in the
// parent's constructor 0x004522b0, destroyed by 0x0045c290 in the parent's destructor body
// 0x00452360). It owns two heap buffers, freed by its destructor.
//   constructor          0x0045c200 accepted (member form, this in eax): +0x4 = +0x8 = +0xc = +0x20
//                        = 0; +0x10 = -1; +0x26 = 0
//   destructor body      0x0045c290 accepted: stores 0x005f05cc, HeapFree +0xc and +0x20 when set
//   deleting destructor  0x0045c230 accepted (slot 0): the same frees + HeapFree on bit 0
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f05cc --vtable
// 0x005f05cc (build/types/classes/) and the three accepted sources.
//
// Size 0x28: the member is `member_32c[0x28]` in Class_005f0524 (its constructor's farthest store is
// the byte at +0x26).
//
// VTABLE: GP4 0x005f05cc (1 slot). 0 0x0045c230 (accepted, scalar deleting destructor).
// SIZE 0x28
#ifndef GP4_TYPES_CLASS_005F05CC_H
#define GP4_TYPES_CLASS_005F05CC_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f05cc {
    const void* vtable;     // 0x00 confirmed: 0x0045c200 (w), 0x0045c230 (w), 0x0045c290 (w) | vtable 0x005f05cc
    uint32_t field_04;      // 0x04 confirmed: 0x0045c200 (w) | cleared by the constructor
    uint32_t field_08;      // 0x08 confirmed: 0x0045c200 (w) | cleared by the constructor
    void* buffer_0c;        // 0x0c confirmed: 0x0045c200 (w), 0x0045c230 (rw), 0x0045c290 (rw) | heap buffer, freed by the destructor
    int32_t field_10;       // 0x10 confirmed: 0x0045c200 (w) | -1 from the constructor
    uint8_t pad_14[0xc];
    void* buffer_20;        // 0x20 confirmed: 0x0045c200 (w), 0x0045c230 (rw), 0x0045c290 (rw) | heap buffer, freed by the destructor
    uint8_t pad_24[0x2];
    uint8_t field_26;       // 0x26 confirmed: 0x0045c200 (w) | cleared by the constructor
    uint8_t pad_27;
};
#pragma pack(pop)

static_assert(offsetof(Class_005f05cc, vtable) == 0x0, "Class_005f05cc::vtable");
static_assert(offsetof(Class_005f05cc, field_04) == 0x4, "Class_005f05cc::field_04");
static_assert(offsetof(Class_005f05cc, field_08) == 0x8, "Class_005f05cc::field_08");
static_assert(offsetof(Class_005f05cc, buffer_0c) == 0xc, "Class_005f05cc::buffer_0c");
static_assert(offsetof(Class_005f05cc, field_10) == 0x10, "Class_005f05cc::field_10");
static_assert(offsetof(Class_005f05cc, buffer_20) == 0x20, "Class_005f05cc::buffer_20");
static_assert(offsetof(Class_005f05cc, field_26) == 0x26, "Class_005f05cc::field_26");
static_assert(sizeof(Class_005f05cc) == 0x28, "sizeof Class_005f05cc");

#endif  // GP4_TYPES_CLASS_005F05CC_H

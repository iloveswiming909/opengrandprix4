// Class_005f0850: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0850.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 17).
// The abstract base of GP4ScreenTextObject (vtable 0x005f0884) and GP4ScreenPosObject (vtable 0x005f08b4):
// both derived constructors call its constructor first, and both vtables share its slots 6-11.
//   constructor          0x0047dba0 todo: fills the CountedString at +0x04 from an argument, stores the
//                        arguments at +0x14/+0x18/+0x1c, stores the vtable, assigns the text "%d" of +0x14
//                        (combined with +0x04 by 0x0047eb10) to the CountedString at +0xa0, clears +0xb1; ret 0x1c
//   destructor body      0x0047dcd0 todo: stores the vtable, releases both CountedStrings
// Neither derived class has a destructor of its own: slot 0 is the pure-virtual stub 0x005dd3f1 here and the
// empty `ret` 0x005ae990 in both derived tables.
// Name: none applied. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Proposed (low, from its two derived names): GP4ScreenObject (docs/names/classes.in.tsv).
// Probable role (behaviour only): an on-screen text/position item loaded from the screen layout files; slots
// 8-11 (accepted) move the point (+0xb8, +0xbc) by the float constant 0.001 at 0x005f0880.
// Evidence: tools/laptop_class_scan.py V0x005f0850 --vtable 0x005f0850 (build/types/classes/).
//
// Size 0xc0, inferred: the base is never allocated alone. Its farthest field is the float at +0xbc (slots 10
// and 11), and both derived constructors store their first own field at +0xc0 right after calling 0x0047dba0.
// Nothing between +0x20 and +0x9f is used by any function of the family (accepted or todo).
//
// VTABLE: GP4 0x005f0850 (12 slots). 0/3/4/5 0x005dd3f1 (excluded, pure-virtual stub); 1 0x0047de10 and
//   2 0x005cae40 (accepted generic stubs returning false, shared with other vtables, so they tie no field);
//   6 0x0047dd60 (accepted: +0xb1 = 1, +0xb4 = argument); 7 0x0047dd80 (accepted: +0xb0 = argument);
//   8 0x0047dd90 / 9 0x0047ddb0 (accepted: +0xb8 -/+ 0.001); 10 0x0047ddd0 / 11 0x0047ddf0 (accepted:
//   +0xbc +/- 0.001).
// SIZE 0xc0
#ifndef GP4_TYPES_CLASS_005F0850_H
#define GP4_TYPES_CLASS_005F0850_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0850_members.h"

#pragma pack(push, 1)
struct Class_005f0850 {
    const void* vtable;        // 0x000 provisional: stored by the constructor 0x0047dba0 and the destructor body 0x0047dcd0 (todo, disassembly)
    CountedString field_004;   // 0x004 provisional: filled by 0x0047dba0 from an argument, released by 0x0047dcd0 (todo, disassembly); 0x0047e180 (todo) reads +0x0c (its field_08)
    uint32_t field_014;        // 0x014 provisional: stored from an argument by 0x0047dba0 and formatted with "%d"; read by 0x0047e740 (todo, disassembly)
    uint32_t field_018;        // 0x018 provisional: stored from an argument by 0x0047dba0; read by the draw slots 0x0047ded0, 0x0047e0a0, 0x0047e9a0, 0x0047ea30 (todo, disassembly)
    uint32_t field_01c;        // 0x01c provisional: stored from an argument by 0x0047dba0; read by the same four slots (todo, disassembly)
    uint8_t pad_020[0x80];
    CountedString field_0a0;   // 0x0a0 provisional: 0x0047dba0 calls 0x00471df0 (accepted) with ecx = this + 0xa0 and assigns it; released by 0x0047dcd0; 0x0047e180 reads +0xa4/+0xa8; 0x0047e500 reads +0xa0 (todo, disassembly)
    uint8_t field_0b0;         // 0x0b0 confirmed: 0x0047dd80 (w) | slot 7 stores its argument; read by the four draw slots (todo)
    uint8_t field_0b1;         // 0x0b1 confirmed: 0x0047dd60 (w) | set to 1 by slot 6, cleared by the constructor 0x0047dba0 (todo); read by 0x0047ded0 (todo)
    uint8_t pad_0b2[2];
    uint32_t field_0b4;        // 0x0b4 confirmed: 0x0047dd60 (w) | slot 6 stores its argument; read by 0x0047ded0 (todo)
    float field_0b8;           // 0x0b8 confirmed: 0x0047dd90 (rw), 0x0047ddb0 (rw) | x of the point (slots 8/9 move it by 0.001); 0x0047e180 (todo) stores it
    float field_0bc;           // 0x0bc confirmed: 0x0047ddd0 (rw), 0x0047ddf0 (rw) | y of the point (slots 10/11 move it by 0.001); 0x0047e180 (todo) stores it
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0850, vtable) == 0x0, "Class_005f0850::vtable");
static_assert(offsetof(Class_005f0850, field_004) == 0x4, "Class_005f0850::field_004");
static_assert(offsetof(Class_005f0850, field_014) == 0x14, "Class_005f0850::field_014");
static_assert(offsetof(Class_005f0850, field_018) == 0x18, "Class_005f0850::field_018");
static_assert(offsetof(Class_005f0850, field_01c) == 0x1c, "Class_005f0850::field_01c");
static_assert(offsetof(Class_005f0850, field_0a0) == 0xa0, "Class_005f0850::field_0a0");
static_assert(offsetof(Class_005f0850, field_0b0) == 0xb0, "Class_005f0850::field_0b0");
static_assert(offsetof(Class_005f0850, field_0b1) == 0xb1, "Class_005f0850::field_0b1");
static_assert(offsetof(Class_005f0850, field_0b4) == 0xb4, "Class_005f0850::field_0b4");
static_assert(offsetof(Class_005f0850, field_0b8) == 0xb8, "Class_005f0850::field_0b8");
static_assert(offsetof(Class_005f0850, field_0bc) == 0xbc, "Class_005f0850::field_0bc");
static_assert(sizeof(Class_005f0850) == 0xc0, "sizeof Class_005f0850");

#endif  // GP4_TYPES_CLASS_005F0850_H

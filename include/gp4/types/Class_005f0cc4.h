// Class_005f0cc4: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005f0cc4.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 29).
// Derived from Class_005f0f38 (size 0x68, Class_005f0f38.h): its constructor runs 0x004d4800 first, then stores its
// own vtable pair at +0x0 and +0xc; its destructor body stores the pair and tail-jumps to 0x004d4990.
// A child of the 0x005f0f08 class (built by its constructor 0x004d3af0 into +0x68).
//   constructor          0x004c9460 accepted (ret 0x8): vtables 0x005f0cc4 / 0x005f0cbc; base args (a0, a1, 0, 0,
//                        10); calls the empty routine 0x005ae990; initialises +0x98..+0xae
//   destructor body      0x004c9540 accepted
// Slot 0 0x004c9510 (accepted) is the deleting destructor; slot 1 0x004c9e80 (todo) writes the dwords +0x68..+0x80
// and the words +0x84..+0x96; slot 2 is 0x004a60c0 (accepted, `return 0` — this class's own override of the slot
// that the siblings share as 0x004d4b00); slot 3 0x004c9560 (todo) writes +0x98..+0xb4.
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0cc4 --vtable 0x005f0cc4.
//
// Size 0xb8: 0x004d3af0 (the 0x005f0f08 constructor, todo) allocates it with `push 0xb8` at 0x004d3b31
// (HeapAlloc(GetProcessHeap(), 0, n)); slot 3's farthest write is the byte at +0xb4.
//
// VTABLE: GP4 0x005f0cc4 (4 slots). 0 0x004c9510 (accepted); 1 0x004c9e80 (todo); 2 0x004a60c0 (accepted);
//   3 0x004c9560 (todo). Secondary vtable 0x005f0cbc (slot 0: the shared 0x004aa530, accepted).
// SIZE 0xb8
#ifndef GP4_TYPES_CLASS_005F0CC4_H
#define GP4_TYPES_CLASS_005F0CC4_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"

#pragma pack(push, 1)
struct Class_005f0cc4 : Class_005f0f38 {
    uint32_t values_068[7];  // 0x068 provisional: +0x68..+0x80, written by slot 1 0x004c9e80 (todo)
    uint16_t words_084[10];  // 0x084 provisional: +0x84..+0x96, written by slot 1 0x004c9e80 (todo)
    uint8_t flag_098;        // 0x098 confirmed: 0x004c9460 (w) | cleared by the constructor
    uint8_t field_099;       // 0x099 declared: decl in 0x004c9460
    uint16_t value_09a;      // 0x09a confirmed: 0x004c9460 (w) | set to 5000 by the constructor
    uint32_t field_09c;      // 0x09c confirmed: 0x004c9460 (w) | cleared by the constructor
    uint16_t value_0a0;      // 0x0a0 confirmed: 0x004c9460 (w) | cleared by the constructor
    uint16_t value_0a2;      // 0x0a2 confirmed: 0x004c9460 (w) | set to 5000 by the constructor
    uint32_t field_0a4;      // 0x0a4 confirmed: 0x004c9460 (w) | cleared by the constructor
    uint16_t value_0a8;      // 0x0a8 confirmed: 0x004c9460 (w) | cleared by the constructor
    uint32_t field_0aa;      // 0x0aa confirmed: 0x004c9460 (w) | set to -1 by the constructor; slot 3 (todo) also touches it
    uint32_t field_0ae;      // 0x0ae confirmed: 0x004c9460 (w) | set to -1 by the constructor
    uint8_t field_0b2;       // 0x0b2 provisional: written by slot 3 0x004c9560 (todo)
    uint8_t field_0b3;       // 0x0b3 provisional: written by slot 3 0x004c9560 (todo)
    uint8_t field_0b4;       // 0x0b4 provisional: written by slot 3 0x004c9560 (todo)
    uint8_t pad_0b5[0x3];
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0cc4, values_068) == 0x68, "Class_005f0cc4::values_068");
static_assert(offsetof(Class_005f0cc4, words_084) == 0x84, "Class_005f0cc4::words_084");
static_assert(offsetof(Class_005f0cc4, flag_098) == 0x98, "Class_005f0cc4::flag_098");
static_assert(offsetof(Class_005f0cc4, field_099) == 0x99, "Class_005f0cc4::field_099");
static_assert(offsetof(Class_005f0cc4, value_09a) == 0x9a, "Class_005f0cc4::value_09a");
static_assert(offsetof(Class_005f0cc4, field_09c) == 0x9c, "Class_005f0cc4::field_09c");
static_assert(offsetof(Class_005f0cc4, value_0a0) == 0xa0, "Class_005f0cc4::value_0a0");
static_assert(offsetof(Class_005f0cc4, value_0a2) == 0xa2, "Class_005f0cc4::value_0a2");
static_assert(offsetof(Class_005f0cc4, field_0a4) == 0xa4, "Class_005f0cc4::field_0a4");
static_assert(offsetof(Class_005f0cc4, value_0a8) == 0xa8, "Class_005f0cc4::value_0a8");
static_assert(offsetof(Class_005f0cc4, field_0aa) == 0xaa, "Class_005f0cc4::field_0aa");
static_assert(offsetof(Class_005f0cc4, field_0ae) == 0xae, "Class_005f0cc4::field_0ae");
static_assert(offsetof(Class_005f0cc4, field_0b2) == 0xb2, "Class_005f0cc4::field_0b2");
static_assert(offsetof(Class_005f0cc4, field_0b3) == 0xb3, "Class_005f0cc4::field_0b3");
static_assert(offsetof(Class_005f0cc4, field_0b4) == 0xb4, "Class_005f0cc4::field_0b4");
static_assert(sizeof(Class_005f0cc4) == 0xb8, "sizeof Class_005f0cc4");

#endif  // GP4_TYPES_CLASS_005F0CC4_H

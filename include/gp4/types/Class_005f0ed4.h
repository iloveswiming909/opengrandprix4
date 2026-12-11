// Class_005f0ed4: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0ed4.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 20).
// Derived from Class_005f0f38 (size 0x68, Class_005f0f38.h): its constructor runs 0x004d4800 first, then stores its
// own vtable pair at +0x0 and +0xc; its destructor body stores the pair and tail-jumps to 0x004d4990.
// Holds one object of class 0x005f9c2c (Class_005f9e9c.h) at +0x8c, and a set of words and dwords.
//   constructor          0x004d2330 deferred (ret 0xc): vtables 0x005f0ed4 / 0x005f0ecc; `new(0x28)` + 0x005ab7b0 (the
//                        0x005f9c2c constructor) into +0x8c; +0x6c = 3000, +0x6e = 10000, +0x70 = 14000; clears the
//                        other words; the four dwords +0x7a..+0x89 (unaligned) are cleared (`xor eax,eax` at 0x004d23c2, after 0x005ab780)
//   destructor body      0x004d2480 excluded
// Slot 0 0x004d2450 (accepted) is the deleting destructor; slot 3 0x004d28d0 (accepted) calls slot 0 of the
// secondary base at +0xc of the +0x8c object (vtable 0x005f9c24).
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0ed4 --vtable 0x005f0ed4.
//
// Size 0x90: the constructor of 0x005f0e6c, 0x004ce340 (todo), allocates one with HeapAlloc(0x90) at 0x004ce6f3 and
// runs 0x004d2330 on it (session 21); the constructor's farthest store is the dword at +0x8c.
//
// VTABLE: GP4 0x005f0ed4 (4 slots). 0 0x004d2450 (accepted); 1 0x004d4ab0 (deferred, shared); 2 0x004d4b00
//   (deferred, shared); 3 0x004d28d0 (accepted).
// SIZE 0x90
#ifndef GP4_TYPES_CLASS_005F0ED4_H
#define GP4_TYPES_CLASS_005F0ED4_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"

#pragma pack(push, 1)
struct Class_005f0ed4 : Class_005f0f38 {
    uint16_t field_068;     // 0x068 provisional: cleared by 0x004d2330 (todo)
    uint16_t field_06a;     // 0x06a provisional: cleared by 0x004d2330 (todo)
    uint16_t field_06c;     // 0x06c provisional: set to 3000 by 0x004d2330 (todo)
    uint16_t field_06e;     // 0x06e provisional: set to 10000 by 0x004d2330 (todo)
    uint16_t field_070;     // 0x070 provisional: set to 14000 by 0x004d2330 (todo)
    uint8_t pad_072[0x2];
    uint16_t field_074;     // 0x074 provisional: cleared by 0x004d2330 (todo)
    uint16_t field_076;     // 0x076 provisional: cleared by 0x004d2330 (todo)
    uint16_t field_078;     // 0x078 provisional: cleared by 0x004d2330 (todo)
    uint32_t values_07a[4]; // 0x07a provisional: each cleared by 0x004d2330 (deferred; `xor eax,eax` at 0x004d23c2); unaligned
    uint8_t pad_08a[0x2];
    void* held_08c;         // 0x08c confirmed: 0x004d28d0 (r) | a 0x005f9c2c object (Class_005f9e9c.h), new(0x28) in the constructor
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0ed4, field_068) == 0x68, "Class_005f0ed4::field_068");
static_assert(offsetof(Class_005f0ed4, field_06a) == 0x6a, "Class_005f0ed4::field_06a");
static_assert(offsetof(Class_005f0ed4, field_06c) == 0x6c, "Class_005f0ed4::field_06c");
static_assert(offsetof(Class_005f0ed4, field_06e) == 0x6e, "Class_005f0ed4::field_06e");
static_assert(offsetof(Class_005f0ed4, field_070) == 0x70, "Class_005f0ed4::field_070");
static_assert(offsetof(Class_005f0ed4, field_074) == 0x74, "Class_005f0ed4::field_074");
static_assert(offsetof(Class_005f0ed4, field_076) == 0x76, "Class_005f0ed4::field_076");
static_assert(offsetof(Class_005f0ed4, field_078) == 0x78, "Class_005f0ed4::field_078");
static_assert(offsetof(Class_005f0ed4, values_07a) == 0x7a, "Class_005f0ed4::values_07a");
static_assert(offsetof(Class_005f0ed4, held_08c) == 0x8c, "Class_005f0ed4::held_08c");
static_assert(sizeof(Class_005f0ed4) == 0x90, "sizeof Class_005f0ed4");

#endif  // GP4_TYPES_CLASS_005F0ED4_H

// Class_005f0eec: shared type, adopted 2026-12-17 by the desktop (production-5, laptop session 26 re-adoption) by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005f0eec.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 20).
// Derived from Class_005f0f38 (size 0x68, Class_005f0f38.h): its constructor runs 0x004d4800 first, then stores its
// own vtable pair at +0x0 and +0xc; its destructor body stores the pair and tail-jumps to 0x004d4990.
// Holds two objects of class 0x005f9c2c (Class_005f9e9c.h) at +0x9c and +0xa0, and a set of words and dwords.
//   constructor          0x004d2980 todo (ret 0xc): vtables 0x005f0eec / 0x005f0ee4; two `new(0x28)` + 0x005ab7b0
//                        into +0x9c and +0xa0; words +0x68..+0x86 and dwords +0x88..+0x94 from 0x005ab780 results
//                        and constants; +0x98 = 1.0f
//   destructor body      0x004d2b80 todo
// Slot 0 0x004d2b60 (accepted) is the deleting destructor; slot 3 0x004d2f40 (accepted) calls slot 0 of the
// secondary base at +0xc of both held objects.
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0eec --vtable 0x005f0eec.
//
// Size 0xa4: the constructor of 0x005f0e6c, 0x004ce340 (todo), allocates seven of these with HeapAlloc(0xa4) and runs
// 0x004d2980 on each (session 21); the constructor's farthest store is the dword at +0xa0.
//
// VTABLE: GP4 0x005f0eec (4 slots). 0 0x004d2b60 (accepted); 1 0x004d4ab0 (deferred, shared); 2 0x004d4b00
//   (deferred, shared); 3 0x004d2f40 (accepted).
// SIZE 0xa4
#ifndef GP4_TYPES_CLASS_005F0EEC_H
#define GP4_TYPES_CLASS_005F0EEC_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"

#pragma pack(push, 1)
struct Class_005f0eec : Class_005f0f38 {
    uint16_t words_068[5];  // 0x068 provisional: +0x68..+0x70, stored by 0x004d2980 (todo)
    uint8_t pad_072[0x2];
    uint16_t words_074[6];  // 0x074 provisional: +0x74..+0x7e, stored by 0x004d2980 (todo)
    uint8_t pad_080[0x2];
    uint16_t words_082[3];  // 0x082 provisional: +0x82..+0x86, cleared by 0x004d2980 (todo)
    uint32_t values_088[4]; // 0x088 provisional: stored by 0x004d2980 (todo)
    float scale_098;        // 0x098 provisional: set to 1.0f by 0x004d2980 (todo)
    void* held_09c;         // 0x09c confirmed: 0x004d2980 (rw), 0x004d2b80 (r), 0x004d2f40 (r) | a 0x005f9c2c object (Class_005f9e9c.h), new(0x28) in the constructor
    void* held_0a0;         // 0x0a0 confirmed: 0x004d2980 (rw), 0x004d2b80 (r), 0x004d2f40 (r) | a 0x005f9c2c object (Class_005f9e9c.h), new(0x28) in the constructor
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0eec, words_068) == 0x68, "Class_005f0eec::words_068");
static_assert(offsetof(Class_005f0eec, words_074) == 0x74, "Class_005f0eec::words_074");
static_assert(offsetof(Class_005f0eec, words_082) == 0x82, "Class_005f0eec::words_082");
static_assert(offsetof(Class_005f0eec, values_088) == 0x88, "Class_005f0eec::values_088");
static_assert(offsetof(Class_005f0eec, scale_098) == 0x98, "Class_005f0eec::scale_098");
static_assert(offsetof(Class_005f0eec, held_09c) == 0x9c, "Class_005f0eec::held_09c");
static_assert(offsetof(Class_005f0eec, held_0a0) == 0xa0, "Class_005f0eec::held_0a0");
static_assert(sizeof(Class_005f0eec) == 0xa4, "sizeof Class_005f0eec");

#endif  // GP4_TYPES_CLASS_005F0EEC_H

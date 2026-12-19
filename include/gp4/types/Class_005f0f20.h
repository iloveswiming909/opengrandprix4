// Class_005f0f20: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005f0f20.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 29).
// Derived from Class_005f0f38 (size 0x68, Class_005f0f38.h): its constructor runs 0x004d4800 first, then stores its
// own vtable pair at +0x0 and +0xc; its destructor body stores the pair and tail-jumps to 0x004d4990.
// The children_074 array of a Class_005f0e00 (Class_005f0e00.h): its constructor builds four of these.
//   constructor          0x004d3cf0 accepted (ret 0xc): vtables 0x005f0f20 / 0x005f0f18; base args (a0, a1, 0, 0,
//                        4); +0x68 = arg2
//   destructor body      0x004d3d60 accepted
// Slot 0 0x004d3d30 (accepted) is the deleting destructor; slot 1 0x004d43b0 (todo) writes the dwords +0x6c..+0x80
// and the words +0x84..+0x8a; slot 3 0x004d3d80 (todo) is empty of self fields.
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0f20 --vtable 0x005f0f20.
//
// Size 0x8c: 0x004cc8b0 (the Class_005f0e00 constructor, todo) allocates it four times with `push 0x8c`
// (HeapAlloc(GetProcessHeap(), 0, n), first at 0x004cc8a2); slot 1's farthest write is the word at +0x8a.
//
// VTABLE: GP4 0x005f0f20 (4 slots). 0 0x004d3d30 (accepted); 1 0x004d43b0 (todo); 2 0x004d4b00 (accepted,
//   shared); 3 0x004d3d80 (todo). Secondary vtable 0x005f0f18 (slot 0: the shared 0x004aa530, accepted).
// SIZE 0x8c
#ifndef GP4_TYPES_CLASS_005F0F20_H
#define GP4_TYPES_CLASS_005F0F20_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"

#pragma pack(push, 1)
struct Class_005f0f20 : Class_005f0f38 {
    uint32_t arg_068;        // 0x068 confirmed: 0x004d3cf0 (w) | the constructor's arg2
    uint32_t values_06c[6];  // 0x06c provisional: +0x6c..+0x80, written by slot 1 0x004d43b0 (todo)
    uint16_t words_084[4];   // 0x084 provisional: +0x84..+0x8a, written by slot 1 0x004d43b0 (todo)
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0f20, arg_068) == 0x68, "Class_005f0f20::arg_068");
static_assert(offsetof(Class_005f0f20, values_06c) == 0x6c, "Class_005f0f20::values_06c");
static_assert(offsetof(Class_005f0f20, words_084) == 0x84, "Class_005f0f20::words_084");
static_assert(sizeof(Class_005f0f20) == 0x8c, "sizeof Class_005f0f20");

#endif  // GP4_TYPES_CLASS_005F0F20_H

// Class_005f0cdc: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005f0cdc.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 29).
// Derived from Class_005f0f38 (size 0x68, Class_005f0f38.h): its constructor runs 0x004d4800 first, then stores its
// own vtable pair at +0x0 and +0xc; its destructor body stores the pair and tail-jumps to 0x004d4990.
// The smallest derived class of the family: only +0x68 and +0x6c beyond the base.
//   constructor          0x004ca200 accepted (ret 0xc): vtables 0x005f0cdc / 0x005f0cd4; base args (a0, a1, 0, 0,
//                        0); +0x68 = arg2, clears +0x6c
//   destructor body      0x004ca2a0 accepted
// Slot 0 0x004ca270 (accepted) is the deleting destructor; slot 1 0x004d4ab0 (accepted, shared); slot 3
// 0x004ca2c0 (todo) writes +0x6c. Built by 0x004d6cb0 (todo) into its owner's +0x228.
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0cdc --vtable 0x005f0cdc.
//
// Size 0x70: 0x004d6cb0 (todo) allocates it with `push 0x70` at 0x004d6dd9 (HeapAlloc(GetProcessHeap(), 0, n));
// its only fields are +0x68 and +0x6c.
//
// VTABLE: GP4 0x005f0cdc (4 slots). 0 0x004ca270 (accepted); 1 0x004d4ab0 (accepted, shared); 2 0x004d4b00
//   (accepted, shared); 3 0x004ca2c0 (todo). Secondary vtable 0x005f0cd4 (slot 0: the shared 0x004aa530,
//   accepted).
// SIZE 0x70
#ifndef GP4_TYPES_CLASS_005F0CDC_H
#define GP4_TYPES_CLASS_005F0CDC_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"

#pragma pack(push, 1)
struct Class_005f0cdc : Class_005f0f38 {
    uint32_t arg_068;        // 0x068 confirmed: 0x004ca200 (w) | the constructor's arg2
    uint32_t field_06c;      // 0x06c confirmed: 0x004ca200 (w) | cleared by the constructor, written by slot 3
                             //   0x004ca2c0 (todo)
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0cdc, arg_068) == 0x68, "Class_005f0cdc::arg_068");
static_assert(offsetof(Class_005f0cdc, field_06c) == 0x6c, "Class_005f0cdc::field_06c");
static_assert(sizeof(Class_005f0cdc) == 0x70, "sizeof Class_005f0cdc");

#endif  // GP4_TYPES_CLASS_005F0CDC_H

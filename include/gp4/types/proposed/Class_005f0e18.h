// Class_005f0e18: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 29).
// Derived from Class_005f0f38 (size 0x68, Class_005f0f38.h): its constructor runs 0x004d4800 first, then stores its
// own vtable pair at +0x0 and +0xc; its destructor body stores the pair and tail-jumps to 0x004d4990.
// A child of the 0x005f0f08 class (built by its constructor 0x004d3af0 into +0x70).
//   constructor          0x004ccd60 accepted (ret 0x8): vtables 0x005f0e18 / 0x005f0e10; base args (a0, a1, 0, 0,
//                        2); no fields of its own
//   destructor body      0x004ccdc0 accepted
// Slot 0 0x004ccd90 (accepted) is the deleting destructor; slot 1 0x004cd0e0 (accepted) walks the owner chain
// (its own +0x58 -> +0x74 -> +0x258 -> +0x58 ...) and caches seven object pointers into +0x68..+0x80 plus two
// word ids 0x3a / 0x3d into +0x84 / +0x86; slot 3 0x004ccde0 (todo) touches no field of its own.
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0e18 --vtable 0x005f0e18.
//
// Size 0x88: 0x004d3af0 (the 0x005f0f08 constructor, todo) allocates it with `push 0x88` at 0x004d3bc5
// (HeapAlloc(GetProcessHeap(), 0, n)); slot 1's farthest write is the word at +0x86.
//
// VTABLE: GP4 0x005f0e18 (4 slots). 0 0x004ccd90 (accepted); 1 0x004cd0e0 (accepted); 2 0x004d4b00 (accepted,
//   shared); 3 0x004ccde0 (todo). Secondary vtable 0x005f0e10 (slot 0: the shared 0x004aa530, accepted).
// SIZE 0x88
#ifndef GP4_TYPES_PROPOSED_CLASS_005F0E18_H
#define GP4_TYPES_PROPOSED_CLASS_005F0E18_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"

#pragma pack(push, 1)
struct Class_005f0e18 : Class_005f0f38 {
    void* objects_068[7];    // 0x068 confirmed: 0x004cd0e0 (rw) | seven pointers walked off the owner's
                             //   link_058 chain
    uint16_t id_084;         // 0x084 confirmed: 0x004cd0e0 (rw) | word 0x3a read off a chain object
    uint16_t id_086;         // 0x086 confirmed: 0x004cd0e0 (rw) | word 0x3d read off a chain object
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0e18, objects_068) == 0x68, "Class_005f0e18::objects_068");
static_assert(offsetof(Class_005f0e18, id_084) == 0x84, "Class_005f0e18::id_084");
static_assert(offsetof(Class_005f0e18, id_086) == 0x86, "Class_005f0e18::id_086");
static_assert(sizeof(Class_005f0e18) == 0x88, "sizeof Class_005f0e18");

#endif  // GP4_TYPES_PROPOSED_CLASS_005F0E18_H

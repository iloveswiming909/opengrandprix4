// Class_005f0e54: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0e54.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 29).
// Derived from Class_005f0f38 (size 0x68, Class_005f0f38.h): its constructor runs 0x004d4800 first, then stores its
// own vtable pair at +0x0 and +0xc; its destructor body stores the pair and tail-jumps to 0x004d4990.
// A child of the 0x005f0f08 class (built by its constructor 0x004d3af0 into +0x6c). Carries an embedded member
// object at +0x78 of the class whose vtable is 0x005f0efc (one slot): constructed by 0x004d3940 (accepted), destroyed by
// 0x004d39c0 (accepted, called from the destructor body); its method 0x004d39d0 (todo) is called by slot 1 below.
//   constructor          0x004cd5f0 accepted (ret 0x8): vtables 0x005f0e54 / 0x005f0e4c; base args (a0, a1, 0, 0,
//                        0); constructs the +0x78 member, clears +0x3cc
//   destructor body      0x004cd690 accepted: destroys the +0x78 member through 0x004d39c0
// Slot 0 0x004cd660 (accepted) is the deleting destructor; slot 1 0x004cd6f0 (accepted) caches the owner chain
// (its own +0x58 -> +0x74 -> +0x258) into +0x68..+0x74, clears +0x3cd and calls the member method 0x004d39d0;
// slot 3 0x004cd760 (todo) writes +0x3cd.
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0e54 --vtable 0x005f0e54.
//
// Size 0x3d0: 0x004d3af0 (the 0x005f0f08 constructor, todo) allocates it with `push 0x3d0` at 0x004d3b88
// (HeapAlloc(GetProcessHeap(), 0, n)); the next declared field after the member (+0x3cc) bounds the member at 0x354.
//
// VTABLE: GP4 0x005f0e54 (4 slots). 0 0x004cd660 (accepted); 1 0x004cd6f0 (accepted); 2 0x004d4b00 (accepted,
//   shared); 3 0x004cd760 (todo). Secondary vtable 0x005f0e4c (slot 0: the shared 0x004aa530, accepted).
//   The +0x78 member's own vtable is 0x005f0efc (one slot: 0 0x004d39a0 accepted).
// SIZE 0x3d0
#ifndef GP4_TYPES_CLASS_005F0E54_H
#define GP4_TYPES_CLASS_005F0E54_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"
#include "Class_005f0f38_members.h"

#pragma pack(push, 1)
struct Class_005f0e54 : Class_005f0f38 {
    void* owner_068;         // 0x068 confirmed: 0x004cd6f0 (w) | this->link_058 (the owner)
    void* inner_06c;         // 0x06c confirmed: 0x004cd6f0 (w) | the owner's +0x74
    void* block_070;         // 0x070 confirmed: 0x004cd6f0 (rw) | inner's +0x258 block, plus 0x14
    uint32_t held_074;       // 0x074 confirmed: 0x004cd6f0 (w) | inner's +0x238; also handed to 0x005a8950 as ecx
    Member_004d3940 member_078; // 0x078 confirmed: 0x004cd5f0 (a), 0x004cd690 (a), 0x004cd6f0 (a) | embedded member, constructor
                             //   0x004d3940 (accepted), destroyed by 0x004d39c0 (accepted); size bounded by flag_3cc
    uint8_t flag_3cc;        // 0x3cc confirmed: 0x004cd5f0 (w) | cleared by the constructor
    uint8_t flag_3cd;        // 0x3cd confirmed: 0x004cd6f0 (w) | cleared by slot 1, set to 1 by slot 3 0x004cd760 (todo)
    uint8_t pad_3ce[0x2];
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0e54, owner_068) == 0x68, "Class_005f0e54::owner_068");
static_assert(offsetof(Class_005f0e54, inner_06c) == 0x6c, "Class_005f0e54::inner_06c");
static_assert(offsetof(Class_005f0e54, block_070) == 0x70, "Class_005f0e54::block_070");
static_assert(offsetof(Class_005f0e54, held_074) == 0x74, "Class_005f0e54::held_074");
static_assert(offsetof(Class_005f0e54, member_078) == 0x78, "Class_005f0e54::member_078");
static_assert(offsetof(Class_005f0e54, flag_3cc) == 0x3cc, "Class_005f0e54::flag_3cc");
static_assert(offsetof(Class_005f0e54, flag_3cd) == 0x3cd, "Class_005f0e54::flag_3cd");
static_assert(sizeof(Class_005f0e54) == 0x3d0, "sizeof Class_005f0e54");

#endif  // GP4_TYPES_CLASS_005F0E54_H

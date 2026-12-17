// Class_005f0e00: shared type, adopted 2026-12-17 by the desktop (production-5, laptop session 26 re-adoption) by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005f0e00.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 20).
// Derived from Class_005f0f38 (size 0x68, Class_005f0f38.h): its constructor runs 0x004d4800 first, then stores its
// own vtable pair at +0x0 and +0xc; its destructor body stores the pair and tail-jumps to 0x004d4990.
// A node over five kinds of child objects of the same family (all built in its constructor):
//   constructor          0x004cc8b0 todo (ret 0x14): vtables 0x005f0e00 / 0x005f0df8; +0x6c = an argument; builds
//                        the children below (each through 0x004d4b50, deferred), else clears the slots; +0x8c and
//                        +0x8d from byte arguments, +0x90 = 0, +0x94 = 0xff, +0x68 = 0
//   destructor body      0x004ccb50 todo
// Slot 1 0x004ccb20 (accepted) is the deleting destructor; slot 2 0x004ccc10 (accepted) calls slot 1 of the children
// at +0x70 and +0x84, and when +0x8c is 1 also of the four at +0x74..+0x80 and of +0x88; slot 3 0x004ccc70 (todo).
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0e00 --vtable 0x005f0e00.
//
// Size 0x98: 0x004d6cb0 allocates it with 0x98 before calling 0x004cc8b0 (tools/laptop_vtable_coverage.py).
//
// VTABLE: GP4 0x005f0e00 (4 slots). 0 0x004ccb20 (accepted); 1 0x004ccc10 (accepted); 2 0x004d4b00 (deferred,
//   shared); 3 0x004ccc70 (todo).
// SIZE 0x98
#ifndef GP4_TYPES_CLASS_005F0E00_H
#define GP4_TYPES_CLASS_005F0E00_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"

#pragma pack(push, 1)
struct Class_005f0e00 : Class_005f0f38 {
    uint32_t field_068;     // 0x068 provisional: cleared by the constructor 0x004cc8b0 (todo)
    uint32_t arg_06c;       // 0x06c provisional: a constructor argument (0x004cc8b0, todo)
    void* child_070;        // 0x070 confirmed: 0x004ccb50 (r), 0x004ccc10 (r) | built by 0x004ce340 (the constructor of 0x005f0e6c); may be null
    void* children_074[4];  // 0x074 confirmed: 0x004ccb50 (r), 0x004ccc10 (r) | four objects built by 0x004d3cf0 (the constructor of 0x005f0f20), or null
    void* child_084;        // 0x084 confirmed: 0x004ccb50 (r), 0x004ccc10 (r) | built by 0x004cb8f0 (the constructor of 0x005f0db8); may be null
    void* child_088;        // 0x088 confirmed: 0x004ccb50 (r), 0x004ccc10 (r) | built by 0x004cd220 (the constructor of 0x005f0e3c), or null
    uint8_t mode_08c;       // 0x08c confirmed: 0x004ccb50 (r), 0x004ccc10 (r) | a constructor byte argument; slot 2 visits the +0x74 row and +0x88 only when it is 1
    uint8_t field_08d;      // 0x08d provisional: a constructor byte argument (0x004cc8b0, todo)
    uint8_t pad_08e[0x2];
    uint32_t field_090;     // 0x090 provisional: cleared by 0x004cc8b0 (todo)
    uint8_t field_094;      // 0x094 provisional: set to 0xff by 0x004cc8b0 (todo)
    uint8_t pad_095[0x3];
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0e00, field_068) == 0x68, "Class_005f0e00::field_068");
static_assert(offsetof(Class_005f0e00, arg_06c) == 0x6c, "Class_005f0e00::arg_06c");
static_assert(offsetof(Class_005f0e00, child_070) == 0x70, "Class_005f0e00::child_070");
static_assert(offsetof(Class_005f0e00, children_074) == 0x74, "Class_005f0e00::children_074");
static_assert(offsetof(Class_005f0e00, child_084) == 0x84, "Class_005f0e00::child_084");
static_assert(offsetof(Class_005f0e00, child_088) == 0x88, "Class_005f0e00::child_088");
static_assert(offsetof(Class_005f0e00, mode_08c) == 0x8c, "Class_005f0e00::mode_08c");
static_assert(offsetof(Class_005f0e00, field_08d) == 0x8d, "Class_005f0e00::field_08d");
static_assert(offsetof(Class_005f0e00, field_090) == 0x90, "Class_005f0e00::field_090");
static_assert(offsetof(Class_005f0e00, field_094) == 0x94, "Class_005f0e00::field_094");
static_assert(sizeof(Class_005f0e00) == 0x98, "sizeof Class_005f0e00");

#endif  // GP4_TYPES_CLASS_005F0E00_H

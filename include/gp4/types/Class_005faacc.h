// Class_005faacc: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005faacc.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005d8da0 todo: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005faacc
//   destructor           0x005d8e30 accepted: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005faacc --vtable 0x005faacc (build/types/classes/).
//
// Size 0x13c: `push 0x13c; call 0x00446a40` before `call 0x005d8da0` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005faacc (31 slots). Overrides of the base's slots:
//   0 0x005d8e10 (accepted); 1 0x005d8f60 (accepted); 2 0x005d9010 (accepted); 3 0x005d8fa0 (todo);
//   4 0x005d8ff0 (accepted); 5 0x005d90d0 (todo); 6 0x005d9140 (todo); 7 0x005d90b0 (accepted);
//   8 0x005d91d0 (deferred); 9 0x005d9030 (todo); 10 0x005d9080 (accepted); 11 0x005d9200 (accepted);
//   12 0x005d9210 (accepted); 13 0x005d9230 (todo); 17 0x005d8e90 (todo); 19 0x005d9260 (accepted);
//   25 0x005d8f10 (todo)
#ifndef GP4_TYPES_CLASS_005FAACC_H
#define GP4_TYPES_CLASS_005FAACC_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"

#pragma pack(push, 1)
// SIZE 0x13c
struct Class_005faacc : Class_005fa6b0 {
    union {
        struct {
            Member_005cd290 member_0e0;         // 0x0e0 confirmed: 0x005d8e30 (a), 0x005d8f60 (a) | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0xe0
        };
        uint8_t unk_0e0[0x40];  // byte view of member_0e0 passed to its methods by 0x005d8e30 and 0x005d8f60
    };
    uint32_t field_120;                 // 0x120 confirmed: 0x005d9210 (r)
    uint32_t field_124;                 // 0x124 confirmed: 0x005d9210 (w)
    int32_t field_128;                  // 0x128 confirmed: 0x005d9080 (w), 0x005d9210 (r) | also used as uint32_t
    int32_t field_12c;                  // 0x12c confirmed: 0x005d9080 (w), 0x005d9200 (r), 0x005d9210 (w) | also used as uint32_t
    int32_t field_130;                  // 0x130 confirmed: 0x005d8ff0 (w)
    int32_t field_134;                  // 0x134 confirmed: 0x005d8ff0 (w)
    uint8_t pad_138[0x4];
};
#pragma pack(pop)

static_assert(offsetof(Class_005faacc, member_0e0) == 0xe0, "Class_005faacc::member_0e0");
static_assert(offsetof(Class_005faacc, field_120) == 0x120, "Class_005faacc::field_120");
static_assert(offsetof(Class_005faacc, field_124) == 0x124, "Class_005faacc::field_124");
static_assert(offsetof(Class_005faacc, field_128) == 0x128, "Class_005faacc::field_128");
static_assert(offsetof(Class_005faacc, field_12c) == 0x12c, "Class_005faacc::field_12c");
static_assert(offsetof(Class_005faacc, field_130) == 0x130, "Class_005faacc::field_130");
static_assert(offsetof(Class_005faacc, field_134) == 0x134, "Class_005faacc::field_134");
static_assert(sizeof(Class_005faacc) == 0x13c, "sizeof Class_005faacc");

#endif  // GP4_TYPES_CLASS_005FAACC_H

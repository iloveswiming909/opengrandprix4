// Class_005fa228: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005fa228.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005c4d50 todo: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005fa228
//   destructor           0x005c4fb0 todo: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005fa228 --vtable 0x005fa228 (build/types/classes/).
//
// Size 0x3e0: `push 0x3e0; call 0x00446a40` before `call 0x005c4d50` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005fa228 (31 slots). Overrides of the base's slots:
//   0 0x005c4f90 (deferred); 1 0x005c5460 (todo); 2 0x005c5540 (todo); 3 0x005c5630 (todo);
//   5 0x005c56c0 (todo); 6 0x005c5870 (todo); 7 0x005c5ab0 (todo); 8 0x005c5ba0 (todo);
//   10 0x005c53b0 (accepted); 12 0x005c5430 (accepted); 14 0x005c68a0 (todo); 17 0x005c5150 (todo);
//   18 0x005c7350 (todo); 19 0x005c7830 (accepted); 20 0x005c7750 (todo); 22 0x005c54e0 (todo);
//   25 0x005c7010 (todo)
#ifndef GP4_TYPES_CLASS_005FA228_H
#define GP4_TYPES_CLASS_005FA228_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"

#pragma pack(push, 1)
// SIZE 0x3e0
struct Class_005fa228 : Class_005fa6b0 {
    uint8_t pad_0e0[0x18];
    uint32_t field_0f8;                 // 0x0f8 confirmed: 0x005c5430 (w)
    uint8_t pad_0fc[0x2c];
    Member_005cd290 member_128;         // 0x128 provisional: no accepted use or declaration | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0x128
    Member_005cd290 member_168;         // 0x168 provisional: no accepted use or declaration | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0x168
    Member_005bc2e0 member_1a8;         // 0x1a8 provisional: no accepted use or declaration | embedded member, constructor 0x005bc2e0 (accepted) called with ecx = this + 0x1a8
    Member_005bc2e0 member_1d4;         // 0x1d4 provisional: no accepted use or declaration | embedded member, constructor 0x005bc2e0 (accepted) called with ecx = this + 0x1d4
    Member_005bc2e0 member_200;         // 0x200 provisional: no accepted use or declaration | embedded member, constructor 0x005bc2e0 (accepted) called with ecx = this + 0x200
    Member_005bc2e0 member_22c;         // 0x22c provisional: no accepted use or declaration | embedded member, constructor 0x005bc2e0 (accepted) called with ecx = this + 0x22c
    uint8_t pad_258[0x8];
    Member_005bc2e0 member_260;         // 0x260 provisional: no accepted use or declaration | embedded member, constructor 0x005bc2e0 (accepted) called with ecx = this + 0x260
    uint8_t pad_28c[0xc4];
    Member_005cc800 member_350;         // 0x350 provisional: no accepted use or declaration | embedded member, constructor 0x005cc800 (accepted) called with ecx = this + 0x350
    uint8_t pad_370[0x10];
    uint8_t field_380;                  // 0x380 confirmed: 0x005c7830 (w)
    uint8_t pad_381[0x17];
    uint32_t field_398;                 // 0x398 confirmed: 0x005c5430 (r)
    uint32_t field_39c;                 // 0x39c confirmed: 0x005c5430 (w)
    int32_t field_3a0;                  // 0x3a0 confirmed: 0x005c53b0 (w), 0x005c5430 (r) | also used as uint32_t
    int32_t field_3a4;                  // 0x3a4 confirmed: 0x005c53b0 (w), 0x005c5430 (w) | also used as uint32_t
    uint32_t field_3a8;                 // 0x3a8 confirmed: 0x005c5430 (r)
    uint8_t pad_3ac[0x34];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa228, field_0f8) == 0xf8, "Class_005fa228::field_0f8");
static_assert(offsetof(Class_005fa228, member_128) == 0x128, "Class_005fa228::member_128");
static_assert(offsetof(Class_005fa228, member_168) == 0x168, "Class_005fa228::member_168");
static_assert(offsetof(Class_005fa228, member_1a8) == 0x1a8, "Class_005fa228::member_1a8");
static_assert(offsetof(Class_005fa228, member_1d4) == 0x1d4, "Class_005fa228::member_1d4");
static_assert(offsetof(Class_005fa228, member_200) == 0x200, "Class_005fa228::member_200");
static_assert(offsetof(Class_005fa228, member_22c) == 0x22c, "Class_005fa228::member_22c");
static_assert(offsetof(Class_005fa228, member_260) == 0x260, "Class_005fa228::member_260");
static_assert(offsetof(Class_005fa228, member_350) == 0x350, "Class_005fa228::member_350");
static_assert(offsetof(Class_005fa228, field_380) == 0x380, "Class_005fa228::field_380");
static_assert(offsetof(Class_005fa228, field_398) == 0x398, "Class_005fa228::field_398");
static_assert(offsetof(Class_005fa228, field_39c) == 0x39c, "Class_005fa228::field_39c");
static_assert(offsetof(Class_005fa228, field_3a0) == 0x3a0, "Class_005fa228::field_3a0");
static_assert(offsetof(Class_005fa228, field_3a4) == 0x3a4, "Class_005fa228::field_3a4");
static_assert(offsetof(Class_005fa228, field_3a8) == 0x3a8, "Class_005fa228::field_3a8");
static_assert(sizeof(Class_005fa228) == 0x3e0, "sizeof Class_005fa228");

#endif  // GP4_TYPES_CLASS_005FA228_H

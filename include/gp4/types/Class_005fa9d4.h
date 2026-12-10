// Class_005fa9d4: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005fa9d4.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005d7210 todo: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005fa9d4
//   destructor           0x005d72d0 todo: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005fa9d4 --vtable 0x005fa9d4 (build/types/classes/).
//
// Size 0x744: `push 0x744; call 0x00446a40` before `call 0x005d7210` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005fa9d4 (31 slots). Overrides of the base's slots:
//   0 0x005d72b0 (deferred); 1 0x005d7b80 (todo); 2 0x005d79e0 (accepted); 3 0x005d7c60 (todo);
//   5 0x005d7d10 (todo); 6 0x005d7e10 (todo); 7 0x005d7a10 (accepted); 8 0x005d7f60 (todo);
//   9 0x005d7360 (accepted); 10 0x005d7fb0 (accepted); 11 0x005d7fe0 (accepted); 12 0x005d7ff0 (accepted);
//   13 0x005d8030 (todo); 14 0x005d80a0 (accepted); 15 0x005d8310 (accepted); 16 0x005d8360 (accepted);
//   17 0x005d7390 (todo); 19 0x005d80d0 (todo); 20 0x005d8300 (accepted); 21 0x005d7a30 (todo);
//   23 0x005d7cd0 (accepted); 25 0x005d7880 (todo)
#ifndef GP4_TYPES_CLASS_005FA9D4_H
#define GP4_TYPES_CLASS_005FA9D4_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"
#include "Class_005fa138.h"

#pragma pack(push, 1)
// SIZE 0x744
struct Class_005fa9d4 : Class_005fa6b0 {
    Member_005cd290 member_0e0;         // 0x0e0 provisional: no accepted use or declaration | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0xe0
    Class_005fa138 member_120;          // 0x120 confirmed: 0x005d7cd0 (ar), 0x005d8310 (r) | embedded Class_005fa138 (constructor 0x005bd350 called with ecx = this + 0x120)
    uint8_t pad_700[0x8];
    float field_708;                    // 0x708 confirmed: 0x005d7ff0 (r), 0x005d8310 (w) | written as float by 0x005d7ff0; also read as uint32_t
    float field_70c;                    // 0x70c confirmed: 0x005d7ff0 (w), 0x005d8310 (w), 0x005d8360 (r) | read and written as float; also written as uint32_t
    int32_t field_710;                  // 0x710 confirmed: 0x005d8300 (r)
    uint8_t pad_714[0x4];
    int32_t field_718;                  // 0x718 confirmed: 0x005d7ff0 (r), 0x005d80a0 (w) | also used as uint32_t
    int32_t field_71c;                  // 0x71c confirmed: 0x005d7ff0 (w), 0x005d80a0 (w) | also used as uint32_t
    int32_t field_720;                  // 0x720 confirmed: 0x005d7360 (w), 0x005d7ff0 (r) | also used as uint32_t
    int32_t field_724;                  // 0x724 confirmed: 0x005d7360 (w), 0x005d7ff0 (w) | also used as uint32_t
    int32_t field_728;                  // 0x728 confirmed: 0x005d7fb0 (w), 0x005d7ff0 (r) | also used as uint32_t
    int32_t field_72c;                  // 0x72c confirmed: 0x005d7fb0 (w), 0x005d7fe0 (r), 0x005d7ff0 (w) | also used as uint32_t
    uint8_t pad_730[0x8];
    uint32_t field_738;                 // 0x738 confirmed: 0x005d7cd0 (r)
    uint8_t pad_73c[0x8];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa9d4, member_0e0) == 0xe0, "Class_005fa9d4::member_0e0");
static_assert(offsetof(Class_005fa9d4, member_120) == 0x120, "Class_005fa9d4::member_120");
static_assert(offsetof(Class_005fa9d4, field_708) == 0x708, "Class_005fa9d4::field_708");
static_assert(offsetof(Class_005fa9d4, field_70c) == 0x70c, "Class_005fa9d4::field_70c");
static_assert(offsetof(Class_005fa9d4, field_710) == 0x710, "Class_005fa9d4::field_710");
static_assert(offsetof(Class_005fa9d4, field_718) == 0x718, "Class_005fa9d4::field_718");
static_assert(offsetof(Class_005fa9d4, field_71c) == 0x71c, "Class_005fa9d4::field_71c");
static_assert(offsetof(Class_005fa9d4, field_720) == 0x720, "Class_005fa9d4::field_720");
static_assert(offsetof(Class_005fa9d4, field_724) == 0x724, "Class_005fa9d4::field_724");
static_assert(offsetof(Class_005fa9d4, field_728) == 0x728, "Class_005fa9d4::field_728");
static_assert(offsetof(Class_005fa9d4, field_72c) == 0x72c, "Class_005fa9d4::field_72c");
static_assert(offsetof(Class_005fa9d4, field_738) == 0x738, "Class_005fa9d4::field_738");
static_assert(sizeof(Class_005fa9d4) == 0x744, "sizeof Class_005fa9d4");

#endif  // GP4_TYPES_CLASS_005FA9D4_H

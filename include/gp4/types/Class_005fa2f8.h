// Class_005fa2f8: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005fa2f8.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005c9060 todo: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005fa2f8
//   destructor           0x005c9200 todo: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005fa2f8 --vtable 0x005fa2f8 (build/types/classes/).
//
// Size 0x3dc: `push 0x3dc; call 0x00446a40` before `call 0x005c9060` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005fa2f8 (31 slots). Overrides of the base's slots:
//   0 0x005c91e0 (accepted); 1 0x005c9480 (todo); 2 0x005c9630 (todo); 3 0x005c9710 (todo);
//   5 0x005c97b0 (todo); 6 0x005c9960 (todo); 7 0x005c9b70 (todo); 8 0x005ca3e0 (todo); 9 0x005ca260 (todo);
//   10 0x005ca340 (todo); 12 0x005c9fc0 (todo); 14 0x005c9c70 (accepted); 17 0x005c92f0 (todo);
//   18 0x005caad0 (todo); 19 0x005ca5e0 (todo); 20 0x005ca840 (accepted); 21 0x005ca790 (todo);
//   22 0x005ca570 (todo); 23 0x005c9920 (accepted); 24 0x005cace0 (todo); 25 0x005c94f0 (todo)
#ifndef GP4_TYPES_CLASS_005FA2F8_H
#define GP4_TYPES_CLASS_005FA2F8_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"
#include "Class_005fa8cc.h"

#pragma pack(push, 1)
// SIZE 0x3dc
struct Class_005fa2f8 : Class_005fa6b0 {
    Member_005cd290 member_0e0;         // 0x0e0 provisional: no accepted use or declaration | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0xe0
    Member_005cd290 member_120;         // 0x120 provisional: no accepted use or declaration | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0x120
    uint8_t pad_160[0x14];
    uint8_t unk_174;  // 0x174 confirmed: 0x005ca840 (r) | gap byte tested before the virtual call through member_180
    uint8_t unk_175;  // 0x175 confirmed: 0x005ca840 (w) | gap byte set by 0x005ca840
    uint8_t pad_176[0xa];
    Class_005fa8cc member_180;          // 0x180 provisional: no accepted use or declaration | embedded Class_005fa8cc (constructor 0x005d44f0 called with ecx = this + 0x180)
    uint8_t pad_35c[0x68];
    int32_t field_3c4;                  // 0x3c4 confirmed: 0x005c9920 (r)
    void* field_3c8;                    // 0x3c8 confirmed: 0x005c9920 (r) | pointer; the accepted code types it as uint32_t*
    uint8_t pad_3cc[0x10];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa2f8, member_0e0) == 0xe0, "Class_005fa2f8::member_0e0");
static_assert(offsetof(Class_005fa2f8, member_120) == 0x120, "Class_005fa2f8::member_120");
static_assert(offsetof(Class_005fa2f8, member_180) == 0x180, "Class_005fa2f8::member_180");
static_assert(offsetof(Class_005fa2f8, unk_174) == 0x174, "Class_005fa2f8::unk_174");
static_assert(offsetof(Class_005fa2f8, unk_175) == 0x175, "Class_005fa2f8::unk_175");
static_assert(offsetof(Class_005fa2f8, field_3c4) == 0x3c4, "Class_005fa2f8::field_3c4");
static_assert(offsetof(Class_005fa2f8, field_3c8) == 0x3c8, "Class_005fa2f8::field_3c8");
static_assert(sizeof(Class_005fa2f8) == 0x3dc, "sizeof Class_005fa2f8");

#endif  // GP4_TYPES_CLASS_005FA2F8_H

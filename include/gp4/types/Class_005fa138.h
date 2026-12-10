// Class_005fa138: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005fa138.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005bd350 todo: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005fa138
//   destructor           0x005bd470 todo: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005fa138 --vtable 0x005fa138 (build/types/classes/).
//
// Size 0x5e0: `push 0x5e0; call 0x00446a40` before `call 0x005bd350` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005fa138 (31 slots). Overrides of the base's slots:
//   0 0x005bd450 (accepted); 1 0x005bde80 (accepted); 2 0x005bdff0 (todo); 3 0x005bdef0 (todo);
//   5 0x005bd9c0 (todo); 6 0x005bdb20 (todo); 7 0x005be0e0 (todo); 8 0x005be620 (todo);
//   12 0x005be880 (accepted); 13 0x005be8a0 (todo); 14 0x005be6e0 (todo); 15 0x005be7b0 (todo);
//   16 0x005be950 (accepted); 17 0x005bd540 (todo); 18 0x005bfc30 (todo); 19 0x005be210 (todo);
//   22 0x005c0100 (todo); 23 0x005bdda0 (accepted); 25 0x005bff30 (todo); 26 0x005bfec0 (accepted);
//   27 0x005bff00 (accepted); 28 0x005bde00 (todo); 30 0x005bfe80 (todo)
#ifndef GP4_TYPES_CLASS_005FA138_H
#define GP4_TYPES_CLASS_005FA138_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"

#pragma pack(push, 1)
// SIZE 0x5e0
struct Class_005fa138 : Class_005fa6b0 {
    Member_005c0250 member_0e0;         // 0x0e0 provisional: no accepted use or declaration | embedded member, constructor 0x005c0250 (accepted) called with ecx = this + 0xe0
    Member_005ceed0 member_0f4;         // 0x0f4 confirmed: 0x005bde80 (r) | embedded member, constructor 0x005ceed0 (accepted) called with ecx = this + 0xf4
    uint8_t pad_138[0x14];
    void* field_14c;                    // 0x14c confirmed: 0x005bfec0 (r) | pointer; the accepted code types it as int32_t*
    uint8_t pad_150[0x4];
    void* field_154;                    // 0x154 confirmed: 0x005bde80 (r) | pointer; the accepted code types it as void*
    uint8_t pad_158[0x1c];
    void* field_174;                    // 0x174 confirmed: 0x005bff00 (r) | pointer; the accepted code types it as Node_005bff00*
    int32_t field_178;                  // 0x178 confirmed: 0x005bdda0 (r)
    uint8_t pad_17c[0x4];
    uint32_t field_180;                 // 0x180 confirmed: 0x005be880 (r)
    float field_184;                    // 0x184 confirmed: 0x005be880 (w), 0x005be950 (r) | read as float by 0x005be880; also written as uint32_t by 0x005be950
    uint32_t field_188;                 // 0x188 confirmed: 0x005be880 (r)
    uint32_t field_18c;                 // 0x18c confirmed: 0x005be880 (w)
    uint8_t pad_190[0x43c];
    void* field_5cc;                    // 0x5cc confirmed: 0x005bfec0 (r) | pointer; the accepted code types it as Unknown_005bfec0*
    uint8_t pad_5d0[0x10];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa138, member_0e0) == 0xe0, "Class_005fa138::member_0e0");
static_assert(offsetof(Class_005fa138, member_0f4) == 0xf4, "Class_005fa138::member_0f4");
static_assert(offsetof(Class_005fa138, field_14c) == 0x14c, "Class_005fa138::field_14c");
static_assert(offsetof(Class_005fa138, field_154) == 0x154, "Class_005fa138::field_154");
static_assert(offsetof(Class_005fa138, field_174) == 0x174, "Class_005fa138::field_174");
static_assert(offsetof(Class_005fa138, field_178) == 0x178, "Class_005fa138::field_178");
static_assert(offsetof(Class_005fa138, field_180) == 0x180, "Class_005fa138::field_180");
static_assert(offsetof(Class_005fa138, field_184) == 0x184, "Class_005fa138::field_184");
static_assert(offsetof(Class_005fa138, field_188) == 0x188, "Class_005fa138::field_188");
static_assert(offsetof(Class_005fa138, field_18c) == 0x18c, "Class_005fa138::field_18c");
static_assert(offsetof(Class_005fa138, field_5cc) == 0x5cc, "Class_005fa138::field_5cc");
static_assert(sizeof(Class_005fa138) == 0x5e0, "sizeof Class_005fa138");

#endif  // GP4_TYPES_CLASS_005FA138_H

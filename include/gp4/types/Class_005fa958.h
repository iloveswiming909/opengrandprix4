// Class_005fa958: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005fa958.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005d5800 todo: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005fa958
//   destructor           0x005d5980 todo: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005fa958 --vtable 0x005fa958 (build/types/classes/).
//
// Size 0x1f54: `push 0x1f54; call 0x00446a40` before `call 0x005d5800` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005fa958 (31 slots). Overrides of the base's slots:
//   0 0x005d5960 (deferred); 1 0x005d6760 (todo); 2 0x005d65a0 (todo); 3 0x005d6830 (todo);
//   5 0x005d61f0 (todo); 6 0x005d6320 (todo); 7 0x005d6560 (todo); 8 0x005d6c90 (todo); 9 0x005d60b0 (todo);
//   10 0x005d6150 (todo); 11 0x005d6db0 (accepted); 12 0x005d6dd0 (accepted); 13 0x005d6e40 (todo);
//   14 0x005d6040 (todo); 17 0x005d5a40 (todo); 18 0x005d6fe0 (todo); 19 0x005d6ea0 (todo);
//   20 0x005d6fa0 (accepted); 22 0x005d6fc0 (deferred); 23 0x005d64f0 (todo); 24 0x005d6bf0 (accepted);
//   25 0x005d7140 (todo)
#ifndef GP4_TYPES_CLASS_005FA958_H
#define GP4_TYPES_CLASS_005FA958_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"
#include "Class_005fa138.h"

#pragma pack(push, 1)
// SIZE 0x1f54
struct Class_005fa958 : Class_005fa6b0 {
    Member_005cd290 member_0e0;         // 0x0e0 provisional: no accepted use or declaration | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0xe0
    Member_005cd290 member_120;         // 0x120 provisional: no accepted use or declaration | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0x120
    Class_005fa138 member_160[5];       // 0x160 provisional: no accepted use or declaration | embedded Class_005fa138 (constructor 0x005bd350 called with ecx = this + 0x160, 5 times at stride 0x5e0)
    uint8_t pad_1ec0[0x4];
    uint8_t field_1ec4;                 // 0x1ec4 confirmed: 0x005d6fa0 (w)
    uint8_t pad_1ec5[0x13];
    union {
        struct {
            uint32_t field_1ed8;                // 0x1ed8 confirmed: 0x005d6dd0 (r, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            uint32_t field_1edc;                // 0x1edc confirmed: 0x005d6dd0 (r, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            uint32_t field_1ee0;                // 0x1ee0 confirmed: 0x005d6dd0 (r, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            uint32_t field_1ee4;                // 0x1ee4 confirmed: 0x005d6dd0 (r, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            uint32_t field_1ee8;                // 0x1ee8 confirmed: 0x005d6dd0 (w, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            uint32_t field_1eec;                // 0x1eec confirmed: 0x005d6dd0 (w, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            int32_t field_1ef0;                 // 0x1ef0 confirmed: 0x005d6db0 (r), 0x005d6dd0 (w, aligned copy) | also used as uint32_t; element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            int32_t field_1ef4;                 // 0x1ef4 confirmed: 0x005d6db0 (r), 0x005d6dd0 (w, aligned copy) | also used as uint32_t; element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
        };
        struct {
            uint32_t unk_1ed8[4];  // aligned-copy source view of field_1ed8..field_1ee4 used by 0x005d6dd0
            uint32_t unk_1ee8[4];  // aligned-copy destination view of field_1ee8..field_1ef4 used by 0x005d6dd0
        };
    };
    uint32_t field_1ef8;                // 0x1ef8 confirmed: 0x005d6dd0 (r)
    uint32_t field_1efc;                // 0x1efc confirmed: 0x005d6dd0 (w)
    uint32_t field_1f00;                // 0x1f00 confirmed: 0x005d6dd0 (r)
    uint32_t field_1f04;                // 0x1f04 confirmed: 0x005d6dd0 (w)
    uint32_t field_1f08;                // 0x1f08 confirmed: 0x005d6dd0 (r)
    uint32_t field_1f0c;                // 0x1f0c confirmed: 0x005d6dd0 (w)
    uint32_t field_1f10;                // 0x1f10 confirmed: 0x005d6dd0 (r)
    uint32_t field_1f14;                // 0x1f14 confirmed: 0x005d6dd0 (w)
    uint8_t pad_1f18[0x2c];
    uint32_t field_1f44;                // 0x1f44 confirmed: 0x005d6dd0 (w)
    uint8_t pad_1f48[0xc];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa958, member_0e0) == 0xe0, "Class_005fa958::member_0e0");
static_assert(offsetof(Class_005fa958, member_120) == 0x120, "Class_005fa958::member_120");
static_assert(offsetof(Class_005fa958, member_160) == 0x160, "Class_005fa958::member_160");
static_assert(offsetof(Class_005fa958, field_1ec4) == 0x1ec4, "Class_005fa958::field_1ec4");
static_assert(offsetof(Class_005fa958, field_1ed8) == 0x1ed8, "Class_005fa958::field_1ed8");
static_assert(offsetof(Class_005fa958, field_1edc) == 0x1edc, "Class_005fa958::field_1edc");
static_assert(offsetof(Class_005fa958, field_1ee0) == 0x1ee0, "Class_005fa958::field_1ee0");
static_assert(offsetof(Class_005fa958, field_1ee4) == 0x1ee4, "Class_005fa958::field_1ee4");
static_assert(offsetof(Class_005fa958, field_1ee8) == 0x1ee8, "Class_005fa958::field_1ee8");
static_assert(offsetof(Class_005fa958, field_1eec) == 0x1eec, "Class_005fa958::field_1eec");
static_assert(offsetof(Class_005fa958, field_1ef0) == 0x1ef0, "Class_005fa958::field_1ef0");
static_assert(offsetof(Class_005fa958, field_1ef4) == 0x1ef4, "Class_005fa958::field_1ef4");
static_assert(offsetof(Class_005fa958, field_1ef8) == 0x1ef8, "Class_005fa958::field_1ef8");
static_assert(offsetof(Class_005fa958, field_1efc) == 0x1efc, "Class_005fa958::field_1efc");
static_assert(offsetof(Class_005fa958, field_1f00) == 0x1f00, "Class_005fa958::field_1f00");
static_assert(offsetof(Class_005fa958, field_1f04) == 0x1f04, "Class_005fa958::field_1f04");
static_assert(offsetof(Class_005fa958, field_1f08) == 0x1f08, "Class_005fa958::field_1f08");
static_assert(offsetof(Class_005fa958, field_1f0c) == 0x1f0c, "Class_005fa958::field_1f0c");
static_assert(offsetof(Class_005fa958, field_1f10) == 0x1f10, "Class_005fa958::field_1f10");
static_assert(offsetof(Class_005fa958, field_1f14) == 0x1f14, "Class_005fa958::field_1f14");
static_assert(offsetof(Class_005fa958, field_1f44) == 0x1f44, "Class_005fa958::field_1f44");
static_assert(sizeof(Class_005fa958) == 0x1f54, "sizeof Class_005fa958");

#endif  // GP4_TYPES_CLASS_005FA958_H

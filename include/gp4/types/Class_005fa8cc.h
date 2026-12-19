// Class_005fa8cc: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005fa8cc.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005d44f0 todo: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005fa8cc
//   destructor           0x005d45d0 accepted: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005fa8cc --vtable 0x005fa8cc (build/types/classes/).
//
// Size 0x1dc: `push 0x1dc; call 0x00446a40` before `call 0x005d44f0` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005fa8cc (31 slots). Overrides of the base's slots:
//   0 0x005d45b0 (accepted); 1 0x005d4ff0 (todo); 2 0x005d4c30 (accepted); 3 0x005d5060 (todo);
//   5 0x005d4a40 (todo); 6 0x005d4b10 (todo); 7 0x005d4c60 (accepted); 8 0x005d5220 (todo);
//   9 0x005d4910 (todo); 10 0x005d49a0 (todo); 11 0x005d5260 (accepted); 12 0x005d5280 (accepted);
//   13 0x005d52c0 (todo); 17 0x005d4640 (todo); 18 0x005d5570 (todo); 19 0x005d54c0 (todo);
//   20 0x005d5550 (accepted); 22 0x005d4a10 (accepted)
#ifndef GP4_TYPES_CLASS_005FA8CC_H
#define GP4_TYPES_CLASS_005FA8CC_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"

#pragma pack(push, 1)
// SIZE 0x1dc
struct Class_005fa8cc : Class_005fa6b0 {
    Member_005cd290 member_0e0;         // 0x0e0 confirmed: 0x005d45d0 (a) | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0xe0
    union {
        struct {
            Member_005cd290 member_120;         // 0x120 confirmed: 0x005d45d0 (a) | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0x120
        };
        uint8_t unk_120[0x40];  // byte view of member_120 passed to 0x005ae990 by 0x005d45d0
    };
    uint8_t pad_160[0x10];
    int32_t field_170;                  // 0x170 confirmed: 0x005d4a10 (r)
    uint8_t pad_174[0x4];
    union {
        struct {
            uint32_t field_178;                 // 0x178 confirmed: 0x005d5280 (r, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            uint32_t field_17c;                 // 0x17c confirmed: 0x005d5280 (r, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            uint32_t field_180;                 // 0x180 confirmed: 0x005d5280 (r, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            uint32_t field_184;                 // 0x184 confirmed: 0x005d5280 (r, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            uint32_t field_188;                 // 0x188 confirmed: 0x005d5280 (w, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            int32_t field_18c;                  // 0x18c confirmed: 0x005d5260 (r), 0x005d5280 (w, aligned copy) | also used as uint32_t; element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            uint32_t field_190;                 // 0x190 confirmed: 0x005d5280 (w, aligned copy) | element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
            int32_t field_194;                  // 0x194 confirmed: 0x005d5260 (r), 0x005d5280 (w, aligned copy) | also used as uint32_t; element of a block copy, one field of the same width: evidence (owner answer 2026-12-10 (3))
        };
        struct {
            uint32_t unk_178[4];  // aligned-copy source view of field_178..field_184 used by 0x005d5280
            uint32_t unk_188[4];  // aligned-copy destination view of field_188..field_194 used by 0x005d5280
        };
    };
    uint8_t pad_198[0x34];
    int32_t field_1cc;                  // 0x1cc confirmed: 0x005d5550 (r)
    uint8_t pad_1d0[0x8];
    uint8_t field_1d8;                  // 0x1d8 confirmed: 0x005d5550 (w)
    uint8_t pad_1d9[0x3];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa8cc, member_0e0) == 0xe0, "Class_005fa8cc::member_0e0");
static_assert(offsetof(Class_005fa8cc, member_120) == 0x120, "Class_005fa8cc::member_120");
static_assert(offsetof(Class_005fa8cc, field_170) == 0x170, "Class_005fa8cc::field_170");
static_assert(offsetof(Class_005fa8cc, field_178) == 0x178, "Class_005fa8cc::field_178");
static_assert(offsetof(Class_005fa8cc, field_17c) == 0x17c, "Class_005fa8cc::field_17c");
static_assert(offsetof(Class_005fa8cc, field_180) == 0x180, "Class_005fa8cc::field_180");
static_assert(offsetof(Class_005fa8cc, field_184) == 0x184, "Class_005fa8cc::field_184");
static_assert(offsetof(Class_005fa8cc, field_188) == 0x188, "Class_005fa8cc::field_188");
static_assert(offsetof(Class_005fa8cc, field_18c) == 0x18c, "Class_005fa8cc::field_18c");
static_assert(offsetof(Class_005fa8cc, field_190) == 0x190, "Class_005fa8cc::field_190");
static_assert(offsetof(Class_005fa8cc, field_194) == 0x194, "Class_005fa8cc::field_194");
static_assert(offsetof(Class_005fa8cc, field_1cc) == 0x1cc, "Class_005fa8cc::field_1cc");
static_assert(offsetof(Class_005fa8cc, field_1d8) == 0x1d8, "Class_005fa8cc::field_1d8");
static_assert(sizeof(Class_005fa8cc) == 0x1dc, "sizeof Class_005fa8cc");

#endif  // GP4_TYPES_CLASS_005FA8CC_H

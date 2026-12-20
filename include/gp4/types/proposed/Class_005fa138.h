// Class_005fa138: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005bd350 accepted: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005fa138
//   destructor           0x005bd470 accepted: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005fa138 --vtable 0x005fa138 (build/types/classes/).
//
// Size 0x5e0: `push 0x5e0; call 0x00446a40` before `call 0x005bd350` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005fa138 (31 slots). Overrides of the base's slots:
//   0 0x005bd450 (accepted); 1 0x005bde80 (accepted); 2 0x005bdff0 (accepted-runtime);
//   3 0x005bdef0 (accepted); 5 0x005bd9c0 (accepted-runtime); 6 0x005bdb20 (accepted);
//   7 0x005be0e0 (accepted); 8 0x005be620 (accepted); 12 0x005be880 (accepted); 13 0x005be8a0 (accepted);
//   14 0x005be6e0 (accepted); 15 0x005be7b0 (accepted); 16 0x005be950 (accepted); 17 0x005bd540 (accepted);
//   18 0x005bfc30 (accepted); 19 0x005be210 (accepted-runtime); 22 0x005c0100 (accepted);
//   23 0x005bdda0 (accepted); 25 0x005bff30 (deferred); 26 0x005bfec0 (accepted); 27 0x005bff00 (accepted);
//   28 0x005bde00 (accepted); 30 0x005bfe80 (accepted)
#ifndef GP4_TYPES_PROPOSED_CLASS_005FA138_H
#define GP4_TYPES_PROPOSED_CLASS_005FA138_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"

#pragma pack(push, 1)
// SIZE 0x5e0
struct Class_005fa138 : Class_005fa6b0 {
    Member_005c0250 member_0e0;         // 0x0e0 provisional: no accepted use or declaration | embedded member, constructor 0x005c0250 (accepted) called with ecx = this + 0xe0
    Member_005ceed0 member_0f4;         // 0x0f4 confirmed: 0x005bd350 (a), 0x005bd470 (a), 0x005bde80 (a), 0x005bdef0 (a) +5 | embedded member, constructor 0x005ceed0 (accepted) called with ecx = this + 0xf4
    uint32_t field_138;                 // 0x138 confirmed: 0x005bd350 (w), 0x005be0e0 (r), 0x005be620 (r), 0x005bfc30 (r) +1
    uint32_t field_13c;                 // 0x13c confirmed: 0x005bfc30 (r)
    int32_t field_140;                  // 0x140 confirmed: 0x005bd350 (w), 0x005bd540 (r), 0x005bdef0 (r), 0x005be6e0 (r) +2 | also used as uint32_t
    uint8_t pad_144[0x4];
    uint32_t field_148;                 // 0x148 confirmed: 0x005bd350 (w)
    void* field_14c;                    // 0x14c confirmed: 0x005bd350 (w), 0x005bd540 (w), 0x005bde00 (r), 0x005be0e0 (w) +2 | pointer; the accepted code types it as int32_t*
    void* field_150;                    // 0x150 confirmed: 0x005bd350 (w), 0x005bd540 (rw), 0x005bdff0 (r), 0x005be0e0 (rw) | pointer; the accepted code types it as void*
    void* field_154;                    // 0x154 confirmed: 0x005bd350 (w), 0x005bd540 (w), 0x005bde80 (r), 0x005bdef0 (r) +3 | pointer; the accepted code types it as void*
    void* field_158;                    // 0x158 confirmed: 0x005bd350 (w), 0x005bd470 (r), 0x005bdff0 (r), 0x005bff30 (rw) | pointer; the accepted code types it as void*
    uint8_t field_15c;                  // 0x15c confirmed: 0x005bd350 (w), 0x005bd540 (r), 0x005be0e0 (r)
    uint8_t pad_15d[0x3];
    int32_t field_160;                  // 0x160 confirmed: 0x005bd350 (w), 0x005bd9c0 (a), 0x005bdb20 (ar) | also used as uint32_t
    float field_164;                    // 0x164 confirmed: 0x005bd350 (w), 0x005bd540 (r) | also used as uint32_t
    float field_168;                    // 0x168 confirmed: 0x005bd350 (w), 0x005bfc30 (w) | also used as uint32_t
    float field_16c;                    // 0x16c confirmed: 0x005bd350 (w), 0x005bfc30 (w) | also used as uint32_t
    void* field_170;                    // 0x170 confirmed: 0x005bd350 (w), 0x005be0e0 (rw), 0x005be620 (r), 0x005bfc30 (r) | pointer; the accepted code types it as HitNode_005bfc30*, Node_005be620*, uint8_t*
    void* field_174;                    // 0x174 confirmed: 0x005bd350 (w), 0x005bd470 (rw), 0x005bd9c0 (r), 0x005bdb20 (rw) +4 | pointer; the accepted code types it as Node_005bff00*
    int32_t field_178;                  // 0x178 confirmed: 0x005bd540 (r), 0x005bd9c0 (a), 0x005bdb20 (a), 0x005bdda0 (r) +4
    int32_t field_17c;                  // 0x17c confirmed: 0x005bd540 (r), 0x005bd9c0 (a), 0x005bdb20 (a), 0x005bdef0 (r) +3 | also used as uint32_t
    uint32_t field_180;                 // 0x180 confirmed: 0x005bd9c0 (a), 0x005bdb20 (a), 0x005be7b0 (w), 0x005be880 (r)
    float field_184;                    // 0x184 confirmed: 0x005bd540 (r), 0x005bdef0 (r), 0x005be6e0 (r), 0x005be7b0 (rw) +3 | read as float by 0x005be880; also written as uint32_t by 0x005be950
    uint32_t field_188;                 // 0x188 confirmed: 0x005bd9c0 (a), 0x005bdb20 (a), 0x005be6e0 (w), 0x005be880 (r)
    uint32_t field_18c;                 // 0x18c confirmed: 0x005bd540 (r), 0x005bdef0 (r), 0x005be6e0 (rw), 0x005be7b0 (r) +3
    int32_t field_190;                  // 0x190 confirmed: 0x005bd350 (w), 0x005bd540 (r), 0x005bd9c0 (a), 0x005bdb20 (a) | also used as uint32_t
    int32_t field_194;                  // 0x194 confirmed: 0x005bd350 (w), 0x005bd540 (r), 0x005bd9c0 (a), 0x005bdb20 (a) | also used as uint32_t
    uint8_t pad_198[0x8];
    int32_t field_1a0;                  // 0x1a0 confirmed: 0x005bd350 (w), 0x005bd540 (w) | also used as uint32_t
    uint8_t pad_1a4[0x10];
    uint32_t field_1b4;                 // 0x1b4 confirmed: 0x005bd350 (w)
    uint8_t pad_1b8[0x40c];
    int32_t field_5c4;                  // 0x5c4 confirmed: 0x005bd350 (w), 0x005bd540 (r), 0x005bdef0 (r), 0x005be0e0 (w) +3 | also used as uint32_t
    void* field_5c8;                    // 0x5c8 confirmed: 0x005bd350 (w), 0x005bd540 (r), 0x005bdef0 (r), 0x005be6e0 (r) +2 | pointer; the accepted code types it as void*
    void* field_5cc;                    // 0x5cc confirmed: 0x005bd350 (w), 0x005bd540 (w), 0x005be0e0 (r), 0x005bfec0 (r) | pointer; the accepted code types it as Unknown_005bfec0*
    uint8_t field_5d0;                  // 0x5d0 confirmed: 0x005bd350 (w), 0x005bd9c0 (a), 0x005bdb20 (a)
    uint8_t field_5d1;                  // 0x5d1 confirmed: 0x005bd350 (w), 0x005bd9c0 (a), 0x005bdb20 (a)
    uint8_t pad_5d2[0x2];
    int32_t field_5d4;                  // 0x5d4 confirmed: 0x005bd350 (w), 0x005bd540 (r), 0x005bd9c0 (a), 0x005bdb20 (a) +1 | also used as uint32_t
    int32_t field_5d8;                  // 0x5d8 confirmed: 0x005bd350 (w), 0x005bd9c0 (a), 0x005bdb20 (a) | also used as uint32_t
    uint8_t field_5dc;                  // 0x5dc confirmed: 0x005bd350 (w), 0x005bd9c0 (a), 0x005bdb20 (a)
    uint8_t pad_5dd[0x3];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa138, member_0e0) == 0xe0, "Class_005fa138::member_0e0");
static_assert(offsetof(Class_005fa138, member_0f4) == 0xf4, "Class_005fa138::member_0f4");
static_assert(offsetof(Class_005fa138, field_138) == 0x138, "Class_005fa138::field_138");
static_assert(offsetof(Class_005fa138, field_13c) == 0x13c, "Class_005fa138::field_13c");
static_assert(offsetof(Class_005fa138, field_140) == 0x140, "Class_005fa138::field_140");
static_assert(offsetof(Class_005fa138, field_148) == 0x148, "Class_005fa138::field_148");
static_assert(offsetof(Class_005fa138, field_14c) == 0x14c, "Class_005fa138::field_14c");
static_assert(offsetof(Class_005fa138, field_150) == 0x150, "Class_005fa138::field_150");
static_assert(offsetof(Class_005fa138, field_154) == 0x154, "Class_005fa138::field_154");
static_assert(offsetof(Class_005fa138, field_158) == 0x158, "Class_005fa138::field_158");
static_assert(offsetof(Class_005fa138, field_15c) == 0x15c, "Class_005fa138::field_15c");
static_assert(offsetof(Class_005fa138, field_160) == 0x160, "Class_005fa138::field_160");
static_assert(offsetof(Class_005fa138, field_164) == 0x164, "Class_005fa138::field_164");
static_assert(offsetof(Class_005fa138, field_168) == 0x168, "Class_005fa138::field_168");
static_assert(offsetof(Class_005fa138, field_16c) == 0x16c, "Class_005fa138::field_16c");
static_assert(offsetof(Class_005fa138, field_170) == 0x170, "Class_005fa138::field_170");
static_assert(offsetof(Class_005fa138, field_174) == 0x174, "Class_005fa138::field_174");
static_assert(offsetof(Class_005fa138, field_178) == 0x178, "Class_005fa138::field_178");
static_assert(offsetof(Class_005fa138, field_17c) == 0x17c, "Class_005fa138::field_17c");
static_assert(offsetof(Class_005fa138, field_180) == 0x180, "Class_005fa138::field_180");
static_assert(offsetof(Class_005fa138, field_184) == 0x184, "Class_005fa138::field_184");
static_assert(offsetof(Class_005fa138, field_188) == 0x188, "Class_005fa138::field_188");
static_assert(offsetof(Class_005fa138, field_18c) == 0x18c, "Class_005fa138::field_18c");
static_assert(offsetof(Class_005fa138, field_190) == 0x190, "Class_005fa138::field_190");
static_assert(offsetof(Class_005fa138, field_194) == 0x194, "Class_005fa138::field_194");
static_assert(offsetof(Class_005fa138, field_1a0) == 0x1a0, "Class_005fa138::field_1a0");
static_assert(offsetof(Class_005fa138, field_1b4) == 0x1b4, "Class_005fa138::field_1b4");
static_assert(offsetof(Class_005fa138, field_5c4) == 0x5c4, "Class_005fa138::field_5c4");
static_assert(offsetof(Class_005fa138, field_5c8) == 0x5c8, "Class_005fa138::field_5c8");
static_assert(offsetof(Class_005fa138, field_5cc) == 0x5cc, "Class_005fa138::field_5cc");
static_assert(offsetof(Class_005fa138, field_5d0) == 0x5d0, "Class_005fa138::field_5d0");
static_assert(offsetof(Class_005fa138, field_5d1) == 0x5d1, "Class_005fa138::field_5d1");
static_assert(offsetof(Class_005fa138, field_5d4) == 0x5d4, "Class_005fa138::field_5d4");
static_assert(offsetof(Class_005fa138, field_5d8) == 0x5d8, "Class_005fa138::field_5d8");
static_assert(offsetof(Class_005fa138, field_5dc) == 0x5dc, "Class_005fa138::field_5dc");
static_assert(sizeof(Class_005fa138) == 0x5e0, "sizeof Class_005fa138");

#endif  // GP4_TYPES_PROPOSED_CLASS_005FA138_H

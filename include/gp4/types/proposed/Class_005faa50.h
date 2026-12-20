// Class_005faa50: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005d83b0 todo: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005faa50
//   destructor           0x005d84a0 accepted: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005faa50 --vtable 0x005faa50 (build/types/classes/).
//
// Size 0x134: `push 0x134; call 0x00446a40` before `call 0x005d83b0` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005faa50 (31 slots). Overrides of the base's slots:
//   0 0x005d8480 (accepted); 1 0x005d2360 (accepted); 2 0x005d8610 (todo); 3 0x005d2390 (accepted);
//   5 0x005d8ac0 (todo); 6 0x005d8b90 (todo); 7 0x005d8680 (accepted); 8 0x005d8700 (accepted);
//   9 0x005d8720 (accepted); 10 0x005d8750 (accepted); 12 0x005d8500 (accepted); 17 0x005d8520 (todo);
//   19 0x005d8d60 (accepted); 20 0x005d8d90 (accepted); 22 0x005d8790 (todo); 23 0x005d8c90 (accepted);
//   24 0x005d8d00 (todo); 25 0x005d8780 (excluded); 29 0x005d8d80 (excluded)
#ifndef GP4_TYPES_PROPOSED_CLASS_005FAA50_H
#define GP4_TYPES_PROPOSED_CLASS_005FAA50_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"

#pragma pack(push, 1)
// SIZE 0x134
struct Class_005faa50 : Class_005fa6b0 {
    uint8_t pad_0e0[0x8];
    Member_005bb210 member_0e8;         // 0x0e8 confirmed: 0x005d83b0 (a), 0x005d84a0 (a), 0x005d8680 (a) | embedded member, constructor 0x005bb210 (accepted) called with ecx = this + 0xe8
    uint8_t pad_0f8[0x4];
    uint32_t field_0fc;                 // 0x0fc confirmed: 0x005d83b0 (w), 0x005d8520 (r), 0x005d8610 (r), 0x005d8680 (r) +3
    uint8_t pad_100[0x8];
    uint32_t field_108;                 // 0x108 confirmed: 0x005d83b0 (w), 0x005d8500 (r), 0x005d8b90 (a)
    uint32_t field_10c;                 // 0x10c confirmed: 0x005d83b0 (w), 0x005d8500 (r), 0x005d8b90 (a)
    uint32_t field_110;                 // 0x110 confirmed: 0x005d8500 (w), 0x005d8520 (a), 0x005d8610 (r)
    uint32_t field_114;                 // 0x114 confirmed: 0x005d8500 (w), 0x005d8520 (a), 0x005d8610 (r)
    uint8_t pad_118[0x4];
    void* field_11c;                    // 0x11c confirmed: 0x005d83b0 (w), 0x005d8520 (rw), 0x005d8d60 (r), 0x005d8d90 (r) | pointer; the accepted code types it as void*
    int32_t field_120;                  // 0x120 confirmed: 0x005d83b0 (w), 0x005d8720 (w), 0x005d8b90 (a)
    int32_t field_124;                  // 0x124 confirmed: 0x005d83b0 (w), 0x005d8750 (w), 0x005d8b90 (a)
    int32_t field_128;                  // 0x128 confirmed: 0x005d83b0 (w), 0x005d8720 (w), 0x005d8b90 (a)
    int32_t field_12c;                  // 0x12c confirmed: 0x005d83b0 (w), 0x005d8750 (w), 0x005d8b90 (a)
    uint8_t pad_130[0x4];
};
#pragma pack(pop)

static_assert(offsetof(Class_005faa50, member_0e8) == 0xe8, "Class_005faa50::member_0e8");
static_assert(offsetof(Class_005faa50, field_0fc) == 0xfc, "Class_005faa50::field_0fc");
static_assert(offsetof(Class_005faa50, field_108) == 0x108, "Class_005faa50::field_108");
static_assert(offsetof(Class_005faa50, field_10c) == 0x10c, "Class_005faa50::field_10c");
static_assert(offsetof(Class_005faa50, field_110) == 0x110, "Class_005faa50::field_110");
static_assert(offsetof(Class_005faa50, field_114) == 0x114, "Class_005faa50::field_114");
static_assert(offsetof(Class_005faa50, field_11c) == 0x11c, "Class_005faa50::field_11c");
static_assert(offsetof(Class_005faa50, field_120) == 0x120, "Class_005faa50::field_120");
static_assert(offsetof(Class_005faa50, field_124) == 0x124, "Class_005faa50::field_124");
static_assert(offsetof(Class_005faa50, field_128) == 0x128, "Class_005faa50::field_128");
static_assert(offsetof(Class_005faa50, field_12c) == 0x12c, "Class_005faa50::field_12c");
static_assert(sizeof(Class_005faa50) == 0x134, "sizeof Class_005faa50");

#endif  // GP4_TYPES_PROPOSED_CLASS_005FAA50_H

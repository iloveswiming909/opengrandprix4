// Class_005f0ebc: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0ebc.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 32).
// Derived from Class_005f0f38 (its constructor stores the base's vtable and then its own; primary
// vtable 0x005f0ebc, secondary vtable 0x005f0eb4 at the base's second subobject).
// One of the five Class_005f0f38-derived objects the sound-object factory 0x004d6cb0 (deferred) builds
// in 0x004d6c10 (deferred), stored in the owner's +0x228. Fields of the extra 0x1c bytes (0x84 - 0x68):
//   constructor          0x004d1310 accepted (ret 0xc): runs Class_005f0f38's ctor 0x004d4800 (arg1,
//                        arg2); +0x68 = 0; +0x6c = 0; +0x74 = arg3; +0x78 = (0x005a7a60() & 0xffff) % 3
//                        (a 0..2 seed after 0x005a7a80); +0x79 = 0; +0x7c = 0; +0x80 = 1
//   destructor body      0x004d13d0 accepted (ret 0): if +0x6c non-null, calls its slot+0x0 with 1
//                        (delete); then the base dtor 0x004d4990
//   deleting destructor  0x004d13a0 accepted (slot 0): the body + HeapFree on bit 0
//   virtual              0x004d4ab0 accepted (slot 1, shared with the other derived classes): flags the
//                        owner's +0x26c when this is its active object
//   virtual              0x004d4b00 accepted (slot 2, shared): clears it back
//   virtual              0x004d1430 accepted (slot 3): the class's own work (open)
// The secondary vtable 0x005f0eb4 is the shared stub 0x004aa530 (accepted, ret 0) plus the excluded
// adjustor stub 0x004d2320.
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0ebc --vtable
// 0x005f0ebc (build/types/classes/) plus the constructor's disassembly.
//
// Size 0x84: `push 0x84` at 0x004d6cc7 in the factory before `call 0x004d1310`.
//
// VTABLE: GP4 0x005f0ebc (4 slots). 0 0x004d13a0 (accepted, scalar deleting destructor); 1 0x004d4ab0
// (accepted); 2 0x004d4b00 (accepted); 3 0x004d1430 (accepted). Secondary GP4 0x005f0eb4 (2 slots):
// 0x004aa530 (accepted), 0x004d2320 (excluded).
// SIZE 0x84
#ifndef GP4_TYPES_CLASS_005F0EBC_H
#define GP4_TYPES_CLASS_005F0EBC_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"

#pragma pack(push, 1)
struct Class_005f0ebc : Class_005f0f38 {
    uint8_t flag_068;       // 0x068 confirmed: 0x004d1310 (w) | cleared by the constructor
    uint8_t pad_069[0x3];
    void* child_06c;        // 0x06c confirmed: 0x004d1310 (w); also another width: 0x004d13d0 (a) | cleared by the
                            //   constructor; the destructor deletes it through its slot+0x0
    uint8_t pad_070[0x4];
    uint32_t arg_074;       // 0x074 confirmed: 0x004d1310 (w), 0x004d1430 (r) | the constructor's third stack argument
    uint8_t seed_078;       // 0x078 confirmed: 0x004d1310 (w) | (0x005a7a60() & 0xffff) % 3
    uint8_t flag_079;       // 0x079 confirmed: 0x004d1310 (w) | cleared by the constructor
    uint8_t pad_07a[0x2];
    uint32_t field_07c;     // 0x07c confirmed: 0x004d1310 (w) | cleared by the constructor
    uint8_t flag_080;       // 0x080 confirmed: 0x004d1310 (w) | set to 1 by the constructor
    uint8_t pad_081[0x3];
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0ebc, flag_068) == 0x68, "Class_005f0ebc::flag_068");
static_assert(offsetof(Class_005f0ebc, child_06c) == 0x6c, "Class_005f0ebc::child_06c");
static_assert(offsetof(Class_005f0ebc, arg_074) == 0x74, "Class_005f0ebc::arg_074");
static_assert(offsetof(Class_005f0ebc, seed_078) == 0x78, "Class_005f0ebc::seed_078");
static_assert(offsetof(Class_005f0ebc, flag_079) == 0x79, "Class_005f0ebc::flag_079");
static_assert(offsetof(Class_005f0ebc, field_07c) == 0x7c, "Class_005f0ebc::field_07c");
static_assert(offsetof(Class_005f0ebc, flag_080) == 0x80, "Class_005f0ebc::flag_080");
static_assert(sizeof(Class_005f0ebc) == 0x84, "sizeof Class_005f0ebc");

#endif  // GP4_TYPES_CLASS_005F0EBC_H

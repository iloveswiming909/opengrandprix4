// Class_005f0f08: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0f08.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 32).
// Derived from Class_005f0f38 (its constructor stores the base's vtable and then its own; primary
// vtable 0x005f0f08, secondary vtable 0x005f0f00 at the base's second subobject).
// One of the five Class_005f0f38-derived objects the sound-object factory 0x004d6cb0 (deferred) builds
// in 0x004d6c10 (deferred), stored in the owner's +0x224. The constructor composes three children and
// registers each on itself through 0x004d4b50 (deferred, the shared "add child" method called with
// this = the new object): fields of the extra 0x10 bytes (0x78 - 0x68):
//   constructor          0x004d3af0 accepted (ret 0xc): runs Class_005f0f38's ctor 0x004d4800 (arg1,
//                        arg2); +0x68 = new(0xb8) -> Class_005f0cc4 (ctor 0x004c9460, todo) or 0;
//                        +0x6c = new(0x3d0) -> Class_005f0e54 (ctor 0x004cd5f0, todo) or 0;
//                        +0x70 = new(0x88) -> Class_005f0e18 (ctor 0x004ccd60, todo) or 0;
//                        each non-null child is passed to 0x004d4b50 (this = the new object);
//                        +0x74 = arg3
//   destructor body      0x004d3c50 accepted (ret 0): deletes each of +0x68, +0x6c and +0x70 through
//                        its slot+0x0 (1), then the base dtor 0x004d4990
//   deleting destructor  0x004d3c20 accepted (slot 0): the body + HeapFree on bit 0
//   virtual              0x004d4ab0 accepted (slot 1, shared with the other derived classes): flags the
//                        owner's +0x26c when this is its active object
//   virtual              0x004d4b00 accepted (slot 2, shared): clears it back
//   virtual              0x004d3cd0 excluded (slot 3): 8-byte stub
// The secondary vtable 0x005f0f00 is the shared stub 0x004aa530 (accepted, ret 0) plus the excluded
// adjustor stub 0x004d3ce0.
// Name: none (no string; AGENTS.md rule 8). Evidence: tools/laptop_class_scan.py V0x005f0f08 --vtable
// 0x005f0f08 (build/types/classes/) plus the constructor's disassembly.
//
// Size 0x78: `push 0x78` at 0x004d6cc0 in the factory before `call 0x004d3af0`.
//
// VTABLE: GP4 0x005f0f08 (4 slots). 0 0x004d3c20 (accepted, scalar deleting destructor); 1 0x004d4ab0
// (accepted); 2 0x004d4b00 (accepted); 3 0x004d3cd0 (excluded). Secondary GP4 0x005f0f00 (2 slots):
// 0x004aa530 (accepted), 0x004d3ce0 (excluded).
// SIZE 0x78
#ifndef GP4_TYPES_CLASS_005F0F08_H
#define GP4_TYPES_CLASS_005F0F08_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0f38.h"

#pragma pack(push, 1)
struct Class_005f0f08 : Class_005f0f38 {
    void* child_068;        // 0x068 confirmed: 0x004d3af0 (w), 0x004d3c50 (r) | new(0xb8)
                            //   Class_005f0cc4 (ctor 0x004c9460, todo) or null; deleted through its
                            //   slot+0x0 by the destructor
    void* child_06c;        // 0x06c confirmed: 0x004d3af0 (w), 0x004d3c50 (r) | new(0x3d0)
                            //   Class_005f0e54 (ctor 0x004cd5f0, todo) or null; deleted like child_068
    void* child_070;        // 0x070 confirmed: 0x004d3af0 (w), 0x004d3c50 (r) | new(0x88)
                            //   Class_005f0e18 (ctor 0x004ccd60, todo) or null; deleted like child_068
    uint32_t arg_074;       // 0x074 confirmed: 0x004d3af0 (w) | the constructor's third stack argument
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0f08, child_068) == 0x68, "Class_005f0f08::child_068");
static_assert(offsetof(Class_005f0f08, child_06c) == 0x6c, "Class_005f0f08::child_06c");
static_assert(offsetof(Class_005f0f08, child_070) == 0x70, "Class_005f0f08::child_070");
static_assert(offsetof(Class_005f0f08, arg_074) == 0x74, "Class_005f0f08::arg_074");
static_assert(sizeof(Class_005f0f08) == 0x78, "sizeof Class_005f0f08");

#endif  // GP4_TYPES_CLASS_005F0F08_H

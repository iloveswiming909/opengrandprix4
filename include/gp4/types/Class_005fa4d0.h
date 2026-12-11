// Class_005fa4d0: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005fa4d0.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// One of the seven 29-slot vtables 0x005fa374 .. 0x005fa62c (laptop session 9). 0x005fa374 is the base:
// its constructor 0x005cad60 is called first by each of the six derived constructors, and every slot a
// derived table does not override holds the base's function. The six derived classes are built by the
// factory 0x005bcd20, which reads a type index (0..5, `jmp [eax*4 + 0x5bcee8]`) and allocates each through
// operator new 0x00446a40, then calls slot 13 (+0x34) on the new object.
// Name: none. No string names these classes; the name is the vtable address (AGENTS.md rule 8). Probable
// role (behaviour only): one typed value per class; the base's slots 18-28 return false
// (`xor al, al; ret 4`, 0x005cae40) and the derived classes override them.
//   constructor          0x005cb150 accepted: runs the base constructor 0x005cad60, stores the vtable 0x005fa4d0
//   destructor           0x005cb170 excluded: stores the vtable, then runs the base destructor 0x005cad80
//   (no deleting-destructor slot: the six derived destructors are called only by 0x005bcc50 (todo), which
//   switches on the same type index 0..5 (`jmp [eax*4 + 0x5bcce4]`) and then frees through 0x00446a60)
// Evidence: tools/laptop_class_scan.py V0x005fa4d0 --vtable 0x005fa4d0 (build/types/classes/).
//
// Size 0x24: `push 0x24; call 0x00446a40` before `call 0x005cb150` in the factory 0x005bcd20.
//
// VTABLE: GP4 0x005fa4d0 (29 slots). Overrides of the base's slots:
//   0 0x005cb180 (accepted); 2 0x005cb1a0 (accepted); 5 0x005cb1c0 (todo); 7 0x005cb230 (todo);
//   9 0x005cb2f0 (accepted); 10 0x005cb310 (accepted); 11 0x005cb330 (accepted); 13 0x005cafc0 (accepted);
//   14 0x005cb350 (accepted-runtime); 16 0x005cb070 (accepted); 19 0x005cb3a0 (accepted);
//   21 0x005cb3c0 (accepted); 23 0x005cb3e0 (accepted); 25 0x005cb400 (accepted); 27 0x005cb420 (accepted)
#ifndef GP4_TYPES_CLASS_005FA4D0_H
#define GP4_TYPES_CLASS_005FA4D0_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa374.h"

#pragma pack(push, 1)
// SIZE 0x24
struct Class_005fa4d0 : Class_005fa374 {
    float field_18;         // 0x018 confirmed: 0x005cafc0 (a), 0x005cb150 (w), 0x005cb180 (r), 0x005cb1a0 (w) +1 | formatted with "%6f" (string 0x009ed62c) by slot 9 (0x005cb2f0)
    float field_1c;         // 0x01c confirmed: 0x005cafc0 (a), 0x005cb150 (w), 0x005cb180 (w), 0x005cb1a0 (r) +1 | formatted with "%6f" by slot 10 (0x005cb310)
    float field_20;         // 0x020 confirmed: 0x005cafc0 (a), 0x005cb070 (r), 0x005cb150 (w), 0x005cb330 (r) +5 | formatted with "%6f" by slot 11 (0x005cb330); read as 4 bytes by slots 16-27
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa4d0, field_18) == 0x18, "Class_005fa4d0::field_18");
static_assert(offsetof(Class_005fa4d0, field_1c) == 0x1c, "Class_005fa4d0::field_1c");
static_assert(offsetof(Class_005fa4d0, field_20) == 0x20, "Class_005fa4d0::field_20");
static_assert(sizeof(Class_005fa4d0) == 0x24, "sizeof Class_005fa4d0");

#endif  // GP4_TYPES_CLASS_005FA4D0_H

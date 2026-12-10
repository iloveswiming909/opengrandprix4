// Class_005fa544: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005fa544.h.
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
//   constructor          0x005cb440 accepted: runs the base constructor 0x005cad60, stores the vtable 0x005fa544
//   destructor           0x005cb460 accepted: stores the vtable, then runs the base destructor 0x005cad80
//   (no deleting-destructor slot: the six derived destructors are called only by 0x005bcc50 (todo), which
//   switches on the same type index 0..5 (`jmp [eax*4 + 0x5bcce4]`) and then frees through 0x00446a60)
// Evidence: tools/laptop_class_scan.py V0x005fa544 --vtable 0x005fa544 (build/types/classes/).
//
// Size 0x28: `push 0x28; call 0x00446a40` before `call 0x005cb440` in the factory 0x005bcd20.
//
// VTABLE: GP4 0x005fa544 (29 slots). Overrides of the base's slots:
//   11 0x005cb620 (accepted); 12 0x005cb660 (accepted); 13 0x005cb870 (accepted);
//   14 0x005cb8f0 (accepted-runtime)
#ifndef GP4_TYPES_CLASS_005FA544_H
#define GP4_TYPES_CLASS_005FA544_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa374.h"

#pragma pack(push, 1)
// SIZE 0x28
struct Class_005fa544 : Class_005fa374 {
    int32_t field_18;       // 0x018 confirmed: 0x005cb440 (w), 0x005cb620 (r), 0x005cb660 (r), 0x005cb870 (ar)
    int32_t field_1c;       // 0x01c confirmed: 0x005cb440 (w), 0x005cb870 (rw) | written by slot 13 (0x005cb870)
    uint32_t field_20;      // 0x020 confirmed: 0x005cb440 (w)
    uint16_t* field_24;     // 0x024 confirmed: 0x005cb440 (w), 0x005cb460 (r), 0x005cb620 (r), 0x005cb870 (rw) | 16-bit buffer; freed by the destructor 0x005cb460 through 0x00446a60
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa544, field_18) == 0x18, "Class_005fa544::field_18");
static_assert(offsetof(Class_005fa544, field_1c) == 0x1c, "Class_005fa544::field_1c");
static_assert(offsetof(Class_005fa544, field_20) == 0x20, "Class_005fa544::field_20");
static_assert(offsetof(Class_005fa544, field_24) == 0x24, "Class_005fa544::field_24");
static_assert(sizeof(Class_005fa544) == 0x28, "sizeof Class_005fa544");

#endif  // GP4_TYPES_CLASS_005FA544_H

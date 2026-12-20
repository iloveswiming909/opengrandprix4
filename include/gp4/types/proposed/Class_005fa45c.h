// Class_005fa45c: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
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
//   constructor          0x005cb080 accepted: runs the base constructor 0x005cad60, stores the vtable 0x005fa45c
//   destructor           0x005cb0a0 excluded: stores the vtable, then runs the base destructor 0x005cad80
//   (no deleting-destructor slot: the six derived destructors are called only by 0x005bcc50 (todo), which
//   switches on the same type index 0..5 (`jmp [eax*4 + 0x5bcce4]`) and then frees through 0x00446a60)
// Evidence: tools/laptop_class_scan.py V0x005fa45c --vtable 0x005fa45c (build/types/classes/).
//
// Size 0x20: `push 0x20; call 0x00446a40` before `call 0x005cb080` in the factory 0x005bcd20.
//
// VTABLE: GP4 0x005fa45c (29 slots). Overrides of the base's slots:
//   13 0x005cb0c0 (accepted); 14 0x005cb100 (accepted-runtime); 17 0x005cb140 (accepted);
//   20 0x005cb0b0 (accepted)
#ifndef GP4_TYPES_PROPOSED_CLASS_005FA45C_H
#define GP4_TYPES_PROPOSED_CLASS_005FA45C_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa374.h"

#pragma pack(push, 1)
// SIZE 0x20
struct Class_005fa45c : Class_005fa374 {
    int32_t field_18;       // 0x018 confirmed: 0x005cb080 (w), 0x005cb0b0 (r), 0x005cb140 (r); also another width: 0x005cb0c0 (a), 0x005cb100 (a) | read by slots 17 and 20
    int32_t field_1c;       // 0x01c confirmed: 0x005cb080 (w); also another width: 0x005cb0c0 (a), 0x005cb100 (a)
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa45c, field_18) == 0x18, "Class_005fa45c::field_18");
static_assert(offsetof(Class_005fa45c, field_1c) == 0x1c, "Class_005fa45c::field_1c");
static_assert(sizeof(Class_005fa45c) == 0x20, "sizeof Class_005fa45c");

#endif  // GP4_TYPES_PROPOSED_CLASS_005FA45C_H

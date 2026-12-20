// Class_005fa5b8: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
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
//   constructor          0x005cb940 accepted: runs the base constructor 0x005cad60, stores the vtable 0x005fa5b8
//   destructor           0x005cb970 accepted: stores the vtable, then runs the base destructor 0x005cad80
//   (no deleting-destructor slot: the six derived destructors are called only by 0x005bcc50 (todo), which
//   switches on the same type index 0..5 (`jmp [eax*4 + 0x5bcce4]`) and then frees through 0x00446a60)
// Evidence: tools/laptop_class_scan.py V0x005fa5b8 --vtable 0x005fa5b8 (build/types/classes/).
//
// Size 0x34: `push 0x34; call 0x00446a40` before `call 0x005cb940` in the factory 0x005bcd20.
//
// VTABLE: GP4 0x005fa5b8 (29 slots). Overrides of the base's slots:
//   6 0x005cb9c0 (accepted); 8 0x005cba10 (todo); 13 0x005cbbc0 (todo); 14 0x005cbc70 (todo);
//   17 0x005cbd00 (accepted); 20 0x005cbcf0 (accepted)
#ifndef GP4_TYPES_PROPOSED_CLASS_005FA5B8_H
#define GP4_TYPES_PROPOSED_CLASS_005FA5B8_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa374.h"

#pragma pack(push, 1)
// SIZE 0x34
struct Class_005fa5b8 : Class_005fa374 {
    uint32_t field_18;      // 0x018 confirmed: 0x005cb940 (w), 0x005cbbc0 (a)
    int32_t field_1c;       // 0x01c confirmed: 0x005cb940 (w), 0x005cb9c0 (r), 0x005cba10 (r); also another width: 0x005cbbc0 (a)
    int32_t field_20;       // 0x020 confirmed: 0x005cb940 (w), 0x005cb9c0 (r), 0x005cba10 (r); also another width: 0x005cbbc0 (a)
    int32_t field_24;       // 0x024 confirmed: 0x005cb940 (w), 0x005cb9c0 (a), 0x005cba10 (a), 0x005cbcf0 (r) +1; also another width: 0x005cbbc0 (a) | read by slots 17 and 20
    void* field_28;         // 0x028 confirmed: 0x005cb940 (w), 0x005cb970 (r), 0x005cbbc0 (w) | freed by the destructor 0x005cb970
    uint32_t field_2c;      // 0x02c confirmed: 0x005cb940 (w); also another width: 0x005cbbc0 (a)
    uint8_t field_30;       // 0x030 confirmed: 0x005cb940 (w)
    uint8_t pad_31[3];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa5b8, field_18) == 0x18, "Class_005fa5b8::field_18");
static_assert(offsetof(Class_005fa5b8, field_1c) == 0x1c, "Class_005fa5b8::field_1c");
static_assert(offsetof(Class_005fa5b8, field_20) == 0x20, "Class_005fa5b8::field_20");
static_assert(offsetof(Class_005fa5b8, field_24) == 0x24, "Class_005fa5b8::field_24");
static_assert(offsetof(Class_005fa5b8, field_28) == 0x28, "Class_005fa5b8::field_28");
static_assert(offsetof(Class_005fa5b8, field_2c) == 0x2c, "Class_005fa5b8::field_2c");
static_assert(offsetof(Class_005fa5b8, field_30) == 0x30, "Class_005fa5b8::field_30");
static_assert(sizeof(Class_005fa5b8) == 0x34, "sizeof Class_005fa5b8");

#endif  // GP4_TYPES_PROPOSED_CLASS_005FA5B8_H

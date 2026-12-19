// Class_005fa374: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005fa374.h.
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
//   constructor          0x005cad60 accepted
//   destructor           0x005cad80 accepted: stores the vtable (base destructor body; the derived destructors chain to it)
//   (no deleting-destructor slot: the six derived destructors are called only by 0x005bcc50 (todo), which
//   switches on the same type index 0..5 (`jmp [eax*4 + 0x5bcce4]`) and then frees through 0x00446a60)
// Evidence: tools/laptop_class_scan.py V0x005fa374 --vtable 0x005fa374 (build/types/classes/).
//
// Size 0x18, inferred: the base is never allocated alone. Its constructor writes +0x4 .. +0x17 and each derived
// constructor writes its first own field at +0x18.
//
// VTABLE: GP4 0x005fa374 (29 slots; slots by function):
//   0x0050a060 accepted: slots 0, 1, 2, 3, 7, 8, 15, 16, 17
//   0x005cad90 accepted: slots 4, 5, 6
//   0x005cada0 accepted: slots 9, 10, 11, 12
//   0x005cadd0 accepted: slots 13
//   0x005cae10 accepted-runtime: slots 14
//   0x005cae40 accepted: slots 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28
#ifndef GP4_TYPES_CLASS_005FA374_H
#define GP4_TYPES_CLASS_005FA374_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
// SIZE 0x18
struct Class_005fa374 {
    const void* vtable;     // 0x000 confirmed: 0x005cad60 (w), 0x005cad80 (w), 0x005cae50 (w) via Class_005fa3e8, 0x005cb080 (w) via Class_005fa45c +6 | vtable
    uint32_t field_04;      // 0x004 confirmed: 0x005cad60 (w), 0x005caec0 (r) via Class_005fa3e8, 0x005cb9c0 (r) via Class_005fa5b8, 0x005cbd40 (r) via Class_005fa62c | read by the derived slot-6/slot-4 overrides 0x005caec0, 0x005cb9c0, 0x005cbd40
    union {
        struct {
            int32_t field_08;       // 0x008 confirmed: 0x005cad60 (w), 0x005cadd0 (a), 0x005caec0 (r) via Class_005fa3e8, 0x005cb9c0 (r) via Class_005fa5b8 +1 | read as 4 bytes by slot 13 (0x005cadd0)
        };
        uint8_t unk_008[4];  // byte view of field_08 streamed by 0x005cadd0
    };
    uint8_t field_0c;       // 0x00c confirmed: 0x005cad60 (w), 0x005cafc0 (a) via Class_005fa3e8; multi-field: 0x005bcc50 (w) zeroes +0xc..+0xf as one dword after destroying the list | read by 0x005cafc0 (slot 13 of 0x005fa3e8 and 0x005fa4d0)
    union {
        struct {
            uint8_t field_0d;       // 0x00d confirmed: 0x005cad60 (w), 0x005cadd0 (a) | read by slot 13 (0x005cadd0)
        };
        uint8_t unk_00d[1];  // byte-array view of field_0d streamed by 0x005cadd0
    };
    uint8_t pad_0e[2];
    uint32_t field_10;      // 0x010 confirmed: 0x005cad60 (w)
    uint32_t field_14;      // 0x014 confirmed: 0x005cad60 (w)
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa374, vtable) == 0x0, "Class_005fa374::vtable");
static_assert(offsetof(Class_005fa374, field_04) == 0x4, "Class_005fa374::field_04");
static_assert(offsetof(Class_005fa374, field_08) == 0x8, "Class_005fa374::field_08");
static_assert(offsetof(Class_005fa374, field_0c) == 0xc, "Class_005fa374::field_0c");
static_assert(offsetof(Class_005fa374, field_0d) == 0xd, "Class_005fa374::field_0d");
static_assert(offsetof(Class_005fa374, field_10) == 0x10, "Class_005fa374::field_10");
static_assert(offsetof(Class_005fa374, field_14) == 0x14, "Class_005fa374::field_14");
static_assert(sizeof(Class_005fa374) == 0x18, "sizeof Class_005fa374");

#endif  // GP4_TYPES_CLASS_005FA374_H

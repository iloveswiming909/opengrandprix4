// Class_005fa068: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005fa068.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 18).
// A forwarding wrapper over two objects: slots 0-4 call slots +0x30..+0x40 of the object at +0x4, slots 5-9 the
// same slots of the object at +0x8, each only when the pointer is not null (returning 0 or 1 otherwise).
//   constructor          0x005b42f0 accepted: stores the vtable, clears +0x8 and +0x4
//   deleting destructor  0x005b4310 accepted (slot 10): runs 0x005b4330, then operator delete 0x00446a60 when bit 0
//                        of the argument is set; ret 4
//   destructor body      0x005b4330 accepted: stores the vtable
// Its only creator, 0x005b18c0 (todo, the constructor of the class with vtable 0x005f9e7c), allocates a
// CAAudioDriverDX8EAX (0x290, constructor 0x005ac7a0) into its own +0x4, then this wrapper into its own +0x8, and
// stores the wrapper at CAAudioDriverDX8EAX +0xc (`link_00c`, CAAudioDriverDX8EAX.h).
// Name: none. No string names it (AGENTS.md rule 8); the name is the vtable address.
// Evidence: tools/laptop_class_scan.py V0x005fa068 --vtable 0x005fa068 (build/types/classes/).
//
// Size 0xc: `push 0xc; mov byte [esp+0x14], 0; mov [esi+4], eax; call 0x00446a40` at 0x005b1929 in 0x005b18c0,
// then `call 0x005b42f0` with ecx = the result; the constructor's farthest store is +0x8.
//
// VTABLE: GP4 0x005fa068 (11 slots, all accepted). 0 0x005b4340 (+0x4, slot +0x30); 1 0x005b4360 (+0x4, +0x34);
//   2 0x005b4380 (+0x4, +0x38); 3 0x005b43a0 (+0x4, +0x3c); 4 0x005b43c0 (+0x4, +0x40); 5 0x005b43e0 (+0x8, +0x30);
//   6 0x005b4400 (+0x8, +0x34); 7 0x005b4420 (+0x8, +0x38); 8 0x005b4440 (+0x8, +0x3c); 9 0x005b4460 (+0x8, +0x40);
//   10 0x005b4310 (deleting destructor). Slot 0 0x005b4340 tests the pointer the wrong way round (it calls through
//   +0x4 only when it is null), as the accepted reconstruction reproduces.
// SIZE 0xc
#ifndef GP4_TYPES_CLASS_005FA068_H
#define GP4_TYPES_CLASS_005FA068_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005fa068 {
    const void* vtable;  // 0x000 confirmed: 0x005b42f0 (w), 0x005b4330 (w), 0x005b4360 (r) | vtable 0x005fa068
    void* field_004;     // 0x004 confirmed: 0x005b42f0 (w), 0x005b4360 (r), 0x005b4380 (r), 0x005b43a0 (r) +1 | first target object (slots 0-4 call its slots +0x30..+0x40)
    void* field_008;     // 0x008 confirmed: 0x005b42f0 (w), 0x005b43e0 (r), 0x005b4400 (r), 0x005b4420 (r) +2 | second target object (slots 5-9 call its slots +0x30..+0x40)
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa068, vtable) == 0x0, "Class_005fa068::vtable");
static_assert(offsetof(Class_005fa068, field_004) == 0x4, "Class_005fa068::field_004");
static_assert(offsetof(Class_005fa068, field_008) == 0x8, "Class_005fa068::field_008");
static_assert(sizeof(Class_005fa068) == 0xc, "sizeof Class_005fa068");

#endif  // GP4_TYPES_CLASS_005FA068_H

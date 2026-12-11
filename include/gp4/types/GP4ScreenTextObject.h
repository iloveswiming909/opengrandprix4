// GP4ScreenTextObject: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/GP4ScreenTextObject.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 17).
// Derived from Class_005f0850.
//   constructor          0x0047de20 todo: copies a by-value text argument (0x00477bb0), runs the base
//                        constructor 0x0047dba0, stores +0xc0 and the vtable 0x005f0884; ret 0x20
// Name: from the string. Slot 1, 0x0047e180 (todo), is the only function that refers to 0x006434b4
// "GP4ScreenTextObject::Load Failed to load pos file" and 0x00643518 "GP4ScreenTextObject::Load Failed to load
// text file" (docs/names/proposed-strings.tsv), and it is reached only through this vtable.
// Evidence: tools/laptop_class_scan.py V0x005f0884 --vtable 0x005f0884 (build/types/classes/).
//
// Size 0xc4: `push 0xc4; push 0; call [GetProcessHeap]; push eax; call [HeapAlloc]` at 0x0047effc in the
// factory 0x0047edb0 (todo; it loads `.uni` files), then `mov ecx, edi; call 0x0047de20`.
//
// VTABLE: GP4 0x005f0884 (12 slots). Overrides of the base's slots: 0 0x005ae990 (accepted, empty `ret`);
//   1 0x0047e180 (todo, Load); 3 0x0047e500 (todo, shared with GP4ScreenPosObject); 4 0x0047ded0 (todo, draws
//   through +0xc0); 5 0x0047e0a0 (todo, draws through +0xc0). Slot 2 and slots 6-11 are the base's.
// SIZE 0xc4
#ifndef GP4_TYPES_GP4SCREENTEXTOBJECT_H
#define GP4_TYPES_GP4SCREENTEXTOBJECT_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0850.h"

#pragma pack(push, 1)
struct GP4ScreenTextObject : Class_005f0850 {
    void* field_0c0;  // 0x0c0 provisional: stored from an argument by 0x0047de20; passed as ecx to 0x004778f0 / 0x004779c0 by slots 4 and 5 (todo, disassembly)
};
#pragma pack(pop)

static_assert(offsetof(GP4ScreenTextObject, field_0c0) == 0xc0, "GP4ScreenTextObject::field_0c0");
static_assert(sizeof(GP4ScreenTextObject) == 0xc4, "sizeof GP4ScreenTextObject");

#endif  // GP4_TYPES_GP4SCREENTEXTOBJECT_H

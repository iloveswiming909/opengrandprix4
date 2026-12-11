// GP4ScreenPosObject: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/GP4ScreenPosObject.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 17).
// Derived from Class_005f0850.
//   constructor          0x0047e680 todo: copies a by-value text argument (0x00477bb0), runs the base
//                        constructor 0x0047dba0, stores +0xc0, +0xc4 and the vtable 0x005f08b4; ret 0x24
// Name: from the string. Slot 2, 0x0047e740 (todo), is the only function that refers to 0x00643554
// "GP4ScreenPosObject::Load Failed to load pos file" (docs/names/proposed-strings.tsv), and it is reached only
// through this vtable.
// Evidence: tools/laptop_class_scan.py V0x005f08b4 --vtable 0x005f08b4 (build/types/classes/).
//
// Size 0xc8: `push 0xc8; push 0; (add ebp, 4;) call [GetProcessHeap]; push eax; call [HeapAlloc]` at 0x0047f0ec
// in the factory 0x0047edb0 (todo; it loads `.pos` files), then `call 0x0047e680` with ecx = the result.
//
// VTABLE: GP4 0x005f08b4 (12 slots). Overrides of the base's slots: 0 0x005ae990 (accepted, empty `ret`);
//   2 0x0047e740 (todo, Load); 3 0x0047e500 (todo, shared with GP4ScreenTextObject); 4 0x0047e9a0 (todo,
//   draws through +0xc0); 5 0x0047ea30 (todo, draws through +0xc0). Slot 1 and slots 6-11 are the base's.
// SIZE 0xc8
#ifndef GP4_TYPES_GP4SCREENPOSOBJECT_H
#define GP4_TYPES_GP4SCREENPOSOBJECT_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0850.h"

#pragma pack(push, 1)
struct GP4ScreenPosObject : Class_005f0850 {
    void* field_0c0;      // 0x0c0 provisional: stored from an argument by 0x0047e680; passed as ecx to 0x004778c0 / 0x004779c0 by slots 4 and 5 (todo, disassembly)
    uint32_t field_0c4;   // 0x0c4 provisional: stored from an argument by 0x0047e680; pushed as an argument of 0x004778c0 by slots 4 and 5 (todo, disassembly)
};
#pragma pack(pop)

static_assert(offsetof(GP4ScreenPosObject, field_0c0) == 0xc0, "GP4ScreenPosObject::field_0c0");
static_assert(offsetof(GP4ScreenPosObject, field_0c4) == 0xc4, "GP4ScreenPosObject::field_0c4");
static_assert(sizeof(GP4ScreenPosObject) == 0xc8, "sizeof GP4ScreenPosObject");

#endif  // GP4_TYPES_GP4SCREENPOSOBJECT_H

// VoiceSlotTable: shared type, adopted 2026-12-10 by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/VoiceSlotTable.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// The class behind vtable 0x005f9c4c: a SlotTable (SlotTable.h) whose only override is the
// destructor. It adds no fields.
//   constructor          0x005ac700 accepted: runs the SlotTable constructor 0x005a7ab0(capacity),
//                        then stores the vtable 0x005f9c4c
//   destructor body      0x005ac740 excluded (compiler thunk: stores 0x005f9c4c, jumps to 0x005a7b40)
//   deleting destructor  0x005ac720 accepted (slot 11)
// Name: probable. The earlier laptop notes called it "the voice manager". The evidence for the
// voice and sound use is that the voice object 0x005aae70 indexes the table at its +0x14 through
// slot 2 (ledger note on 0x005aae70), and the sound-parameter parser 0x005aa160 (strings
// "B - Attenuation (float)" .. "E - Priority (float)") creates one with capacity 5. The other
// creators are 0x004d4800, 0x005ab8d0 and 0x005b2740 (all todo).
// Evidence: tools/laptop_class_scan.py VoiceManager --vtable 0x005f9c4c (build/types/classes/).
//
// Size 0x10: `push 0x10; call 0x00446a40` before `call 0x005ac700` in 0x005ab8d0 and 0x005b2740.
//
// VTABLE: GP4 0x005f9c4c (12 slots). Slots 0-10 are the SlotTable methods (0x005a7d60 .. 0x005a7f40,
// same order as vtable 0x005f9a10). Slot 11 (+0x2c) is 0x005ac720 (deleting destructor).
#ifndef GP4_TYPES_VOICESLOTTABLE_H
#define GP4_TYPES_VOICESLOTTABLE_H

#include <stddef.h>
#include <stdint.h>

#include "SlotTable.h"

#pragma pack(push, 1)
// SIZE 0x10
struct VoiceSlotTable {
    SlotTable base;  // 0x000 confirmed: 0x005ac700 (w) | SlotTable layout, see SlotTable.h
};
#pragma pack(pop)

static_assert(offsetof(VoiceSlotTable, base) == 0x0, "VoiceSlotTable::base");
static_assert(sizeof(VoiceSlotTable) == 0x10, "sizeof VoiceSlotTable");

#endif  // GP4_TYPES_VOICESLOTTABLE_H

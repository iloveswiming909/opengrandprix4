// Class_005f04b8_members: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f04b8_members.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Member types of the 0x005f04b8 family (laptop draft, not yet compiled; see docs/types/README.md).
// Function states: state per progress/ledger.txt (tools/laptop_freshness.py). Extents and disassembly: frozen
// ledger, 2026-12-08, and GP4.exe. Written by hand (laptop session 31) from the disassembly listed below.
// Not a class header: tools/laptop_class_status.py does not rewrite it, and every member stays provisional.
#ifndef GP4_TYPES_CLASS_005F04B8_MEMBERS_H
#define GP4_TYPES_CLASS_005F04B8_MEMBERS_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
// PendingRenderState_005f04b8: one queued IDirect3DDevice8::SetRenderState call, the element of
// Class_005f04b8.statePending_674. Appended by DeviceQueueRenderState 0x0044d290 (accepted) and applied /
// replayed by 0x0044ad60, the destructor 0x0044a5b0 and the defaults pass 0x0044cc80 (all todo).
struct PendingRenderState_005f04b8 {
    int32_t value;             // 0x00 provisional: the SetRenderState value argument
    uint8_t state;             // 0x04 provisional: the D3DRENDERSTATETYPE index (a byte)
    uint8_t pad_005[3];
};
static_assert(offsetof(PendingRenderState_005f04b8, value) == 0x0, "PendingRenderState_005f04b8::value");
static_assert(offsetof(PendingRenderState_005f04b8, state) == 0x4, "PendingRenderState_005f04b8::state");
static_assert(sizeof(PendingRenderState_005f04b8) == 8, "sizeof PendingRenderState_005f04b8");

// PendingStageState_005f04b8: one queued IDirect3DDevice8::SetTextureStageState call, the element of
// Class_005f04b8.tssPending_1778. Appended by 0x0044d310 (todo), applied / replayed by 0x0044ad60 and the
// destructor 0x0044a5b0 (todo). The lookup index is stage * 0x20 + type.
struct PendingStageState_005f04b8 {
    uint32_t value;            // 0x00 provisional: the SetTextureStageState value argument
    uint8_t stage;             // 0x04 provisional: the texture stage (0..7)
    uint8_t type;              // 0x05 provisional: the D3DTEXTURESTAGESTATETYPE index
    uint8_t pad_006[2];
};
static_assert(offsetof(PendingStageState_005f04b8, value) == 0x0, "PendingStageState_005f04b8::value");
static_assert(offsetof(PendingStageState_005f04b8, stage) == 0x4, "PendingStageState_005f04b8::stage");
static_assert(offsetof(PendingStageState_005f04b8, type) == 0x5, "PendingStageState_005f04b8::type");
static_assert(sizeof(PendingStageState_005f04b8) == 8, "sizeof PendingStageState_005f04b8");
#pragma pack(pop)

#endif  // GP4_TYPES_CLASS_005F04B8_MEMBERS_H

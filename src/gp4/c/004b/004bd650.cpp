#include <gp4/gp4.h>

#pragma pack(push, 1)
struct OverlaySlot_004bd650 {
    int32_t Owner;
    int32_t Priority;
    int32_t State;
    uint8_t Unknown0c[0xc];
};
struct Overlay_004bd650 {
    uint8_t Unknown0000[0x1b40];
    OverlaySlot_004bd650 Slots[16];
    uint32_t ActiveSlot;        // +0x1cc0
    uint8_t Unknown1cc4[0x224];
    int32_t Owner1ee8;
};
#pragma pack(pop)

// Picks the active overlay slot: the last busy slot of the current owner with priority 3, else 2,
// else 1, else any slot in state 0xe.
// FUNCTION: GP4 0x004bd650
void __fastcall CGP4TVOverlay_PickActiveSlotByPriority(Overlay_004bd650* self, void* /*edx*/) {
    self->ActiveSlot = 0x10;
    uint32_t best3 = 0x10;
    uint32_t best2 = 0x10;
    uint32_t best1 = 0x10;
    uint32_t fallback = 0x10;
    for (uint32_t i = 0; i < 0x10; i++) {
        OverlaySlot_004bd650* slot = &self->Slots[i];
        int32_t priority = slot->Priority;
        if (priority == 3 && slot->State != 0x10 && slot->Owner == self->Owner1ee8)
            best3 = i;
        if (priority == 2 && slot->State != 0x10 && slot->Owner == self->Owner1ee8)
            best2 = i;
        if (priority == 1 && slot->State != 0x10 && slot->Owner == self->Owner1ee8)
            best1 = i;
        if (slot->State == 0xe)
            fallback = i;
    }
    if (best3 != 0x10) {
        self->ActiveSlot = best3;
        return;
    }
    uint32_t pick = best2;
    if (pick == 0x10) {
        pick = best1;
        if (pick == 0x10) {
            pick = fallback;
            if (pick == 0x10)
                return;
        }
    }
    self->ActiveSlot = pick;
}
GP4_IMPL(0x004bd650, CGP4TVOverlay_PickActiveSlotByPriority,
         "thiscall(ptr[0x1ef0]:{*bytes, 0x1b40*16/0x18:i32{=0,1}, 0x1b44*16/0x18:i32{=0,1,2,3,4,5,6,7}, 0x1b48*16/0x18:i32{=0x10,0xe,0}, 0x1ee8:i32{=0,1}}) -> void")

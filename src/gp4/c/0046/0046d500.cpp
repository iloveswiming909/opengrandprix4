#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Emitter_0046d500 {
    uint8_t* Slots00;
    uint8_t Unknown04[0x51];
    uint8_t Disabled55;
    uint8_t Active56;
    uint8_t Unknown57[0x4c1];
    float Value518;
    uint8_t Unknown51c[4];
};
struct Slot_0046d500 {
    uint8_t Unknown00[0x4e0];
    float Field4e0;
    uint8_t Unknown4e4[4];
};
#pragma pack(pop)

// FUNCTION: GP4 0x0046d500
void __fastcall FUN_0046d500(Emitter_0046d500* self, void* /*edx*/) {
    if (self->Disabled55 == 1 || self->Active56 == 0) return;
    Slot_0046d500* slot = reinterpret_cast<Slot_0046d500*>(self->Slots00);
    slot->Field4e0 = self->Value518;
    gp4::thiscall_<0x0046c5b0, void>(self->Slots00);
}
GP4_IMPL(0x0046d500, FUN_0046d500, "thiscall(ptr[0x520]:{*bytes, 0:ptr[0x4e8]:bytes, 0x55:u8{=0,1}, 0x56:u8{=0,1}, 0x518:f32{=-1000000.0,-1.0,0.0}}) -> void")

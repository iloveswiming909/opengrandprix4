#include <gp4/gp4.h>

struct Unknown_004d28f0_Sink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual int Slot5(uint32_t a, uint32_t b) = 0;
};

#pragma pack(push, 1)
struct Unknown_004d28f0 { uint8_t Unknown00[0x8c]; Unknown_004d28f0_Sink* Sink8c; };
#pragma pack(pop)

// Calls the empty routine 0x005ae990, then forwards to virtual slot 5 of the object at +0x8c with the
// first argument's low byte merged into the second argument's upper half.
// FUNCTION: GP4 0x004d28f0
int __fastcall FUN_004d28f0(Unknown_004d28f0* self, void* /*edx*/, uint8_t a, uint32_t b) {
    gp4::cdecl_<0x005ae990, void>();
    return self->Sink8c->Slot5((b & 0xffff0000u) | a, b);
}
GP4_IMPL(0x004d28f0, FUN_004d28f0, "thiscall(ptr[0x98]:{0x8c:ptr[0x20]:{0*4/4:ptr[0x40]:{0x14:u32{=0x005a82a0}}}}, u8, u32) -> i32")

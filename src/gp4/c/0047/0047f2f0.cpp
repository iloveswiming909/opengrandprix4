#include <gp4/gp4.h>

struct Unknown_0047f2f0_Item {
    virtual int Slot00() = 0;
    virtual int Slot04() = 0;
    virtual int Slot08() = 0;
    virtual int Slot0c() = 0;
    virtual void Slot10() = 0;
};

#pragma pack(push, 1)
struct Unknown_0047f2f0 {
    uint8_t Unknown00[8];
    uint8_t Flag08;
    uint8_t Unknown09[3];
    Unknown_0047f2f0_Item* Items0c[4];
    uint8_t Unknown1c[0x40];
    int32_t Count5c;
    uint32_t Field60;
    uint32_t Field64;
};
#pragma pack(pop)

// FUNCTION: GP4 0x0047f2f0
void __fastcall FUN_0047f2f0(Unknown_0047f2f0* self, void* /*edx*/) {
    if (self->Flag08 != 1 && self->Field64 != 0 && self->Field60 != 0 && self->Count5c > 0) {
        for (int32_t i = 0; i < self->Count5c; i++) {
            self->Items0c[i]->Slot10();
        }
    }
}
GP4_IMPL(0x0047f2f0, FUN_0047f2f0, "thiscall(ptr[0x68]:{0x8:u8{=0,1}, 0xc*4/4:ptr[8]:{0:ptr[0x14]:{0x10:u32{=0x005cb680}}}, 0x5c:i32[-1..4], 0x60:u32{=0,1}, 0x64:u32{=0,1}}) -> void")

#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004a57d0_Rec {
    uint8_t Unknown00[0x3c];
    float Field3C;
    uint8_t Unknown40[0x10];
    float Field50;
    uint8_t Unknown54[8];
    float Field5C;
    float Field60;
    uint8_t Unknown64[0x118];
    float Field17C;
    float Field180;
    uint8_t Unknown184[4];
    uint64_t Field188;
};
struct Unknown_004a57d0_Slot {
    Unknown_004a57d0_Rec* Rec;
    uint32_t Unknown04;
};
struct Unknown_004a57d0 {
    uint8_t Unknown00[0x20];
    Unknown_004a57d0_Slot Slots[4];
};
#pragma pack(pop)

// FUNCTION: GP4 0x004a57d0
void __fastcall FUN_004a57d0(Unknown_004a57d0* self, void* /*edx*/, uint32_t low, uint32_t high, int index) {
    self->Slots[index].Rec->Field188 += (static_cast<uint64_t>(high) << 32) | low;
    if (self->Slots[index].Rec->Field188 > 10000) {
        self->Slots[index].Rec->Field17C += GP4_GLOBAL(float, 0x005f04dc);
        if (self->Slots[index].Rec->Field17C >= GP4_GLOBAL(float, 0x005f0428)) {
            self->Slots[index].Rec->Field17C = 0.0f;
            self->Slots[index].Rec->Field180 += GP4_GLOBAL(float, 0x005f04dc);
            if (self->Slots[index].Rec->Field180 >= GP4_GLOBAL(float, 0x005f0428)) {
                self->Slots[index].Rec->Field180 = 0.0f;
            }
        }
        self->Slots[index].Rec->Field188 = 0;
    }
    self->Slots[index].Rec->Field3C =
        GP4_GLOBAL(float, 0x005f04dc) - (GP4_GLOBAL(float, 0x0064aaac) + GP4_GLOBAL(float, 0x0064aaac));
    self->Slots[index].Rec->Field50 =
        GP4_GLOBAL(float, 0x005f04dc) - (GP4_GLOBAL(float, 0x0064aab0) + GP4_GLOBAL(float, 0x0064aab0));
    self->Slots[index].Rec->Field5C = GP4_GLOBAL(float, 0x0064aaac) + self->Slots[index].Rec->Field17C;
    self->Slots[index].Rec->Field60 = GP4_GLOBAL(float, 0x0064aab0) + self->Slots[index].Rec->Field180;
}
GP4_IMPL(0x004a57d0, FUN_004a57d0,
         "thiscall(ptr[0x40]:{0x20*4/8:ptr[0x190]:{*bytes, 0x17c:f32{=0.0,0.5,1.0,-1.0,2.0}, 0x180:f32{=0.0,0.5,1.0,-1.0,2.0}, 0x188:u32{=0,1,9999,10000,10001,0xffffffff}, 0x18c:u32{=0,0,1,0xffffffff}}}, u32{=0,1,2,10000,0xffffffff}, u32{=0,0,1,0xffffffff}, i32[0..3]) -> void; gfields={0x0064aaac:f32{=0.0,0.25,-1.5,3.0}, 0x0064aab0:f32{=0.0,0.25,-1.5,3.0}}")

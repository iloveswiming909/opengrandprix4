#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005aae70 {
    uint8_t unknown00[0x3a];
    uint8_t effect;
    uint8_t unknown3b[0x1b];
    uint8_t playing;
};
#pragma pack(pop)

// Chooses the effect of the voice; while it plays, the effect starts again.
// FUNCTION: GP4 0x005aae70
int __fastcall FUN_005aae70(Unknown_005aae70* self, void* /*edx*/, uint8_t effect)
{
    if (self->effect != effect) {
        self->effect = effect;
        if (self->playing == 1) {
            gp4::thiscall_<0x005aa600, void>(self);
            gp4::thiscall_<0x005aa570, void>(self);
        }
    }
    return 0;
}
GP4_IMPL(0x005aae70, FUN_005aae70, "thiscall(ptr[0x60]:{*bytes, 0x3a:u8{=0,1}, 0x56:u8{=0,1,1,2}}, u8{=0,1,2}) -> i32; model=0x5aa600+0x5aa570")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bbee0 {
    uint8_t Unknown00[0x2c];
    int32_t Index2c;
    int32_t Index30;
    int32_t Index34;
};
#pragma pack(pop)

#define DAT_00b471c4 GP4_GLOBAL(void*, 0x00b471c4)

static const uint8_t* FlagTable() { return &GP4_ARRAY(uint8_t, 0x00b304d4)[0]; }

// FUNCTION: GP4 0x005bbee0
void __fastcall FUN_005bbee0(Unknown_005bbee0* self, void* /*edx*/) {
    int32_t i = self->Index2c;
    if (FlagTable()[i] != 0) {
        uint8_t* p = (uint8_t*)gp4::thiscall_<0x005bcd00, int>(DAT_00b471c4, i);
        gp4::thiscall_<0x005bbf70, int>(self, *(int32_t*)(p + 0x20), 0, 0);
    }
    i = self->Index30;
    if (FlagTable()[i] != 0) {
        uint8_t* p = (uint8_t*)gp4::thiscall_<0x005bcd00, int>(DAT_00b471c4, i);
        gp4::thiscall_<0x005bc080, int>(self, *(int32_t*)(p + 0x20), 0, 0);
        gp4::thiscall_<0x005bc1f0, int>(self, *(int32_t*)(p + 0x20), 0, 0);
    }
    i = self->Index34;
    if (FlagTable()[i] != 0) {
        uint8_t* p = (uint8_t*)gp4::thiscall_<0x005bcd00, int>(DAT_00b471c4, i);
        gp4::thiscall_<0x005bc180, int>(self, *(int32_t*)(p + 0x20), 0, 0);
    }
}
GP4_IMPL(0x005bbee0, FUN_005bbee0, "thiscall(ptr[0x100]:{0:f32, 4:f32, 8:f32, 0x10:f32, 0x14:f32, 0x18:f32, 0x28:u8{=0,1}, 0x2c:i32[1..0x38], 0x30:i32[1..0x38], 0x34:i32[1..0x38]}) -> void; gfields={0x00b304d4*57/1:u8{=0,1}, 0x00b471c4:ptr[0x200]:{0x14*56/4:ptr[0x40]:bytes}}")

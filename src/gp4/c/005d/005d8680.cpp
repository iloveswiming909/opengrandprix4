#include <gp4/gp4.h>

// FUNCTION: GP4 0x005d8680
void __fastcall FUN_005d8680(uint8_t* self, void* /*edx*/) {
    uint32_t index = GP4_FIELD(uint32_t, self, 0xfc);
    void* object = GP4_ARRAY(void*, 0x00b35afc)[index];
    if (object != nullptr) {
        gp4::thiscall_<0x005c1250, void>(object);
    }
    gp4::thiscall_<0x005bb3d0, void>(self + 0xe8);
}
GP4_IMPL(0x005d8680, FUN_005d8680, "thiscall(ptr[0x100]:{0xfc:u32[0..7]}) -> void; gfields={0x00b35afc*8/4:nptr[0x40]:{0x18:u32{=0}}}")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005ab270 {
    uint8_t Unknown00[0x3b];
    uint8_t Flag3b;
    uint8_t Unknown3c[8];
    int32_t Value44;
};
#pragma pack(pop)

// NO MATCH v1: coverage - the sound object's real slot +0x2c always returns 0, so al == 1 after the flag at
// +0x3b was 1 never occurred; the spec now gives the sound object a vtable of ret-4 stubs (0x005a82b0 returns
// 1, 0x005a8270 returns 0).
// When the byte at +0x3b is 1 and 0x005aaf70 returns 1 in al, returns 0x1777; otherwise stores the stack
// argument at +0x44 and returns 0.
// FUNCTION: GP4 0x005ab270
int32_t __fastcall FUN_005ab270(Unknown_005ab270* self, void* /*edx*/, int32_t value) {
    if (self->Flag3b == 1) {
        uint8_t r = static_cast<uint8_t>(gp4::thiscall_<0x005aaf70, uint32_t>(self));
        if (r == 1) {
            return 0x1777;
        }
    }
    self->Value44 = value;
    return 0;
}
GP4_IMPL(0x005ab270, FUN_005ab270, "thiscall(ptr[0x100]:{0x1c:ptr[0x40]:{0:ptr[0x100]:{0x2c:u32{=0x005a82b0,0x005a8270}, 0x78:u32{=0x005a82b0,0x005a8270}, 0x80:u32{=0x005a8270}}}, 0x3b:u8{=0,1}, 0x54:u16{=0xffff,0,1}, 0x56:u8{=0,1,2}}, i32) -> i32")

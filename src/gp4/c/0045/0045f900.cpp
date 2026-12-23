#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0045f900 {
    uint8_t Unknown00[0x1ac];
    void* Device;
};
#pragma pack(pop)

// Draws through 0x00457060 with render state 0xe of the device switched off for the call and set
// back to 1 afterwards.
// FUNCTION: GP4 0x0045f900
int __fastcall FUN_0045f900(Unknown_0045f900* self, void* /*edx*/, int a, void* b, int c) {
    gp4::thiscall_<0x0044d290, int>(self->Device, 0xe, 0);
    gp4::thiscall_<0x00457060, void>(self, a, b, c);
    return gp4::thiscall_<0x0044d290, int>(self->Device, 0xe, 1);
}
GP4_IMPL(0x0045f900, FUN_0045f900, "thiscall(ptr[0x200]:{0x1ac:ptr[0xe80]:{0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0xe74:u8}, 0x1b0:u32{=4}, 0x1b4:nptr[0x100]:{0x10*4/0x34:i32{=0,1,0xffffffff}}, 0x1c0:ptr[0x280]:bytes, 0x1e4:ptr[0x40]:bytes, 0x1e8:u32[0..16], 0x1ec:u32[0..2], 0x1f0:ptr[0x400]:{0x170*2/0x1cc:u32{=0}}, 0x1f8:u8{=0,1}, 0x1fc:u32[0..3]}, i32{=0xffffffff,0,1,2,3}, nptr[0x40]:bytes, i32) -> i32")

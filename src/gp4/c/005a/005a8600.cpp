#include <gp4/gp4.h>

// Calls PrioritySlots_Allocate (0x005b1f80) on the object at +4 with the second and third stack arguments
// (the first is not used), and returns its result. Callee pops its two arguments: `ret 12` here.
// FUNCTION: GP4 0x005a8600
int32_t __fastcall FUN_005a8600(void* self, void* /*edx*/, int32_t unused, int32_t second, int32_t third) {
    (void)unused;
    void* next = *reinterpret_cast<void* const*>(static_cast<uint8_t*>(self) + 4);
    return gp4::thiscall_<0x005b1f80, int32_t>(next, second, third);
}
GP4_IMPL(0x005a8600, FUN_005a8600, "thiscall(ptr[0x290]:{*bytes, 4:ptr[0x18]:{0:u32{=0x5f9e90}, 4:ptr[0x290]:{*bytes, 0:u32{=0x5f9c80}, 4:ptr[0x18]:{0:u32{=0x5f9e90}, 0xa:u16{=0x20}, 0xc:ptr[0x80]:{0*32/4:u32{=0,1}}, 0x10:ptr[0x20]:bytes}, 8:u32{=0}, 0xc:u32{=0}, 0x10:u32{=0}, 0x14:ptr[0x80]:bytes, 0x18:ptr[0x80]:zero, 0x1c:ptr[0x80]:{0*32/4:ptr[0x40]:bytes}, 0x2c:ptr[0x20]:u8{=0,1}, 0x36:u16{=0,1,4,0x20}, 0x3c:u8{=0}, 0x3d:u8{=0}, 0x1a4:u32{=0}, 0x1cc:u32{=0}, 0x1d0:u32{=0}, 0x25c:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSoundBuffer}, 0x260:ptr[0x80]:zero, 0x278:ptr[0x80]:zero, 0x284:u32{=0}}, 8:u8{=0,1,2,3,5,0xff}, 0xa:u16{=0,1,2,3,5,8,0x20}, 0xc:ptr[0x80]:{0*32/4:u32{=0,1,1}}, 0x10:ptr[0x20]:bytes, 0x14:u16{=0,1,2,7,0x1f,0xffff}}}, i32, u32{=0,1,2,3,4,5,0xff,0x105}, ptr[4]:bytes) -> i32")

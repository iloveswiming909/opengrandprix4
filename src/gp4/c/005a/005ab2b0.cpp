#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005ab2b0 { uint8_t Unknown00[0x48]; int32_t Value48; };
#pragma pack(pop)

// Returns 0x1777 when 0x005aaf70 reports 1 in al; otherwise stores the argument at +0x48 and returns 0.
// FUNCTION: GP4 0x005ab2b0
int32_t __fastcall FUN_005ab2b0(Unknown_005ab2b0* self, void* /*edx*/, int32_t value) {
    uint8_t r = gp4::thiscall_<0x005aaf70, uint8_t>(self);
    if (r == 1) {
        return 0x1777;
    }
    self->Value48 = value;
    return 0;
}
GP4_IMPL(0x005ab2b0, FUN_005ab2b0, "thiscall(ptr[0x100]:{0x1c:ptr[0x290]:{0:u32{=0x005f9eb8}, 4:ptr[0x20]:{0xc:ptr[0x20]:u32{=0,1}, 0x10:ptr[0x20]:bytes}, 0x2c:ptr[0x20]:zero, 0x3c:u8{=0,1}, 0x25c:ptr[0x20]:{0*8/4:nptr[16]:com=IDirectSoundBuffer}, 0x260:ptr[0x20]:{0*8/4:nptr[16]:com=IDirectSoundBuffer}}, 0x3b:u8{=0,1}, 0x54:u16{=0xffff,0,1,7}, 0x56:u8{=0,1,2}}, i32) -> i32")

#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_00458320 {
    uint8_t Unknown00[0xa0];
    char Name0a0[0x104];
    void (__cdecl* Callback1a4)(Unknown_00458320* self);
};
#pragma pack(pop)

// FUNCTION: GP4 0x00458320
void __fastcall FUN_00458320(Unknown_00458320* self)
{
    gp4::thiscall_<0x004545e0, int>(self);
    if (strlen(self->Name0a0) != 0) {
        gp4::thiscall_<0x004569d0, int>(self, self->Name0a0, 0);
        return;
    }
    if (self->Callback1a4 != 0) {
        self->Callback1a4(self);
    }
}
GP4_IMPL(0x00458320, FUN_00458320, "thiscall(ptr[0x2a0]:{0xa0:u8{=0,0x41}, 0x1a4:u32{=0,0x005b4f20}, 0x1ac:ptr[8]:{4:ptr[0x40]:layout=texmgr_00451540}, 0x1b0:u32{=0,1}, 0x1b4:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x005a82b0,0x005a8270}}}, 0x1b8:nptr[0x10]:bytes, 0x1bc:nptr[0x10]:bytes, 0x1c0:nptr[0x10]:bytes, 0x1c4:nptr[0x10]:bytes, 0x1c8:nptr[0x10]:bytes, 0x1cc:nptr[0x10]:bytes, 0x1d0:nptr[0x10]:bytes, 0x1d4:u32{=0,1}, 0x1d8:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x005a82b0,0x005a8270}}}, 0x1dc:u32{=0,1}, 0x1e0:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x005a82b0,0x005a8270}}}, 0x1e4:nptr[0x10]:bytes, 0x1f0:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x005a82b0,0x005a8270}}}, 0x200:u32[0..4], 0x204:nptr[0x10]:{0*4/4:i32[-1..7]}, 0x208:u32[0..4], 0x20c:nptr[0x10]:{0*4/4:i32{=0xffffffff,0,1}}, 0x210:nptr[8]:{4:nptr[8]:{4:nptr[8]:{4:u32{=0}}}}, 0x214:nptr[8]:{4:nptr[8]:{4:nptr[8]:{4:u32{=0}}}}}) -> void; gfields={0x00a05c28:u32{=0,1}, 0x00a05c30:u32{=1}, 0x00a05c2c:u32{=0}, 0x00a03a1c:u32{=0}, 0x00a03a20:u32{=0}, 0x00a05c3c:u32{=0}}")

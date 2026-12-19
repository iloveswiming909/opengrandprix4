#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046f540 { uint8_t Unknown00[0x4c]; uint32_t Mgr4c; uint8_t Unknown50[0xd88 - 0x50]; uint32_t Mesh0d88; uint32_t Mesh0d8c; };
#pragma pack(pop)

// FUNCTION: GP4 0x0046f540
int __fastcall CockpitDestructor(Unknown_0046f540* self, void* /*edx*/) {
    gp4::cdecl_<0x0045bcc0, int>((uint8_t*)self + 0x48);
    if (self->Mesh0d88 != 0)
        gp4::thiscall_<0x00450e90, int>(*(void**)(self->Mgr4c + 4), GP4_GLOBAL(uint32_t, 0x00a4a208));
    if (self->Mesh0d8c != 0)
        return gp4::thiscall_<0x00450e90, int>(*(void**)(self->Mgr4c + 4), GP4_GLOBAL(uint32_t, 0x00a4a20c));
    return 0;
}
GP4_IMPL(0x0046f540, CockpitDestructor, "thiscall(ptr[0xe00]:{0x48:nptr[0x40]:{0:ptr[0x10]:{4:ptr[0xba0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 4:i32{=-1,0,1}, 8:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0xc:u32{=0x00a80100,0x00a80200,0x00a80400,0}}, 0x4c:ptr[0x40]:{4:ptr[0x40]:{0x2c:ptr[0x40]:{0*8/4:nptr[0x40]:{0:u32{=0x005f0d14}, 4:ptr[0x20]:{0:u32{=0x005f0d14}}}}}}, 0xd88:u32{=0,1}, 0xd8c:u32{=0,1}}) -> i32; gfields={0x00a4a208:i32[0..7], 0x00a4a20c:i32[0..7], 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")

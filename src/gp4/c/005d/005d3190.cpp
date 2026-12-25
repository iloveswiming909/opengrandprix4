#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d3190 {
    uint8_t Unknown00[0xe0]; uint8_t Visible0e0; uint8_t Unknown0e1[0x83]; uint8_t Member164[0x634];
    uint8_t* Items798; uint32_t Unknown79c; int32_t Count7a0;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005d3190
void __fastcall FUN_005d3190(Unknown_005d3190* self, void* /*edx*/) {
    if (self->Visible0e0 != 0) {
        gp4::thiscall_<0x005b9ea0, int>((void*)0x00b475c8, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0);
        gp4::thiscall_<0x005cd4d0, int>(self->Member164);
        for (int32_t i = 0; i < self->Count7a0; i++) {
            gp4::Regs r = {};
            r.ecx = (uint32_t)(self->Items798 + i * 0x5e4);
            gp4::call_regs(0x005d27a0, r);
        }
        gp4::thiscall_<0x005b9fe0, int>((void*)0x00b475c8);
    }
}
GP4_IMPL(0x005d3190, FUN_005d3190, "thiscall(ptr[0x7b0]:{0xe0:u8{=0,1,1}, 0x164:nptr[16]:com=IDirect3DVertexBuffer8, 0x178:i32{=0,1}, 0x184:f32{=0.5,2.0}, 0x188:f32{=0.5,2.0}, 0x18c:i32{=0,1}, 0x190:u8{=0,1}, 0x194:i32{=0,0,1}, 0x198:f32[-10..10], 0x19c:f32[-10..10], 0x798:ptr[0x1200]:{0*3/0x5e4:ptr[0x40]:{0x8:u32{=0x005cb680}}},0x7a0:i32[0..3]}) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8+rscache_00b2dd20; comfail=off")

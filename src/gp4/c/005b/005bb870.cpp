#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Gadget_005bb870 {
    uint8_t Unknown00[0x40];
    uint32_t Vtable40;
    uint8_t Unknown44[0x40];
    uint32_t Field84;
    uint8_t Unknown88[0x50];
    uint8_t FlagD8;
    uint8_t UnknownD9[0x5f];
    void* Ptr138;
    uint8_t Unknown13c[0x80];
    float Value1bc;
    uint8_t Unknown1c0[0x420];
};
struct Object_005bb870 {
    uint8_t Unknown00[0x40];
    Gadget_005bb870 Gadget40;
    uint8_t Unknown620[0x0c];
    float Value62c;
    uint8_t Unknown630[0x08];
    uint8_t Flag638;
    uint8_t Unknown639[0x03];
    int32_t Value63c;
    uint32_t Colour640;
    int32_t Index644;
    int32_t Index648;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005bb870
void __fastcall FUN_005bb870(Object_005bb870* self, void* /*edx*/) {
    gp4::thiscall_<0x005cd2c0, int32_t>(self, 0u, 0u, 0u, 0x3dcccccdu, 0x3dcccccdu,
                                        self->Colour640, self->Index644, self->Index648, 1, 1);
    const int32_t style = self->Value63c;
    gp4::thiscall_<0x005bd760, int32_t>(&self->Gadget40, 0, 0, 0, 0, 0x3dcccccdu, 0x3dcccccdu, 1,
                                        0x3f800000u, 1, style, style, style, 9, 0, 0, 2, 0);
    gp4::Regs rb{};
    rb.ecx = reinterpret_cast<uint32_t>(&self->Gadget40);
    rb.st_out = 1;
    gp4::call_regs(0x005be2c0, rb);
    self->Value62c = gp4::x87::narrow_f32(gp4::x87::out_st(rb, 0));
    self->Flag638 = 1;
}
#define G_ "0x40:u32{=0x005fa138}, 0xda:u8{=0,1}, 0x88:u32{=0,2,10}, 0x8c:u32{=0,2,10}, 0xe0:u32{=0}, 0xe4:u32{=0}, 0x108:u32{=0}, 0xc4:f32{=0,10.5,-3.0,100.0}, 0xc8:f32{=0,7.25,50.0}, 0xcc:f32{=1.0,20.0}, 0xd0:f32{=1.0,30.0}, 0x134:nptr[16]:com=IDirect3DVertexBuffer8, 0x13c:u32{=0}, 0x178:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x180:u32{=0,1,2,0x10000,0x10001}, 0x19c:u8{=0,1}, 0x1a4:f32, 0x1c4:f32{=1.0,0.5}, 0x1cc:i32{=1}, 0x1d0:i32[0..3], 0x1d4:i32[0..3], 0x1d8:u8{=0,1}, 0x1fc:f32, 0x608:nptr[0x100]:bytes, 0x60c:u32{=0,0,1}, 0x614:u32{=0,1}"
GP4_IMPL(0x005bb870, FUN_005bb870, "thiscall(ptr[0x650]:{*bytes, 0:nptr[16]:com=IDirect3DVertexBuffer8, 0x28:i32{=0}, " G_ ", 0x62c:f32, 0x638:u8{=0,1}, 0x63c:i32[0..3], 0x640:u32{0,0xff000000,0xffffffff}, 0x644:i32{=0}, 0x648:i32{=0,1}}) -> void; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}, 0x009ed5bc:i32{=480,600}, 0x00b2e5b4:ptr[0x120]:{0x0:u32{=0x1234},0x4:u32{=0},0x10c:i32{=0},0x114:i32{=1}}, 0x00b2e7c0:ptr[0x300]+0x80:i32[2..2048]}")

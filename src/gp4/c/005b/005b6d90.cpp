#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b6d90_Inner { uint8_t Unknown00[0x14]; int32_t Field14; uint8_t Unknown18[4]; int32_t Field1c; int32_t Kind20; };
struct Unknown_005b6d90 {
    uint8_t Flag00;
    uint8_t Unknown01[0x63f];
    int32_t Saved640;
    uint8_t Unknown644[0x49];
    uint8_t Flag68d;
    uint8_t Unknown68e[0x200e];
    int32_t Saved269c;
    uint8_t Unknown26a0[0x28];
    Unknown_005b6d90_Inner* Inner26c8;
    int32_t Value26cc;
};
#pragma pack(pop)

#define DAT_009ed5c4 GP4_GLOBAL(uint8_t, 0x009ed5c4)
#define DAT_00b4762c GP4_GLOBAL(uint8_t, 0x00b4762c)
#define DAT_00b4764a GP4_GLOBAL(uint8_t, 0x00b4764a)

// FUNCTION: GP4 0x005b6d90
void __fastcall Menu_SwitchInnerKind(Unknown_005b6d90* self, void* /*edx*/, int32_t index) {
    self->Saved269c = self->Saved640;
    self->Saved640 = 0;
    Unknown_005b6d90_Inner* inner = self->Inner26c8;
    if (inner == 0) return;
    int32_t kind = inner->Kind20;
    if (kind != index) {
        DAT_009ed5c4 = 1;
        gp4::thiscall_<0x005bafc0, int>((void*)0x00b47188, self->Inner26c8);
        self->Value26cc = GP4_ARRAY(int32_t, 0x00b35afc)[index];
        DAT_00b4762c = 1;
        self->Inner26c8->Field14 = self->Inner26c8->Field1c;
        self->Flag68d = 1;
        DAT_00b4764a = 1;
        return;
    }
    if (kind != 0x37 && index != 0x3b && index != 0x44) {
        DAT_009ed5c4 = 1;
        gp4::thiscall_<0x005bafc0, int>((void*)0x00b47188, self->Inner26c8);
        self->Value26cc = GP4_ARRAY(int32_t, 0x00b35afc)[index];
        DAT_00b4762c = 1;
        self->Inner26c8->Field14 = self->Inner26c8->Field1c;
        self->Flag68d = 1;
        DAT_00b4764a = 1;
        self->Flag00 = 1;
    }
}
GP4_IMPL(0x005b6d90, Menu_SwitchInnerKind, "thiscall(ptr[0x26e0]:{0x640:u32, 0x26c8:nptr[0x40]:{0*4/4:ptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32, 0x18:i32, 0x1c:u32, 0x20:i32{=0x37,0x3b,0x44,1,2,3}}}, i32{=0x37,0x3b,0x44,1,2,3}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")

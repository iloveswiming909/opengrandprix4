#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_4cd0e0 {
    uint8_t Unknown00[0x58];
    uint8_t* Src58;
    uint8_t Unknown5C[0x0c];
    uint8_t* Obj68;
    uint8_t* Obj6C;
    uint8_t* Obj70;
    uint8_t* Obj74;
    uint8_t* Obj78;
    uint8_t* Obj7C;
    uint8_t* Obj80;
    uint16_t Id84;
    uint16_t Id86;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004cd0e0
int __fastcall FUN_004cd0e0(Unknown_4cd0e0* self, void* /*edx*/) {
    self->Obj68 = self->Src58;
    if (!self->Obj68) return 1;
    self->Obj6C = *(uint8_t**)(self->Obj68 + 0x74);
    if (!self->Obj6C) return 1;
    self->Obj70 = *(uint8_t**)(self->Obj6C + 0x258);
    if (!self->Obj70) return 1;
    self->Obj74 = self->Obj70 + 0x14;
    if (!self->Obj74) return 1;
    self->Obj78 = *(uint8_t**)(self->Obj6C + 0x248);
    if (!self->Obj78) return 1;
    self->Obj7C = *(uint8_t**)(self->Obj6C + 0x238);
    if (!self->Obj7C) return 1;
    self->Obj80 = *(uint8_t**)(self->Obj7C + 8);
    if (!self->Obj80) return 1;
    self->Id84 = 0x3a;
    self->Id86 = 0x3d;
    gp4::thiscall_<0x005a7820, int>(self->Obj80, (int)0x3a, 3);
    gp4::thiscall_<0x005a7820, int>(self->Obj80, (int)self->Id86, 3);
    gp4::thiscall_<0x005a7640, int>(self->Obj80, (int)self->Id84, 0);
    gp4::thiscall_<0x005a7640, int>(self->Obj80, (int)self->Id86, 0);
    gp4::thiscall_<0x004d4bc0, int>(self);
    int r = gp4::thiscall_<0x005a79d0, int>(self->Obj80, (int)self->Id84);
    gp4::thiscall_<0x004d4b80, int>(self, r);
    r = gp4::thiscall_<0x005a79d0, int>(self->Obj80, (int)self->Id86);
    gp4::thiscall_<0x004d4b80, int>(self, r);
    return 0;
}
GP4_IMPL(0x004cd0e0, FUN_004cd0e0, "thiscall(ptr[0x100]:{0:u32{=0x00640302,0x00640203,0x00640000,0x00640305,0x00640a05}, 0x54:ptr[0x10]:{4:u16{=0}}, 0x64:u8{=0}, 0x58:nptr[0x300]:{0x74:nptr[0x300]:{0x258:u32{=0,0xffffffec,0x1000}, 0x248:nptr[0x40]:bytes, 0x238:nptr[0x40]:{8:nptr[0x20]:{4:nptr[0x20]:{8:ptr[0x40]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16[0..8], 8:ptr[0x40]:{0x10:nptr[0x100]:bytes}, 0xc:ptr[0x20]:bytes}, 0x1c:ptr[0x100]:{0:ptr[0xd8]:{0xd0:u32{=0x005bc6e0}}}, 0x54:u16, 0x56:u8{0,1}}}, 0xc:ptr[0x20]:bytes}}}}}}}) -> i32")

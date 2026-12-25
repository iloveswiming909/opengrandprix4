#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec3_004a6ce0 { float x, y, z; };
struct Unknown_rec_004a6ce0 {
    void* Owner00;
    uint8_t Unknown04;
    uint8_t Unknown05[3];
    uint32_t Unknown08;
    uint8_t Unknown0c;
    uint8_t Unknown0d[3];
    Vec3_004a6ce0 Unknown10;
    Vec3_004a6ce0 Unknown1c;
    uint32_t Unknown28;
    uint32_t Unknown2c;
    uint8_t Unknown30[0x10];
    uint8_t Unknown40;
    uint8_t Unknown41[3];
    uint32_t Unknown44;
    uint32_t Unknown48;
    uint8_t Unknown4c[0xc];
    Vec3_004a6ce0 Unknown58;
    float Unknown64;
    uint8_t Unknown68;
};
struct Unknown_004a6ce0 {
    uint8_t Unknown00[0x14];
    Unknown_rec_004a6ce0* Items14[0x10];
    uint8_t Count54;
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

// FUNCTION: GP4 0x004a6ce0
int __fastcall FUN_004a6ce0(Unknown_004a6ce0* self, void* /*edx*/, int unused, Vec3_004a6ce0* pos,
                            Vec3_004a6ce0* target, float a4, float a5) {
    const int index = self->Count54;
    Vec3_004a6ce0 dir = *target;
    dir.x = dir.x - pos->x;
    dir.y = dir.y - pos->y;
    dir.z = dir.z - pos->z;
    gp4::stdcall_<0x0055bad9, int>(&dir, &dir);
    Unknown_rec_004a6ce0* mem = (Unknown_rec_004a6ce0*)GP4_IAT(HeapAlloc_t, 0x5f02a8)(
        GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, 0x6c);
    const float k = GP4_GLOBAL(float, 0x005f06b4);
    const gp4::x87::Ext sum = gp4::x87::ext_f32(a4) * gp4::x87::ext_f32(a4) * gp4::x87::ext_f32(k)
        + gp4::x87::ext_f32(a5) * gp4::x87::ext_f32(a5) * gp4::x87::ext_f32(k);
    self->Items14[self->Count54] = mem;
    self->Items14[self->Count54]->Owner00 = self;
    const float length = gp4::x87::narrow_f32(gp4::x87::fsqrt(sum));
    self->Items14[self->Count54]->Unknown04 = 1;
    self->Items14[self->Count54]->Unknown68 = 0;
    Unknown_rec_004a6ce0* rec = self->Items14[self->Count54];
    rec->Unknown58 = *pos;
    rec->Unknown64 = length;
    gp4::cdecl_<0x00453330, int>(pos->x, pos->y, pos->z, (float*)&target);
    pos->y = *(float*)&target;
    rec = self->Items14[self->Count54];
    rec->Unknown10 = *pos;
    rec = self->Items14[self->Count54];
    rec->Unknown10.y = gp4::x87::narrow_f32(gp4::x87::ext_f32(a5) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424))
                                            + gp4::x87::ext_f32(rec->Unknown10.y));
    self->Items14[self->Count54]->Unknown28 = *(uint32_t*)&a4;
    self->Items14[self->Count54]->Unknown2c = *(uint32_t*)&a5;
    self->Items14[self->Count54]->Unknown1c = dir;
    self->Items14[self->Count54]->Unknown08 = 0x3f800000;
    self->Items14[self->Count54]->Unknown0c = 0;
    self->Items14[self->Count54]->Unknown44 = 0;
    self->Items14[self->Count54]->Unknown48 = 0;
    self->Items14[self->Count54]->Unknown40 = 0;
    gp4::thiscall_<0x004a6940, int>(self, self->Items14[self->Count54], -1, 0);
    self->Count54++;
    return index;
}
GP4_IMPL(0x004a6ce0, FUN_004a6ce0, "thiscall(ptr[0x100]:{*bytes, 4:ptr[0x10]:{4:ptr[0x1000]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 0xb80:u32{=4}, 0xb84:u32{=4}, 0xb88:u32{=4}, 0xb8c:u32{=4}, 0xb90:ptr[0x100]:{0:u32{=0}}, 0xb94:ptr[0x100]:{0:u32{=0}}, 0xb98:u32{=0xffffffff}, 0xb9c:u32{=0xffffffff}}},0x54:u8[0..15]}, i32, ptr[0x10]:f32, ptr[0x10]:f32, f32[-1000..1000], f32[-1000..1000]) -> i32; globals=layout=d3ddev_00b2e808")

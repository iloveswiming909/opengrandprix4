#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

#pragma pack(push, 1)
struct Object_00481da0 {
    uint8_t Unknown00[4];
    void* TextureSet04;
    uint8_t Unknown08[4];
    Class_005f04b8* Engine0c;
    uint8_t Unknown10[0x1c - 0x10];
    int32_t TextureId1c;
    uint8_t Unknown20[8];
    IDirect3DVertexBuffer8* VertexBuffer28;
};
#pragma pack(pop)

// FUNCTION: GP4 0x00481da0
void __fastcall FUN_00481da0(Object_00481da0* self)
{
    if (self->VertexBuffer28 == 0) return;

    gp4::thiscall_<0x0044d290, int32_t>(self->Engine0c, 0x1b, 0);
    gp4::thiscall_<0x0044d290, int32_t>(self->Engine0c, 0xf, 0);
    gp4::thiscall_<0x0044d290, int32_t>(self->Engine0c, 0x2f, 4);
    gp4::thiscall_<0x0044d290, int32_t>(self->Engine0c, 0x1d, 0);
    gp4::thiscall_<0x0044d310, int32_t>(self->Engine0c, 0, 0xb, 0);
    gp4::thiscall_<0x0044d290, int32_t>(self->Engine0c, 0x8d, 0);
    gp4::thiscall_<0x0044d310, int32_t>(self->Engine0c, 0, 1, 2);
    gp4::thiscall_<0x0044d310, int32_t>(self->Engine0c, 0, 2, 2);
    gp4::thiscall_<0x0044d310, int32_t>(self->Engine0c, 0, 3, 0);

    {
        Class_005f04b8* engine = self->Engine0c;
        if (engine->textureFlags_1f9c[1] < 0 || engine->stageTexture_1f7c[1] != 0) {
            engine->stageTexture_1f7c[1] = 0;
            engine->textureFlags_1f9c[1] = 1;
            engine->texturesDirty_1fa4 = 1;
        }
    }

    gp4::thiscall_<0x0044d310, int32_t>(self->Engine0c, 1, 1, 1);
    gp4::thiscall_<0x0044d310, int32_t>(self->Engine0c, 1, 4, 1);
    gp4::thiscall_<0x0044d310, int32_t>(self->Engine0c, 0, 0x11, 2);
    gp4::thiscall_<0x0044d310, int32_t>(self->Engine0c, 0, 0x10, 2);

    // A D3DMATERIAL8 (17 floats) with every component 1.0.
    GP4_GLOBAL(float, 0x00a4b8f4) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b8f0) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b8ec) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b8e8) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b904) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b900) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b8fc) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b8f8) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b914) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b910) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b90c) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b908) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b924) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b920) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b91c) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b918) = 1.0f;
    GP4_GLOBAL(float, 0x00a4b928) = 1.0f;

    {
        Class_005f04b8* engine = self->Engine0c;
        const D3DMATERIAL8* material = reinterpret_cast<const D3DMATERIAL8*>(&GP4_GLOBAL(float, 0x00a4b8e8));
        if (engine->materialDirty_1fac < 0 || engine->material_1fa8 != material) {
            engine->material_1fa8 = material;
            engine->materialDirty_1fac = 1;
        }
    }
    {
        Class_005f04b8* engine = self->Engine0c;
        IDirect3DVertexBuffer8* vb = self->VertexBuffer28;
        if (reinterpret_cast<uint32_t>(vb) != engine->field_1fb0[0] || engine->field_1fc0[0] != 0x14) {
            engine->field_1fb0[0] = reinterpret_cast<uint32_t>(vb);
            engine->field_1fc0[0] = 0x14;
            engine->device_008->SetStreamSource(0, vb, 0x14);
        }
    }
    self->Engine0c->device_008->SetVertexShader(0x102);

    IDirect3DBaseTexture8* texture;
    {
        uint8_t* handles = reinterpret_cast<uint8_t*>(self->Engine0c->handles_004);
        int32_t index = gp4::thiscall_<0x0045e770, int32_t>(self->TextureSet04, self->TextureId1c);
        if (index == -1) {
            texture = 0;
        } else {
            uint8_t* table = *reinterpret_cast<uint8_t**>(handles + 0x24);
            texture = *reinterpret_cast<IDirect3DBaseTexture8**>(table + index * 0x4c + 0x38);
        }
    }
    {
        Class_005f04b8* engine = self->Engine0c;
        if (engine->textureFlags_1f9c[0] < 0 || engine->stageTexture_1f7c[0] != texture) {
            engine->stageTexture_1f7c[0] = texture;
            engine->textureFlags_1f9c[0] = 1;
            engine->texturesDirty_1fa4 = 1;
        }
    }

    Class_005f04b8* engine = self->Engine0c;
    gp4::Regs r = {};
    r.ecx = reinterpret_cast<uint32_t>(engine);
    gp4::call_regs(0x0044d440, r);
    engine->device_008->DrawPrimitive(5, 0, 2);
}
GP4_IMPL(0x00481da0, FUN_00481da0,
    "thiscall(ptr[0x30]:{4:ptr[0x20]:{0xc:ptr[0x100]:{0x18*8/0x1c:i32{=-1,0,1,2}}}, 0xc:ptr[0x2500]:{*bytes, 4:ptr[0x40]:{0x24:ptr[0x200]:{0x38*4/0x4c:u32{=0,0x40,0x80}}}, 8:ptr[16]:com=IDirect3DDevice8, 0x434*256/1:i8[-1..1], 0x574*256/1:u8{0xff,0xff,0,1,2}, 0xe74:u8[0..40], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1278*256/1:i8[-1..1], 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f78:u8[0..40], 0x1f7c*8/4:u32{=0,0x40,0x80}, 0x1f9c*8/1:i8[-1..1], 0x1fa4:u8{=0,1}, 0x1fa8:u32{=0xa4b8e8,0}, 0x1fac:i8[-1..1], 0x1fb0*4/4:u32{=0,0x40,0x80}, 0x1fc0:u32{=0,0x14}}, 0x1c:i32[0..7], 0x28:u32{=0,0x40,0x80}}) -> void")

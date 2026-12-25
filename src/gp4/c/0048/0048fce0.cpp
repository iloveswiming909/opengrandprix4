#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

#pragma pack(push, 1)
struct Object_0048fce0 {
    uint8_t Unknown00[0xc];
    Class_005f04b8* Engine0c;
    uint8_t Unknown10[0x4a0 - 0x10];
    int32_t Handle4a0;
    uint8_t Unknown4a4[0x15c0 - 0x4a4];
    IDirect3DVertexBuffer8* VertexBuffer15c0;
    uint32_t VertexCount15c4;
    uint8_t Unknown15c8[4];
    int32_t TextureIndex15cc;
};
#pragma pack(pop)

static inline void RenderState_0048fce0(Object_0048fce0* self, int32_t state, int32_t value) {
    gp4::thiscall_<0x0044d290, int32_t>(self->Engine0c, state, value);
}

static inline void StageState_0048fce0(Object_0048fce0* self, int32_t stage, int32_t type, int32_t value) {
    gp4::thiscall_<0x0044d310, int32_t>(self->Engine0c, stage, type, value);
}

// FUNCTION: GP4 0x0048fce0
void __fastcall FUN_0048fce0(Object_0048fce0* self, void* /*edx*/, int32_t /*unused*/)
{
    uint8_t* handles = reinterpret_cast<uint8_t*>(self->Engine0c->handles_004);
    if (self->Handle4a0 == -1) return;

    self->Engine0c->device_008->SetVertexShader(0x144);
    {
        Class_005f04b8* engine = self->Engine0c;
        IDirect3DVertexBuffer8* vb = self->VertexBuffer15c0;
        if (reinterpret_cast<uint32_t>(vb) != engine->field_1fb0[0] || engine->field_1fc0[0] != 0x1c) {
            engine->field_1fb0[0] = reinterpret_cast<uint32_t>(vb);
            engine->field_1fc0[0] = 0x1c;
            engine->device_008->SetStreamSource(0, vb, 0x1c);
        }
    }
    self->Engine0c->device_008->SetPixelShader(0);

    IDirect3DBaseTexture8* texture;
    if (self->TextureIndex15cc == -1) {
        texture = 0;
    } else {
        uint8_t* table = *reinterpret_cast<uint8_t**>(handles + 0x24);
        texture = *reinterpret_cast<IDirect3DBaseTexture8**>(table + self->TextureIndex15cc * 0x4c + 0x38);
    }
    {
        Class_005f04b8* engine = self->Engine0c;
        if (engine->textureFlags_1f9c[0] < 0 || engine->stageTexture_1f7c[0] != texture) {
            engine->stageTexture_1f7c[0] = texture;
            engine->textureFlags_1f9c[0] = 1;
            engine->texturesDirty_1fa4 = 1;
        }
    }

    RenderState_0048fce0(self, 0x8d, 0);
    RenderState_0048fce0(self, 0x89, 0);
    RenderState_0048fce0(self, 0x1d, 1);
    RenderState_0048fce0(self, 0x16, 1);
    RenderState_0048fce0(self, 0x2f, 0);
    StageState_0048fce0(self, 0, 0xb, 0);
    RenderState_0048fce0(self, 0xf, 0);
    RenderState_0048fce0(self, 0x1b, 1);
    RenderState_0048fce0(self, 0x13, 1);
    RenderState_0048fce0(self, 0x14, 3);
    StageState_0048fce0(self, 0, 2, 2);
    StageState_0048fce0(self, 0, 1, 2);
    StageState_0048fce0(self, 0, 3, 0);
    StageState_0048fce0(self, 0, 5, 2);
    StageState_0048fce0(self, 0, 4, 2);
    StageState_0048fce0(self, 0, 6, 0);
    {
        Class_005f04b8* engine = self->Engine0c;
        if (engine->textureFlags_1f9c[1] < 0 || engine->stageTexture_1f7c[1] != 0) {
            engine->stageTexture_1f7c[1] = 0;
            engine->textureFlags_1f9c[1] = 1;
            engine->texturesDirty_1fa4 = 1;
        }
    }
    StageState_0048fce0(self, 1, 0xb, 1);
    StageState_0048fce0(self, 1, 1, 1);
    StageState_0048fce0(self, 1, 4, 1);
    self->Engine0c->field_24a0 = 0;

    {
        const uint32_t vertices = self->VertexCount15c4;
        Class_005f04b8* engine = self->Engine0c;
        const uint32_t primitives = vertices / 3;
        gp4::Regs r = {};
        r.eax = vertices * 0xaaaaaaabu;
        r.edx = static_cast<uint32_t>((static_cast<uint64_t>(vertices) * 0xaaaaaaabu) >> 32);
        r.ecx = reinterpret_cast<uint32_t>(engine);
        gp4::call_regs(0x0044d440, r);
        engine->device_008->DrawPrimitive(4, 0, primitives);
    }

    RenderState_0048fce0(self, 0x89, 0);
    RenderState_0048fce0(self, 0x1b, 0);
    RenderState_0048fce0(self, 0x1d, 0);
}
GP4_IMPL(0x0048fce0, FUN_0048fce0,
    "thiscall(ptr[0x15d8]:{0xc:ptr[0x2500]:{*bytes, 4:ptr[0x40]:{0x24:ptr[0x200]:{0x38*4/0x4c:u32{=0,0x40,0x80}}}, 8:ptr[16]:com=IDirect3DDevice8, 0x434*256/1:i8[-1..1], 0x574*256/1:u8{0xff,0xff,0,1,2}, 0xe74:u8[0..40], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31],0x1278*256/1:i8[-1..1], 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f78:u8[0..40], 0x1f7c*8/4:u32{=0,0x40,0x80}, 0x1f9c*8/1:i8[-1..1], 0x1fa4:u8{=0,1}, 0x1fa8:u32{=0xa4c8f0}, 0x1fac:i8[-1..1], 0x1fb0*4/4:u32{=0,0x40,0x80}, 0x1fc0:u32{=0,0x1c}}, 0x4a0:u32{=0xffffffff,0,1,2}, 0x15c0:u32{=0,0x40,0x80}, 0x15c4:u32[0..3000], 0x15cc:i32{=-1,0,1,2}}, i32) -> void")

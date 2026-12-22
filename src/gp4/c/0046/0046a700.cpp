#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Shader_0046a700 {
    uint8_t Unknown00[0x5c];
    uint32_t PassCount5c;
    uint8_t Unknown60;
    uint8_t UseSharedMaterial61;
    uint8_t Flag62;
    uint8_t Unknown63[5];
    uint32_t Color68;
};
struct Batch_0046a700 {
    uint32_t TextureIndex00;
    uint8_t Unknown04[0x1c];
    uint32_t MaterialIndex20;
    uint32_t ObjectIndex24;
    uint8_t Unknown28[4];
    uint32_t FirstFace2c;
    uint32_t FaceCount30;
    uint32_t FirstVertex34;
    uint32_t VertexCount38;
    uint8_t Unknown3c[4];
};
struct ObjectState_0046a700 {
    uint32_t Flags00;
    uint8_t Unknown04[0xc];
    float Alpha10;
};
struct Object_0046a700 {
    uint8_t Unknown00[8];
    ObjectState_0046a700** States08;
    uint32_t State0c;
    uint8_t Unknown10[0x24];
};
struct Frame_0046a700 {
    uint8_t Unknown00[0x1b0];
    uint32_t ObjectCount1b0;
    Object_0046a700* Objects1b4;
    uint8_t Unknown1b8[0x4c];
    int32_t* MaterialMap204;
    uint8_t Unknown208[4];
    int32_t* TextureMap20c;
    uint8_t Unknown210[0x2c];
    uint8_t Lit23c;
};
struct Texture_0046a700 {
    uint8_t Unknown00[0x20];
    uint8_t Blend20;
    uint8_t AlphaRef21;
    uint8_t Clamp22;
    uint8_t Unknown23[0x15];
    uint32_t Handle38;
    uint8_t Unknown3c[0x10];
};
struct Tables_0046a700 {
    uint8_t Unknown00[0x24];
    Texture_0046a700* Textures24;
    uint8_t* Materials28;
};
struct Engine_0046a700 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device08;
    uint8_t Unknown0c[0x528];
    uint32_t Light0Enabled534;
    uint8_t Unknown538[0x1a44];
    uint32_t Texture1f7c;
    uint32_t Dirty1f80;
    uint8_t Unknown1f84[0x18];
    uint8_t TextureDirty1f9c;
    int8_t Flag1f9d;
    uint8_t Unknown1f9e[6];
    uint8_t AnyDirty1fa4;
    uint8_t Unknown1fa5[3];
    const void* Material1fa8;
    uint8_t MaterialDirty1fac;
    uint8_t Unknown1fad[0x4f3];
    Shader_0046a700* Shader24a0;
};
#pragma pack(pop)

#define g_Frame GP4_GLOBAL(Frame_0046a700*, 0x009fb448)
#define g_Engine GP4_GLOBAL(Engine_0046a700*, 0x009fb3e4)
#define g_Tables GP4_GLOBAL(Tables_0046a700*, 0x009fb348)
#define g_Batch GP4_GLOBAL(Batch_0046a700*, 0x009fb3ec)
#define g_Lit GP4_GLOBAL(uint8_t, 0x00a035fc)
#define g_Material GP4_GLOBAL(uint8_t*, 0x00a03600)

static __forceinline void RenderState(uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d290, int>(g_Engine, state, value);
}
static __forceinline void StageState(uint32_t stage, uint32_t state, uint32_t value) {
    gp4::thiscall_<0x0044d310, int>(g_Engine, stage, state, value);
}
static __forceinline uint8_t* MaterialAt(int32_t index) {
    if (index == -1) return 0;
    return g_Tables->Materials28 + 4 + index * 0x54;
}

// Sets up the render and texture stage states for a run of batches and draws them with one
// DrawIndexedPrimitive call.
// FUNCTION: GP4 0x0046a700
void __fastcall FUN_0046a700(Shader_0046a700* self, void* /*edx*/, Batch_0046a700* batches,
                             uint32_t count, uint32_t pass) {
    if ((pass & 0xff) >= self->PassCount5c) return;

    Frame_0046a700* frame = g_Frame;
    g_Batch = batches;
    float alpha = 1.0f;
    g_Lit = frame->Lit23c;
    uint32_t objectIndex = batches->ObjectIndex24;
    Object_0046a700* object = &frame->Objects1b4[objectIndex];
    uint32_t fading = (*object->States08)[object->State0c].Flags00 & 0x40;
    if (fading != 0) {
        Object_0046a700* checked = objectIndex < frame->ObjectCount1b0 ? object : 0;
        alpha = (*checked->States08)[checked->State0c].Alpha10;
        if (alpha <= GP4_GLOBAL(float, 0x005f0420)) return;
    }

    int32_t* materialMap = frame->MaterialMap204;
    int32_t* textureMap = frame->TextureMap20c;
    Shader_0046a700* previous = g_Engine->Shader24a0;
    g_Engine->Shader24a0 = self;
    if (previous != self) {
        RenderState(0x93, 0);
        RenderState(0x92, 0);
        RenderState(0x94, 0);
        StageState(0, 0xb, 0);
        StageState(0, 0x18, 0);
        StageState(1, 0xb, 1);
        StageState(1, 0x18, 0);
        StageState(1, 1, 1);
        StageState(1, 4, 1);
        Engine_0046a700* engine = g_Engine;
        if (engine->Flag1f9d < 0 || engine->Dirty1f80 != 0) {
            engine->Dirty1f80 = 0;
            engine->Flag1f9d = 1;
            engine->AnyDirty1fa4 = 1;
        }
        RenderState(0x13, 5);
        RenderState(0x14, 6);
        RenderState(0x2f, 0);
        RenderState(0x17, 4);
        StageState(0, 2, 2);
        StageState(0, 5, 2);
    }

    if (self->Flag62) {
        RenderState(0x30, 1);
        RenderState(0x1c, 1);
    } else {
        RenderState(0x30, 0);
        RenderState(0x1c, 0);
    }

    if (g_Lit) {
        RenderState(0x89, 0);
        Engine_0046a700* engine = g_Engine;
        if (engine->Device08->LightEnable(0, 0) >= 0) engine->Light0Enabled534 = 0;
        RenderState(0x8d, 1);
        RenderState(0x91, 1);
    } else {
        RenderState(0x89, 1);
        Engine_0046a700* engine = g_Engine;
        if (engine->Device08->LightEnable(0, 1) >= 0) engine->Light0Enabled534 = 1;
        RenderState(0x8d, 0);
        RenderState(0x91, 0);
    }

    int32_t materialIndex = materialMap[batches->MaterialIndex20];
    if (self->UseSharedMaterial61) {
        uint8_t* material = MaterialAt(materialIndex);
        g_Material = material;
        Engine_0046a700* engine = g_Engine;
        if ((engine->MaterialDirty1fac & 0x80) || engine->Material1fa8 != material) {
            engine->Material1fa8 = material;
            engine->MaterialDirty1fac = 1;
        }
    } else {
        const uint32_t* source = (const uint32_t*)MaterialAt(materialIndex);
        Engine_0046a700* engine = g_Engine;
        uint32_t* copy = GP4_ARRAY(uint32_t, 0x00a035b8);
        for (int i = 0; i < 0x11; i++) copy[i] = source[i];
        GP4_GLOBAL(uint32_t, 0x00a035f4) = 0;
        GP4_GLOBAL(uint32_t, 0x00a035f0) = 0;
        GP4_GLOBAL(uint32_t, 0x00a035ec) = 0;
        GP4_GLOBAL(uint32_t, 0x00a035e8) = 0;
        engine->Material1fa8 = copy;
        engine->MaterialDirty1fac = 1;
        g_Material = (uint8_t*)copy;
    }

    int32_t textureIndex = textureMap[batches->TextureIndex00];
    uint32_t texture = textureIndex == -1 ? 0 : g_Tables->Textures24[textureIndex].Handle38;
    {
        Engine_0046a700* engine = g_Engine;
        if ((engine->TextureDirty1f9c & 0x80) || engine->Texture1f7c != texture) {
            engine->Texture1f7c = texture;
            engine->TextureDirty1f9c = 1;
            engine->AnyDirty1fa4 = 1;
        }
    }

    if ((textureIndex != -1 && g_Tables->Textures24[textureIndex].Clamp22 != 0) ||
        (materialIndex != -1 && g_Tables->Materials28[materialIndex * 0x54 + 0x48] != 0)) {
        StageState(0, 0xd, 3);
        StageState(0, 0xe, 3);
    } else {
        StageState(0, 0xd, 1);
        StageState(0, 0xe, 1);
    }

    if (materialIndex != -1 && g_Tables->Materials28[materialIndex * 0x54 + 0x50] != 0) {
        RenderState(0x16, 1);
    } else {
        gp4::thiscall_<0x0044cb50, int>(g_Engine);
    }

    uint32_t color;
    const uint8_t* material = g_Material;
    if (*(const float*)(material + 0x30) == GP4_GLOBAL(float, 0x005f0420) &&
        *(const uint32_t*)(material + 0x34) == 0x3f800000 &&
        *(const float*)(material + 0x38) == GP4_GLOBAL(float, 0x005f0420)) {
        uint32_t packed = self->Color68;
        if (packed != 0) {
            uint32_t b = packed & 0xff;
            uint32_t g = ((const uint8_t*)&self->Color68)[1];
            uint32_t r = ((const uint8_t*)&self->Color68)[2];
            uint32_t a = ((const uint8_t*)&self->Color68)[3];
            color = ((a * 255 >> 8) << 24) | ((r * 255 >> 8) << 16) | ((g * 255 >> 8) << 8) |
                    (b * 255 >> 8);
        } else {
            color = 0xffffffff;
        }
    } else {
        color = self->Color68;
    }

    if (fading != 0 && GP4_GLOBAL(uint32_t, 0x009fa97c) != 0) {
        gp4::Regs c = {};
        c.st_in = 1;
        gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(alpha) *
                                      gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0448)));
        gp4::call_regs(0x005daabc, c);
        uint32_t level = c.eax << 24;
        if (color != 0) {
            color = (color & 0xffffff) | level;
            RenderState(0x3c, color);
            StageState(0, 3, 3);
        } else {
            RenderState(0x3c, level);
            StageState(0, 3, 1);
        }
        uint32_t op = (*(const float*)(g_Material + 0x30) > GP4_GLOBAL(double, 0x005f05c0) &&
                       self->UseSharedMaterial61) ? 2 : 4;
        StageState(0, 1, op);
        StageState(0, 6, 3);
        StageState(0, 4, 4);
        RenderState(0xf, 1);
        RenderState(0x1b, 1);
        RenderState(0x18, 1);
    } else {
        if (color != 0) {
            RenderState(0x3c, color);
            StageState(0, 3, 3);
        } else {
            StageState(0, 3, 1);
        }
        uint32_t op = (*(const float*)(g_Material + 0x30) > GP4_GLOBAL(double, 0x005f05c0) &&
                       self->UseSharedMaterial61) ? 2 : 4;
        StageState(0, 1, op);
        StageState(0, 6, 1);
        StageState(0, 4, 2);
        if (textureIndex != -1 && g_Tables->Textures24[textureIndex].Blend20 != 0) {
            RenderState(0xf, 1);
            RenderState(0x1b, 1);
            RenderState(0x18, 1);
        } else {
            uint8_t alphaRef = textureIndex == -1 ? 0 : g_Tables->Textures24[textureIndex].AlphaRef21;
            RenderState(0xf, alphaRef);
            RenderState(0x1b, 0);
            RenderState(0x18, 0x80);
        }
    }

    if (count != 0) {
        uint32_t faces = 0;
        uint32_t first = 0xffffffff;
        uint32_t end = 0;
        Batch_0046a700* batch = g_Batch;
        uint32_t firstFace = batch->FirstFace2c;
        uint32_t left = count;
        do {
            faces += batch->FaceCount30;
            uint32_t vertex = batch->FirstVertex34;
            if (vertex < first) first = vertex;
            if (vertex + batch->VertexCount38 > end) end = vertex + batch->VertexCount38;
            g_Batch = ++batch;
        } while (--left != 0);
        Engine_0046a700* engine = g_Engine;
        gp4::thiscall_<0x0044d440, int>(engine);
        engine->Device08->DrawIndexedPrimitive(4, first, end - first,
                                               firstFace * 3, faces);
    }
}
GP4_IMPL(0x0046a700, FUN_0046a700, "thiscall(u32{=0x00a40000}, ptr[0x100]:{*bytes, 0*4/0x40:u32{=0,1,2}, 0x20*4/0x40:u32{=0,1,2}, 0x24*4/0x40:u32{=0,1}}, u32{=0,1,2,3}, u32{=0,1,2,0x101}) -> void; gfields={0x00a4005c:u32{=1,2,3}, 0x00a40061:u8{0,1}, 0x00a40062:u8{0,1}, 0x00a40068:u32{0,0x80402010,0xff03fe01}, 0x009fa97c:u32{=0,1}, 0x009fb448:ptr[0x240]:{*bytes, 0x1b0:u32{=2}, 0x1b4:ptr[0x70]:{*bytes, 8*2/0x34:ptr[8]:{0:ptr[0x40]:{*bytes, 0*3/0x14:u32{=0,0x40,0x41,1}, 0x10*3/0x14:f32{=0.0,-1.0,0.25,0.5,1.0}}}, 0xc*2/0x34:u32{=0,1,2}}, 0x204:ptr[0x10]:u32{=0,1,2}, 0x20c:ptr[0x10]:u32{=0,1,2,0xffffffff}, 0x23c:u8{0,1}}, 0x009fb348:ptr[0x30]:{0x24:ptr[0x100]:{*bytes, 0x20*3/0x4c:u8{0,1}, 0x22*3/0x4c:u8{0,1}, 0x38*3/0x4c:u32{=0,0x1234}}, 0x28:u32{=0x00a41000}}, 0x00a41000*63:u32, 0x00a41034*3/0x54:f32{=0.0,1.0,0.5}, 0x00a41038*3/0x54:f32{=1.0,1.0,0.0}, 0x00a4103c*3/0x54:f32{=0.0,0.0,1.0}, 0x00a41048*3/0x54:u8{0,1}, 0x00a41050*3/0x54:u8{0,1}, 0x009fb3e4:ptr[0x2600]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x1f9c*8/1:u8[0..3], 0x1fa4:u8[0..1], 0x1fac:u8{0,1,0x80}, 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f7c:u32{=0,0x1234}, 0x1f80:u32{=0,1}, 0x1f9c:u8{0,1,0x80}, 0x1f9d:u8{0,1,0x80}, 0x1fa8:u32{=0x00a41004,0x00a41058,0x00a410ac}, 0x24a0:u32{=0,0x00a40000}}}")

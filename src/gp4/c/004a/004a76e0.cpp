#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>
#include <gp4/types/Class_005f0504.h>

#pragma pack(push, 1)
struct Unknown_004a76e0_Owner {
    uint32_t Unknown00;
    Class_005f04b8* Engine;
};
struct Unknown_004a76e0 {
    Unknown_004a76e0_Owner* Owner;
    uint32_t Unknown04;
    float Fade08;
    uint32_t Unknown0c;
    float X10;
    float Y14;
    float Z18;
    uint8_t Unknown1c[0x1c];
    float Angle38;
    float Angle3c;
    uint32_t Unknown40;
    IDirect3DVertexBuffer8* VertexBuffer44;
    IDirect3DIndexBuffer8* IndexBuffer48;
    uint32_t VertexCount4c;
    uint32_t PrimitiveCount50;
    int32_t TextureIndex54;
};
#pragma pack(pop)

static void QueueState_004a76e0(Class_005f04b8* engine, int32_t state, int32_t value) {
    gp4::thiscall_<0x0044d290, int>(engine, state, value);
}

static void QueueStage_004a76e0(Class_005f04b8* engine, int32_t stage, int32_t type, int32_t value) {
    gp4::thiscall_<0x0044d310, int>(engine, stage, type, value);
}

static __declspec(noinline) uint32_t FadeLevel_004a76e0(const Unknown_004a76e0* item) {
    gp4::Regs regs{};
    regs.st_in = 1;
    gp4::x87::set_in_st(regs, 0, gp4::x87::ext_f32(item->Fade08) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0448)));
    gp4::call_regs(0x005daabc, regs);
    return regs.eax;
}

// FUNCTION: GP4 0x004a76e0
void __cdecl FUN_004a76e0(int32_t unused, Unknown_004a76e0* item) {
    Class_005f04b8* engine = item->Owner->Engine;
    D3DMATRIX* world = reinterpret_cast<D3DMATRIX*>(engine->pad_1fd8 + 0x40);
    D3DMATRIX saved = *world;

    D3DMATRIX translation;
    D3DMATRIX rotationA;
    D3DMATRIX rotationB;
    D3DMATRIX result;
    gp4::stdcall_<0x0055cd4b, int>(&translation, item->X10, item->Y14, item->Z18);
    gp4::stdcall_<0x0055ce65, int>(&rotationA, item->Angle38);
    gp4::stdcall_<0x0055cdc9, int>(&rotationB, item->Angle3c);
    gp4::stdcall_<0x0055c3ee, int>(&result, &rotationB, &rotationA);
    gp4::stdcall_<0x0055c3ee, int>(&result, &result, &translation);

    *world = result;
    engine->device_008->SetTransform(0x100, &result);

    IDirect3DBaseTexture8* texture;
    if (item->TextureIndex54 == -1) {
        texture = 0;
    } else {
        const uint8_t* pool = static_cast<const uint8_t*>(engine->handles_004->pool_024);
        texture = *reinterpret_cast<IDirect3DBaseTexture8* const*>(pool + item->TextureIndex54 * 0x4c + 0x38);
    }
    if (engine->textureFlags_1f9c[0] < 0 || engine->stageTexture_1f7c[0] != texture) {
        engine->stageTexture_1f7c[0] = texture;
        engine->textureFlags_1f9c[0] = 1;
        engine->texturesDirty_1fa4 = 1;
    }

    D3DMATERIAL8& material = GP4_GLOBAL(D3DMATERIAL8, 0x00a5d9f0);
    material.Ambient.a = 1.0f;
    material.Ambient.b = 1.0f;
    material.Ambient.g = 1.0f;
    material.Ambient.r = 1.0f;
    material.Emissive.a = 1.0f;
    material.Emissive.b = 1.0f;
    material.Emissive.g = 1.0f;
    material.Emissive.r = 1.0f;
    material.Specular.a = 1.0f;
    material.Specular.b = 1.0f;
    material.Specular.g = 1.0f;
    material.Specular.r = 1.0f;
    material.Power = 0.0f;
    if (engine->materialDirty_1fac < 0 || engine->material_1fa8 != &material) {
        engine->material_1fa8 = &material;
        engine->materialDirty_1fac = 1;
    }

    QueueState_004a76e0(engine, 0x8d, 1);
    QueueState_004a76e0(engine, 0x91, 1);
    QueueState_004a76e0(engine, 0x93, 0);
    QueueState_004a76e0(engine, 0x92, 0);
    QueueState_004a76e0(engine, 0x94, 0);
    QueueState_004a76e0(engine, 0x18, 1);
    QueueState_004a76e0(engine, 0x0f, 1);
    QueueState_004a76e0(engine, 0x19, 7);
    QueueState_004a76e0(engine, 0x1b, 1);
    QueueState_004a76e0(engine, 0x16, 1);
    QueueState_004a76e0(engine, 0x2f, 0);
    QueueState_004a76e0(engine, 0x1d, 0);
    QueueStage_004a76e0(engine, 0, 0x0b, 0);
    QueueStage_004a76e0(engine, 0, 2, 2);
    QueueStage_004a76e0(engine, 0, 1, 4);
    QueueStage_004a76e0(engine, 0, 3, 0);
    QueueStage_004a76e0(engine, 0, 5, 2);
    QueueStage_004a76e0(engine, 0, 4, 4);
    QueueStage_004a76e0(engine, 0, 6, 0);
    QueueStage_004a76e0(engine, 0, 0x0b, 0);

    if (item->Fade08 < GP4_GLOBAL(float, 0x005f0428)) {
        const uint32_t level = FadeLevel_004a76e0(item);
        QueueState_004a76e0(engine, 0x3c, (((((level << 8) | level) << 8) | level) << 8) | level);
        QueueStage_004a76e0(engine, 1, 5, 1);
        QueueStage_004a76e0(engine, 1, 4, 4);
        QueueStage_004a76e0(engine, 1, 6, 3);
        QueueStage_004a76e0(engine, 1, 2, 1);
        QueueStage_004a76e0(engine, 1, 1, 2);
        QueueStage_004a76e0(engine, 1, 3, 3);
        QueueStage_004a76e0(engine, 2, 1, 1);
        QueueStage_004a76e0(engine, 2, 4, 1);
        if (engine->textureFlags_1f9c[2] < 0 || engine->stageTexture_1f7c[2] != 0) {
            engine->stageTexture_1f7c[2] = 0;
            engine->textureFlags_1f9c[2] = 1;
            engine->texturesDirty_1fa4 = 1;
        }
    } else {
        QueueStage_004a76e0(engine, 1, 1, 1);
        QueueStage_004a76e0(engine, 1, 4, 1);
        if (engine->textureFlags_1f9c[1] < 0 || engine->stageTexture_1f7c[1] != 0) {
            engine->stageTexture_1f7c[1] = 0;
            engine->textureFlags_1f9c[1] = 1;
            engine->texturesDirty_1fa4 = 1;
        }
    }

    QueueState_004a76e0(engine, 0x13, 5);
    QueueState_004a76e0(engine, 0x14, 6);
    gp4::thiscall_<0x0044d440, int>(engine);

    IDirect3DVertexBuffer8* vertexBuffer = item->VertexBuffer44;
    if (reinterpret_cast<uint32_t>(vertexBuffer) != engine->field_1fb0[0] || engine->field_1fc0[0] != 0x18) {
        engine->field_1fb0[0] = reinterpret_cast<uint32_t>(vertexBuffer);
        engine->field_1fc0[0] = 0x18;
        engine->device_008->SetStreamSource(0, vertexBuffer, 0x18);
    }
    IDirect3DIndexBuffer8* indexBuffer = item->IndexBuffer48;
    if (engine->field_1fd0 != reinterpret_cast<uint32_t>(indexBuffer) || engine->field_1fd4 != 0) {
        engine->field_1fd0 = reinterpret_cast<uint32_t>(indexBuffer);
        engine->field_1fd4 = 0;
        engine->device_008->SetIndices(indexBuffer, 0);
    }
    engine->device_008->SetVertexShader(0x142);
    engine->device_008->SetPixelShader(0);

    const uint32_t primitiveCount = item->PrimitiveCount50;
    const uint32_t vertexCount = item->VertexCount4c;
    gp4::thiscall_<0x0044d440, int>(engine);
    engine->device_008->DrawIndexedPrimitive(4, 0, vertexCount, 0, primitiveCount);

    *world = saved;
    engine->device_008->SetTransform(0x100, &saved);
}
GP4_IMPL(0x004a76e0, FUN_004a76e0,
         "cdecl(i32, ptr[0x58]:{0x00:ptr[8]:{4:ptr[0x24a4]:{0x04:ptr[0x28]:{0x24:ptr[0x100]:{0x38*3/0x4c:u32{=0,0x1000,0x2000}}}, 0x08:ptr[16]:com=IDirect3DDevice8, 0x34*0x100/4:i32{=0,1,2}, 0x434*0x140/1:u8{0,0x80}, 0x574*0x100/1:u8{=0xff}, 0xe74:u8{=0}, 0xe78*0x100/4:i32{=0,1,2,3,4}, 0x1278*0x100/1:u8{0,0x80}, 0x1378*0x100/4:u32{=0xffffffff}, 0x1f78:u8{=0}, 0x1f7c*8/4:u32{=0,0x1000,0x2000}, 0x1f9c*8/1:u8{0,1,0x80,0xff}, 0x1fa4:u8{0,1}, 0x1fa8:u32{=0x00a5d9f0,0}, 0x1fac:u8{0,1,0x80,0xff}, 0x1fb0:u32{=0,0x3000}, 0x1fc0:i32{=0x18,0}, 0x1fd0:u32{=0,0x4000}, 0x1fd4:u32{=0,1}, 0x2018*16/4:f32{=0.0,1.0,-2.5}}}, 0x08:f32{=0.0,0.25,0.5,0.9,1.0,2.0}, 0x10:f32{=0.0,1.0,-3.5}, 0x14:f32{=0.0,2.0,7.25}, 0x18:f32{=0.0,-1.0,100.0}, 0x38:f32{=0.0,0.5,3.0}, 0x3c:f32{=0.0,-0.5,1.5}, 0x44:u32{=0,0x3000}, 0x48:u32{=0,0x4000}, 0x4c:u32[0..100], 0x50:u32[0..100], 0x54:i32{=-1,0,1,2}}) -> void")

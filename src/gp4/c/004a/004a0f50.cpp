#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Scene_4a0f50 {
    uint8_t Unknown00[0x24];
    uint8_t* materials;              // stride 0x4c, texture at +0x38
};
struct Engine_4a0f50 {
    uint8_t Unknown00[4];
    Scene_4a0f50* scene;
    IDirect3DDevice8* device;
    uint8_t Unknown0c[0x1f7c - 0x0c];
    uint32_t texture[3];             // 0x1f7c, state cache per stage
    uint8_t Unknown1f88[0x1f9c - 0x1f88];
    int8_t textureDirty[3];          // 0x1f9c
    uint8_t Unknown1f9f[0x1fa4 - 0x1f9f];
    uint8_t anyTextureDirty;         // 0x1fa4
    uint8_t Unknown1fa5[3];
    float* material;                 // 0x1fa8
    int8_t materialDirty;            // 0x1fac
    uint8_t Unknown1fad[3];
    IDirect3DVertexBuffer8* stream;  // 0x1fb0
    uint8_t Unknown1fb4[0x1fc0 - 0x1fb4];
    uint32_t streamStride;           // 0x1fc0
    uint8_t Unknown1fc4[0x24a0 - 0x1fc4];
    uint32_t dword24a0;
};
struct Object_4a0f50 {
    uint8_t Unknown00[4];
    Engine_4a0f50* engine;
    uint8_t Unknown08[0x1c - 0x08];
    int reflectionMaterialIndex;     // 0x1c, used when there is no reflected texture
    int materialIndex[4];            // 0x20
    uint8_t Unknown30[0x1f4 - 0x30];
    int firstTriangle[4];            // 0x1f4
    int triangleCount[4];            // 0x204
};
#pragma pack(pop)

#define DAT_009fa978 GP4_GLOBAL(int32_t, 0x009fa978)
#define DAT_00a5659c GP4_GLOBAL(int32_t, 0x00a5659c)
#define DAT_00a56534 GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a56534)
#define g_reflectedScene GP4_GLOBAL(void*, 0x00a519e8)
#define DAT_00a564f0 GP4_ARRAY(float, 0x00a564f0)
#define DAT_00a56550 GP4_ARRAY(float, 0x00a56550)

static __forceinline void renderState(Object_4a0f50* self, int state, int value)
{
    gp4::thiscall_<0x0044d290, int>(self->engine, state, value);
}

static __forceinline void stageState(Object_4a0f50* self, int stage, int type, int value)
{
    gp4::thiscall_<0x0044d310, void>(self->engine, stage, type, value);
}

static __forceinline void setTexture(Engine_4a0f50* engine, int stage, uint32_t texture)
{
    if (engine->textureDirty[stage] < 0 || engine->texture[stage] != texture) {
        engine->texture[stage] = texture;
        engine->textureDirty[stage] = 1;
        engine->anyTextureDirty = 1;
    }
}

static __forceinline uint32_t materialTexture(Scene_4a0f50* scene, int index)
{
    if (index == -1)
        return 0;
    return *(uint32_t*)(scene->materials + index * 0x4c + 0x38);
}

static __forceinline void bindStream(Object_4a0f50* self)
{
    self->engine->device->SetVertexShader(0x2c4);
    Engine_4a0f50* engine = self->engine;
    IDirect3DVertexBuffer8* buffer = DAT_00a56534;
    if (buffer != engine->stream || engine->streamStride != 0x28) {
        engine->stream = buffer;
        engine->streamStride = 0x28;
        engine->device->SetStreamSource(0, buffer, 0x28);
    }
    self->engine->device->SetPixelShader(0);
}

static __forceinline void setWhiteMaterial(Object_4a0f50* self, float* material)
{
    for (int i = 0; i < 8; i++)
        material[i] = 1.0f;
    for (int i = 8; i < 17; i++)
        material[i] = 0.0f;
    Engine_4a0f50* engine = self->engine;
    if (engine->materialDirty < 0 || engine->material != material) {
        engine->material = material;
        engine->materialDirty = 1;
    }
}

static __forceinline void baseStates(Object_4a0f50* self, int lighting)
{
    renderState(self, 0x89, 0);
    self->engine->device->SetRenderState(0x89, 0);
    renderState(self, 0x8d, lighting);
    renderState(self, 0x91, 1);
    renderState(self, 0x93, 0);
    renderState(self, 0x92, 2);
    renderState(self, 0x94, 0);
    renderState(self, 0x1d, lighting);
    renderState(self, 0x1c, 0);
    renderState(self, 0x16, 1);
    renderState(self, 0x2f, 0);
    stageState(self, 0, 0xb, 0);
    stageState(self, 0, 2, 2);
    stageState(self, 0, 1, 4);
    stageState(self, 0, 3, 0);
    stageState(self, 0, 5, 2);
    stageState(self, 0, 4, 4);
    stageState(self, 0, 6, 0);
}

static __forceinline void setIdentityTransform(Object_4a0f50* self)
{
    D3DMATRIX identity = { { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f },
                             { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } } };
    self->engine->device->SetTransform(0x11, &identity);
}

static __forceinline void blendStates(Object_4a0f50* self)
{
    renderState(self, 0xf, 1);
    renderState(self, 0x1b, 1);
    renderState(self, 0x19, 7);
    renderState(self, 0x18, 1);
    renderState(self, 0x13, 5);
    renderState(self, 0x14, 6);
    self->engine->dword24a0 = 0;
    gp4::thiscall_<0x0044d440, void>(self->engine);
}

static __forceinline void drawBatches(Object_4a0f50* self, Scene_4a0f50* scene, int stage)
{
    for (int i = 0; i < 4; i++) {
        if (self->triangleCount[i] != 0) {
            uint32_t texture = materialTexture(scene, self->materialIndex[i]);
            setTexture(self->engine, stage, texture);
            int count = self->triangleCount[i];
            int first = self->firstTriangle[i] * 3;
            Engine_4a0f50* engine = self->engine;
            gp4::thiscall_<0x0044d440, void>(engine);
            engine->device->DrawPrimitive(4, first, count);
        }
    }
}

// FUNCTION: GP4 0x004a0f50
void __fastcall FUN_004a0f50(Object_4a0f50* self)
{
    gp4::thiscall_<0x0049fe40, int>(self);
    if (DAT_009fa978 == 1) {
        if (DAT_00a5659c != 0) {
            Scene_4a0f50* scene = self->engine->scene;
            renderState(self, 7, 0);
            bindStream(self);
            uint32_t texture = 0;
            void* reflected = g_reflectedScene;
            if (reflected != 0)
                texture = gp4::thiscall_<0x004b06c0, uint32_t>(reflected, 0);
            if (texture == 0)
                texture = materialTexture(scene, self->reflectionMaterialIndex);
            setTexture(self->engine, 0, texture);
            setWhiteMaterial(self, DAT_00a56550);
            baseStates(self, 1);
            setIdentityTransform(self);
            stageState(self, 0, 0x18, 0);
            stageState(self, 0, 0xd, 1);
            stageState(self, 0, 0xe, 1);
            stageState(self, 1, 0xb, 1);
            stageState(self, 1, 2, 2);
            stageState(self, 1, 1, 7);
            stageState(self, 1, 3, 1);
            stageState(self, 1, 5, 2);
            stageState(self, 1, 4, 4);
            stageState(self, 1, 6, 1);
            stageState(self, 1, 0x18, 0);
            stageState(self, 1, 0xd, 1);
            stageState(self, 1, 0xe, 1);
            setTexture(self->engine, 2, 0);
            stageState(self, 2, 1, 1);
            stageState(self, 2, 4, 1);
            blendStates(self);
            drawBatches(self, scene, 1);
            renderState(self, 7, 1);
        }
    } else {
        uint32_t viewport[6];
        gp4::thiscall_<0x0044cb00, int>(self->engine, viewport);
        if (DAT_00a5659c != 0) {
            Scene_4a0f50* scene = self->engine->scene;
            renderState(self, 7, 0);
            bindStream(self);
            setTexture(self->engine, 0, materialTexture(scene, self->materialIndex[3]));
            setWhiteMaterial(self, DAT_00a564f0);
            baseStates(self, 0);
            setIdentityTransform(self);
            setTexture(self->engine, 1, 0);
            stageState(self, 1, 1, 1);
            stageState(self, 1, 4, 1);
            setTexture(self->engine, 2, 0);
            stageState(self, 2, 1, 1);
            stageState(self, 2, 4, 1);
            blendStates(self);
            drawBatches(self, scene, 0);
            renderState(self, 7, 1);
        }
    }
}
GP4_IMPL(0x004a0f50, FUN_004a0f50, "thiscall(u32{=0x00a57000}) -> void; globals=fuzz:i32; gfields={0x009fa978:u32{=0,1}, 0x00a5659c:u32{=0,1,1,1}, 0x00a519e8:nptr[0x68]:{0x10:u32,0x34:u32,0x64:u32{0,1,2,3,4}}, 0x00a56534:u32{=0x1000,0x2000}, 0x00a56598:u32{=0x00a57000}, 0x00a57010:u8{=0}, 0x00a5701c:u32{=0xffffffff,0,1,2}, 0x00a57020*4/4:u32{=0xffffffff,0,1,2}, 0x00a571f4*4/4:u32{0,1,2,3}, 0x00a57204*4/4:u32{=0,1,2}, 0x00a57004:ptr[0x2500]:{*bytes, 4:ptr[0x40]:{0x24:ptr[0x140]:bytes}, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1778*256/8:u32{=0,1}, 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x574*256/1:u8{0xff,0xff,0,1,2},0x1f9c*8/1:u8{0,1,0xff}, 0x1fa4:u8[0..1], 0x1fac:u8{0,1,0xff}, 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f7c*3/4:u32{=0,0x1000}, 0x1fa8:u32{=0x00a564f0,0x00a56550,0x00a56610}, 0x1fb0:u32{=0x1000,0x2000}, 0x1fc0:u32{=0x28,0x20}}}")
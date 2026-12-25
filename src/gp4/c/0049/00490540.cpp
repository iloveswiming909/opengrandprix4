#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#define quadOrder GP4_ARRAY(uint32_t, 0x00a4d6b8)
#define quadCount GP4_GLOBAL(uint32_t, 0x00a4dbe8)
#define stageCount GP4_GLOBAL(uint32_t, 0x00a4dbe0)
#define batchStages GP4_ARRAY(uint32_t, 0x00a4db40)
#define batchCount GP4_GLOBAL(uint32_t, 0x00a4dbdc)
#define quadFvf GP4_GLOBAL(uint32_t, 0x00a4db38)
#define DAT_009fa984 GP4_GLOBAL(uint32_t, 0x009fa984)

#pragma pack(push, 1)
struct MaterialEntry_00490540 {
    uint8_t Unknown00[0x38];
    uint32_t Texture38;
    uint8_t Unknown3c[0x4c - 0x3c];
};
struct MaterialSet_00490540 {
    uint8_t Unknown00[0x24];
    MaterialEntry_00490540* Entries24;
};
struct Engine_00490540 {
    uint8_t Unknown00[4];
    MaterialSet_00490540* Materials04;
    IDirect3DDevice8* Device08;
    uint8_t Unknown0c[0x559 - 0xc];
    uint8_t StageCount559;
    uint8_t Unknown55a[0x1f7c - 0x55a];
    uint32_t Texture1f7c[8];
    int8_t TextureSet1f9c[8];
    uint8_t TexturesDirty1fa4;
    uint8_t Unknown1fa5[0x1fb0 - 0x1fa5];
    uint32_t StreamBuffer1fb0;
    uint8_t Unknown1fb4[0x1fc0 - 0x1fb4];
    int32_t StreamStride1fc0;
    uint8_t Unknown1fc4[0x24a0 - 0x1fc4];
    uint32_t Unknown24a0;
};
struct QuadSlot_00490540 {
    uint32_t Material00;
    int32_t Viewport04;
    uint8_t Unknown08[0xc];
};
struct Self_00490540 {
    uint8_t Unknown00[0xc];
    Engine_00490540* Engine0c;
    uint8_t Unknown10[8];
    void* Viewports18;
    uint8_t Unknown1c[0x4a0 - 0x1c];
    int32_t CurrentViewport4a0;
    uint8_t Unknown4a4[8];
    int32_t State4ac;
    uint8_t Unknown4b0[0x4d4 - 0x4b0];
    uint32_t Buffer4d4;
    uint32_t Enabled4d8;
    uint8_t Unknown4dc[4];
    QuadSlot_00490540 Slots4e0[1];
};
#pragma pack(pop)

static inline void SetTexture_00490540(Engine_00490540* engine, uint32_t stage, uint32_t texture) {
    if (engine->TextureSet1f9c[stage] < 0 || engine->Texture1f7c[stage] != texture) {
        engine->Texture1f7c[stage] = texture;
        engine->TextureSet1f9c[stage] = 1;
        engine->TexturesDirty1fa4 = 1;
    }
}

static inline void Stage_00490540(Engine_00490540* engine, uint32_t stage, int type, uint32_t value) {
    gp4::thiscall_<0x0044d310, void>(engine, stage, type, value);
}

static inline void RenderState_00490540(Engine_00490540* engine, int state, int value) {
    gp4::thiscall_<0x0044d290, int>(engine, state, value);
}

// FUNCTION: GP4 0x00490540
void __fastcall FUN_00490540(Self_00490540* self)
{
    if (self->State4ac != 3 || self->Enabled4d8 == 0) {
        return;
    }
    gp4::thiscall_<0x0045e4b0, int>(self->Viewports18);

    for (uint32_t i = 0; i < quadCount; i++) {
        uint32_t slot = quadOrder[i];
        int material = gp4::thiscall_<0x0045e770, int>(self->Viewports18, self->Slots4e0[slot].Material00);
        int viewport = self->Slots4e0[slot].Viewport04;
        if (self->CurrentViewport4a0 != viewport) {
            if (self->CurrentViewport4a0 != -1) {
                gp4::thiscall_<0x0045e740, void>(self->Viewports18);
            }
            if (!gp4::thiscall_<0x0045e5e0, uint8_t>(self->Viewports18, viewport, 0, 1, -1, 0x3f800000, 0)) {
                self->CurrentViewport4a0 = -1;
                continue;
            }
            self->CurrentViewport4a0 = viewport;
            if (DAT_009fa984 == 0) {
                gp4::thiscall_<0x00493700, void>(self);
            }
        }
        if (self->CurrentViewport4a0 == -1) {
            continue;
        }
        for (uint32_t s = 0; s < stageCount; s++) {
            uint32_t texture = material == -1 ? 0 : self->Engine0c->Materials04->Entries24[material].Texture38;
            SetTexture_00490540(self->Engine0c, s, texture);
            Stage_00490540(self->Engine0c, s, 0xb, s);
            Stage_00490540(self->Engine0c, s, 0xd, 3);
            Stage_00490540(self->Engine0c, s, 0xe, 3);
            Stage_00490540(self->Engine0c, s, 0x19, 3);
            Stage_00490540(self->Engine0c, s, 0x18, 0);
            if (s == 0) {
                Stage_00490540(self->Engine0c, 0, 1, 2);
            } else {
                Stage_00490540(self->Engine0c, s, 1, 4);
            }
            Stage_00490540(self->Engine0c, s, 2, 2);
            Stage_00490540(self->Engine0c, s, 3, 1);
            Stage_00490540(self->Engine0c, s, 5, 2);
            Stage_00490540(self->Engine0c, s, 4, 2);
            Stage_00490540(self->Engine0c, s, 6, 0);
        }
        RenderState_00490540(self->Engine0c, 0x8d, 0);
        RenderState_00490540(self->Engine0c, 0x89, 0);
        RenderState_00490540(self->Engine0c, 0x1d, 0);
        RenderState_00490540(self->Engine0c, 0x1c, 0);
        RenderState_00490540(self->Engine0c, 0x16, 1);
        RenderState_00490540(self->Engine0c, 0x2f, 0);
        RenderState_00490540(self->Engine0c, 7, 0);
        RenderState_00490540(self->Engine0c, 0xf, 0);
        RenderState_00490540(self->Engine0c, 0x1b, 1);
        RenderState_00490540(self->Engine0c, 0x13, 1);
        RenderState_00490540(self->Engine0c, 0x14, 3);

        uint32_t stages = self->Engine0c->StageCount559;
        uint32_t startVertex = 0;
        int stride = gp4::stdcall_<0x00560b5a, int>((uint32_t)quadFvf);
        self->Engine0c->Device08->SetVertexShader(quadFvf);
        {
            Engine_00490540* engine = self->Engine0c;
            uint32_t buffer = self->Buffer4d4;
            if (buffer != engine->StreamBuffer1fb0 || stride != engine->StreamStride1fc0) {
                engine->StreamBuffer1fb0 = buffer;
                engine->StreamStride1fc0 = stride;
                engine->Device08->SetStreamSource(0, (IDirect3DVertexBuffer8*)buffer, stride);
            }
        }
        self->Engine0c->Device08->SetPixelShader(0);

        for (uint32_t b = 0; b < batchCount; b++) {
            for (uint32_t s = batchStages[b]; s < stages; s++) {
                SetTexture_00490540(self->Engine0c, s, 0);
                Stage_00490540(self->Engine0c, s, 1, 1);
                Stage_00490540(self->Engine0c, s, 4, 1);
            }
            Engine_00490540* engine = self->Engine0c;
            gp4::thiscall_<0x0044d440, void>(engine);
            engine->Device08->DrawPrimitive(4, startVertex, 2);
            startVertex += 6;
        }
        for (uint32_t s = 0; s < stageCount; s++) {
            SetTexture_00490540(self->Engine0c, s, 0);
            Stage_00490540(self->Engine0c, s, 1, 1);
            Stage_00490540(self->Engine0c, s, 4, 1);
        }
        self->Engine0c->Unknown24a0 = 0;
    }
    if (self->CurrentViewport4a0 != -1) {
        gp4::thiscall_<0x0045e740, void>(self->Viewports18);
        self->CurrentViewport4a0 = -1;
    }
    gp4::thiscall_<0x0045e4d0, void>(self->Viewports18);
}
GP4_IMPL(0x00490540, FUN_00490540, "thiscall(ptr[0x600]:{0xc:ptr[0x2500]:{*bytes, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 4:ptr[0x40]:{0x24:ptr[0x200]:bytes}, 8:ptr[16]:com=IDirect3DDevice8, 0x559:u8[0..4], 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x1f7c*8/4:u32{=0,1}, 0x1f9c*8/1:u8{0,1,0xff}, 0x1fa4:u8[0..1], 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8[0..1], 0x1fb0:u32{=0,1}, 0x1fc0:u32{=12,20,24}, 0x24b9:u8{=0}}, 0x18:ptr[0x100]:{4:ptr[0x2500]:{4:ptr[0x40]:{4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8}, 0x24:ptr[0x200]:{0x38*3/76:ptr[16]:com=IDirect3DTexture8}},8:ptr[16]:com=IDirect3DDevice8, 0x24b9:u8{=0}}, 0xc:ptr[0x100]+0x40:{0x34*4/28:u32{=0,1}, 0x30*4/28:u32{=0,0x4b}, 0x3c*3/28:u32{=0,1}, 0x90:u32{=0xffffffff}}, 0x14:ptr[0x100]+8:bytes, 0x18:u32{=0xffffffff},0x1c:i32[0..3], 0x20*4/4:u32{=8}, 0x40:i32{=-1,0,1}},0x4a0:i32{=-1,0,1}, 0x4ac:u32{3,3,3,3,2}, 0x4d4:u32{=0,1}, 0x4d8:u32{=0,1,1,1}, 0x4e0*4/20:u32{=0,1,2}, 0x4e4*4/20:i32{=-1,0,1}}) -> void; gfields={0x00a4d6b8*4/4:u32[0..3], 0x00a4dbe8:u32[0..3], 0x00a4dbe0:u32[0..3], 0x00a4db40*4/4:u32[0..4], 0x00a4dbdc:u32[0..3], 0x00a4db38:u32{=0x144,0x142,0x44}, 0x009fa984:u32{=0,1}}")

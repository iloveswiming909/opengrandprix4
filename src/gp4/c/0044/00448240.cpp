#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_00448240_Engine {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;          // +0x08
    uint8_t Unknown0c[0x528];
    int32_t Light0Enabled;             // +0x534
    uint8_t Unknown538[0x1a48];
    uint32_t QueuedTexture[2];         // +0x1f80
    uint8_t Unknown1f88[0x15];
    int8_t TextureFlags[2];            // +0x1f9d
    uint8_t Unknown1f9f[5];
    uint8_t TexturesDirty;             // +0x1fa4
    uint8_t Unknown1fa5[0x47b];
    float Matrix2420[16];              // +0x2420
};
struct Unknown_00448240_Self {
    uint8_t Unknown00[0x61];
    uint8_t Lit61;
};
struct Unknown_00448240_Entry {        // 0x4c bytes
    uint8_t Unknown00[0x38];
    uint32_t Texture38;
    uint8_t Unknown3c[0x10];
};
struct Unknown_00448240_Table {
    uint8_t Unknown00[0x24];
    Unknown_00448240_Entry* Entries24;
};
struct Matrix_00448240 {
    float m[16];
};
#pragma pack(pop)

#define DAT_009f1858 GP4_GLOBAL(int32_t, 0x009f1858)
#define DAT_009fb3e4 GP4_GLOBAL(Unknown_00448240_Engine*, 0x009fb3e4)
#define DAT_009fb348 GP4_GLOBAL(Unknown_00448240_Table*, 0x009fb348)
#define DAT_009fa97c GP4_GLOBAL(int32_t, 0x009fa97c)
#define DAT_009fa964 GP4_GLOBAL(int32_t, 0x009fa964)
#define DAT_0063e1f0 GP4_GLOBAL(int32_t, 0x0063e1f0)
#define DAT_0063e1fc GP4_GLOBAL(float, 0x0063e1fc)
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)

static __forceinline void SetRenderState(int32_t state, int32_t value) {
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, state, value);
}

static __forceinline void SetStageState(int32_t stage, int32_t type, int32_t value) {
    gp4::thiscall_<0x0044d310, int>(DAT_009fb3e4, stage, type, value);
}

static __forceinline void QueueTexture(int stage, uint32_t texture) {
    Unknown_00448240_Engine* engine = DAT_009fb3e4;
    if (engine->TextureFlags[stage] < 0 || engine->QueuedTexture[stage] != texture) {
        engine->QueuedTexture[stage] = texture;
        engine->TextureFlags[stage] = 1;
        engine->TexturesDirty = 1;
    }
}

// FUNCTION: GP4 0x00448240
int __fastcall FUN_00448240(Unknown_00448240_Self* self, void* /*edx*/, int32_t entry, int32_t, int32_t) {
    if (DAT_009f1858 != 2) {
        DAT_009f1858 = 2;
        SetRenderState(0x8e, 0);
        if (self->Lit61) {
            SetRenderState(0x89, 1);
            Unknown_00448240_Engine* engine = DAT_009fb3e4;
            if (engine->Device->LightEnable(0, 1) >= 0)
                engine->Light0Enabled = 1;
            SetRenderState(0x1c, 1);
        } else {
            SetRenderState(0x89, 0);
            Unknown_00448240_Engine* engine = DAT_009fb3e4;
            if (engine->Device->LightEnable(0, 0) >= 0)
                engine->Light0Enabled = 0;
            SetRenderState(0x1c, 0);
        }
        SetRenderState(0x8f, 0);
        SetRenderState(7, 1);
        SetRenderState(0xe, 1);

        gp4::Regs conv{};
        conv.st_in = 1;
        gp4::x87::set_in_st(conv, 0, gp4::x87::ext_f32(DAT_0063e1fc) * gp4::x87::ext_f32(DAT_005f0448));
        gp4::call_regs(0x005daabc, conv);
        SetRenderState(0x3c, static_cast<int32_t>(conv.eax << 24));

        SetStageState(0, 2, 2);
        SetStageState(0, 1, 4);
        SetStageState(0, 3, 0);
        if (DAT_009fa97c != 0) {
            SetStageState(0, 5, 2);
            SetStageState(0, 4, 4);
            SetStageState(0, 6, 3);
        } else {
            SetStageState(0, 5, 2);
            SetStageState(0, 4, 2);
            SetStageState(0, 6, 0);
        }
        SetRenderState(0x1b, 0);
        SetRenderState(0xf, 0);
        SetStageState(0, 0x18, 0);
        SetStageState(0, 0xb, 0);

        if (DAT_0063e1f0 == 0) {
            QueueTexture(0, 0);
            SetStageState(1, 1, 1);
            SetStageState(1, 4, 1);
            SetStageState(1, 0x18, 0);
            SetStageState(1, 0xb, 1);
        } else {
            Matrix_00448240 transform = {{0.5f, 0.0f, 0.0f, 0.0f,
                                          0.0f, 0.0f, 0.0f, 0.0f,
                                          0.0f, -0.5f, 1.0f, 0.0f,
                                          0.5f, 0.5f, 0.0f, 1.0f}};
            Matrix_00448240 view = *reinterpret_cast<const Matrix_00448240*>(DAT_009fb3e4->Matrix2420);
            view.m[12] = 0.0f;
            view.m[13] = 0.0f;
            view.m[14] = 0.0f;
            gp4::stdcall_<0x0055c3ee, int>(&transform, &view, &transform);
            SetStageState(1, 0x18, 2);
            DAT_009fb3e4->Device->SetTransform(0x11, reinterpret_cast<const D3DMATRIX*>(&transform));
            SetStageState(1, 0xb, 0x30000);
            SetRenderState(0x81, 0);
            SetStageState(1, 0xd, 3);
            SetStageState(1, 0xe, 3);
            SetStageState(1, 0x19, 3);

            const uint32_t texture = entry == -1 ? 0 : DAT_009fb348->Entries24[entry].Texture38;
            QueueTexture(0, texture);
            if (DAT_009fa964 != 0) {
                SetStageState(1, 2, 1);
                SetStageState(1, 1, 0x12);
                SetStageState(1, 3, 2);
            } else {
                SetStageState(1, 2, 2);
                SetStageState(1, 1, 7);
                SetStageState(1, 3, 1);
            }
            SetStageState(1, 5, 2);
            SetStageState(1, 4, 3);
            SetStageState(1, 6, 1);
            QueueTexture(1, 0);
            SetStageState(2, 1, 1);
            SetStageState(2, 4, 1);
        }
    }
    return 0;
}
GP4_IMPL(0x00448240, FUN_00448240,
         "thiscall(ptr[0x100]:{*bytes, 0x61:u8{0,1}}, i32{=0xffffffff,0,1,2,3}, i32, i32) -> void; "
         "gfields={0x009f1858:u32{=0,1,2}, 0x009fa964:u32{=0,1}, 0x009fa97c:u32{=0,1}, 0x0063e1f0:u32{=0,1}, "
         "0x0063e1fc:f32{=0.0,0.25,0.5,1.0}, "
         "0x009fb348:ptr[0x40]:{0x24:ptr[0x200]:{*bytes, 0x38*4/0x4c:u32{=0,1,2}}}, "
         "0x009fb3e4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x34*0x100/4:u32{=0,1}, 0x574*0x100/1:u8{0xff,0,1,2}, "
         "0xe74:u8{0,1,2}, 0xe78*256/4:u32{=0,1,2,3}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f78:u8{0,1,2}, "
         "0x1f80*2/4:u32{=0,1,2}, 0x1f9d*2/1:u8{0,1,0xff}, 0x2420*16/4:f32{=0.0,1.0,-1.0,0.5,2.0}}}")

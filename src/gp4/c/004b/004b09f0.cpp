#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

#pragma pack(push, 1)
struct GridRect_004b09f0 { int32_t v[6]; };

struct Unknown_004b09f0 {
    uint8_t Unknown00[4];
    Class_005f04b8* cache;              // 0x04
    uint8_t Unknown08[4];
    int32_t enabled_0c;                 // 0x0c
    IDirect3DBaseTexture8* texture_10;  // 0x10
    uint8_t Unknown14[0x20];
    IDirect3DBaseTexture8* texture_34;  // 0x34
    uint8_t Unknown38[0x2c];
    int32_t mode_64;                    // 0x64
    uint8_t Unknown68[0x88];
    IDirect3DVertexBuffer8* buffer_f0;  // 0xf0
    int32_t width_f4;                   // 0xf4
    int32_t height_f8;                  // 0xf8
    uint8_t dirty_fc;                   // 0xfc
    uint8_t Unknownfd[7];
    GridRect_004b09f0 rect_104;         // 0x104
};
#pragma pack(pop)

#define DAT_009fb3e4 GP4_GLOBAL(Class_005f04b8*, 0x009fb3e4)

static __forceinline void SetState(Class_005f04b8* c, int state, int value)
{
    gp4::thiscall_<0x0044d290, int>(c, state, value);
}

static __forceinline void SetStage(Class_005f04b8* c, int stage, int type, int value)
{
    gp4::thiscall_<0x0044d310, int>(c, stage, type, value);
}

static __forceinline void SetTexture(Class_005f04b8* c, int stage, IDirect3DBaseTexture8* texture)
{
    if (c->textureFlags_1f9c[stage] < 0 || c->stageTexture_1f7c[stage] != texture) {
        c->stageTexture_1f7c[stage] = texture;
        c->textureFlags_1f9c[stage] = 1;
        c->texturesDirty_1fa4 = 1;
    }
}

// FUNCTION: GP4 0x004b09f0
void __fastcall FUN_004b09f0(Unknown_004b09f0* self)
{
    if (self->mode_64 == 0 || self->mode_64 == 5 || self->enabled_0c == 0)
        return;

    GridRect_004b09f0 rect;
    gp4::cdecl_<0x00499f50, void>(&rect);

    if (self->buffer_f0 != 0) {
        if (rect.v[2] != self->rect_104.v[2] || rect.v[3] != self->rect_104.v[3])
            self->dirty_fc = 1;
        if (self->dirty_fc) {
            gp4::thiscall_<0x004af720, void>(self, &rect);
            self->dirty_fc = 0;
        }
        SetState(self->cache, 0x1c, 0);
        SetTexture(self->cache, 0,
                   (self->mode_64 == 1 || self->mode_64 == 4) ? self->texture_10 : self->texture_34);
        SetStage(self->cache, 0, 0xb, 0);
        SetState(self->cache, 0x1c, 0);
        SetState(self->cache, 0x1d, 0);
        SetState(self->cache, 7, 0);

        bool saved = false;
        if (self->cache->flag_24b8 == 0) {
            gp4::cdecl_<0x00499ee0, int>(0, -1);
            saved = true;
        }

        self->cache->device_008->SetVertexShader(0x144);
        {
            Class_005f04b8* c = self->cache;
            IDirect3DVertexBuffer8* buffer = self->buffer_f0;
            if ((uint32_t)buffer != c->field_1fb0[0] || c->field_1fc0[0] != 0x1c) {
                c->field_1fb0[0] = (uint32_t)buffer;
                c->field_1fc0[0] = 0x1c;
                c->device_008->SetStreamSource(0, buffer, 0x1c);
            }
        }
        self->cache->device_008->SetPixelShader(0);
        SetState(self->cache, 0x8d, 0);
        SetTexture(self->cache, 1, 0);
        SetStage(self->cache, 1, 0xb, 1);
        SetStage(self->cache, 1, 1, 1);
        SetStage(self->cache, 1, 4, 1);
        SetState(self->cache, 0xf, 0);
        SetState(self->cache, 0x1b, 0);
        SetStage(DAT_009fb3e4, 0, 0x18, 0);
        SetStage(self->cache, 0, 0xb, 0);
        SetState(self->cache, 0x89, 0);
        SetState(self->cache, 0x1d, 0);
        SetState(self->cache, 0x8d, 0);
        SetStage(self->cache, 0, 2, 2);
        SetStage(self->cache, 0, 1, 2);
        SetStage(self->cache, 0, 3, 0);
        SetStage(self->cache, 0, 5, 2);
        SetStage(self->cache, 0, 4, 2);
        SetStage(self->cache, 0, 6, 0);
        self->cache->field_24a0 = 0;
        gp4::thiscall_<0x0044d440, void>(self->cache);
        {
            int count = self->height_f8 * self->width_f4 * 2;
            Class_005f04b8* c = self->cache;
            gp4::thiscall_<0x0044d440, void>(c);
            c->device_008->DrawPrimitive(4, 0, count);
        }
        if (saved)
            gp4::cdecl_<0x00499f20, int>();
        SetState(self->cache, 7, 1);
        SetState(self->cache, 0x17, 4);
    }
    self->rect_104 = rect;
}
GP4_IMPL(0x004b09f0, FUN_004b09f0, "thiscall(ptr[0x120]:{*bytes, 4:ptr[0x2500]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1778*256/8:u32{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x1f9c*8/1:u8{0,1,0xff}, 0x1f7c*8/4:u32{=0,0x1234}, 0x1fa4:u8[0..1], 0x1fac:u8[0..1], 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1fb0:u32{=0,0x1234}, 0x1fc0:u32{=0x1c,0}, 0x24b8:u8{0,1}, 0x1378*256/4:u32{=0xffffffff}}, 0xc:u32{=0,1,1,1}, 0x10:u32{=0,0x1234}, 0x34:u32{=0,0x1234}, 0x64:u32{=0,1,2,3,4,5}, 0xf0:nptr[16]:com=IDirect3DVertexBuffer8, 0xf4:u32{=1,2}, 0xf8:u32{=1,2}, 0xfc:u8{0,0,1}, 0x10c:u32{=0,1}, 0x110:u32{=0,1}}) -> void; globals=fuzz:i32; gfields={0x00a4dc28:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x24a4:u8{=0}}, 0x009fb3e4:ptr[0x2000]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8,0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}}}")

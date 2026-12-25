#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Engine_00493700 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device08;
    uint8_t Unknown0c[0x1f7c - 0xc];
    uint32_t Texture1f7c;
    uint32_t Texture1f80;
    uint8_t Unknown1f84[0x1f9c - 0x1f84];
    int8_t Dirty1f9c;
    int8_t Dirty1f9d;
    uint8_t Unknown1f9e[0x1fa4 - 0x1f9e];
    uint8_t Dirty1fa4;
    uint8_t Unknown1fa5[0x1fb0 - 0x1fa5];
    uint32_t StreamSource1fb0;
    uint8_t Unknown1fb4[0x1fc0 - 0x1fb4];
    uint32_t Stride1fc0;
};
struct Self_00493700 {
    uint8_t Unknown00[0xc];
    Engine_00493700* Engine0c;
    uint8_t Unknown10[0x99c4 - 0x10];
    uint32_t Buffer99c4;
};
#pragma pack(pop)

static inline void RenderState_00493700(Engine_00493700* engine, int state, int value) {
    gp4::thiscall_<0x0044d290, int>(engine, state, value);
}

static inline void Stage_00493700(Engine_00493700* engine, uint32_t stage, int type, uint32_t value) {
    gp4::thiscall_<0x0044d310, void>(engine, stage, type, value);
}

// FUNCTION: GP4 0x00493700
void __fastcall FUN_00493700(Self_00493700* self) {
    RenderState_00493700(self->Engine0c, 0x89, 0);
    RenderState_00493700(self->Engine0c, 0x1d, 0);
    RenderState_00493700(self->Engine0c, 0x1b, 0);
    RenderState_00493700(self->Engine0c, 0x13, 2);
    RenderState_00493700(self->Engine0c, 0x14, 1);
    RenderState_00493700(self->Engine0c, 0xf, 0);
    RenderState_00493700(self->Engine0c, 0x18, 0);
    RenderState_00493700(self->Engine0c, 0x19, 7);
    Stage_00493700(self->Engine0c, 0, 5, 2);
    Stage_00493700(self->Engine0c, 0, 4, 3);
    Stage_00493700(self->Engine0c, 0, 6, 0);
    RenderState_00493700(self->Engine0c, 0x91, 1);
    RenderState_00493700(self->Engine0c, 0x92, 1);
    RenderState_00493700(self->Engine0c, 0x94, 1);
    RenderState_00493700(self->Engine0c, 0x93, 1);
    RenderState_00493700(self->Engine0c, 7, 0);
    RenderState_00493700(self->Engine0c, 0x8d, 1);
    Stage_00493700(self->Engine0c, 0, 2, 2);
    Stage_00493700(self->Engine0c, 0, 1, 3);
    Stage_00493700(self->Engine0c, 0, 3, 0);
    {
        Engine_00493700* engine = self->Engine0c;
        if (engine->Dirty1f9c < 0 || engine->Texture1f7c != 0) {
            engine->Texture1f7c = 0;
            engine->Dirty1f9c = 1;
            engine->Dirty1fa4 = 1;
        }
    }
    Stage_00493700(self->Engine0c, 1, 1, 1);
    Stage_00493700(self->Engine0c, 1, 4, 1);
    {
        Engine_00493700* engine = self->Engine0c;
        if (engine->Dirty1f9d < 0 || engine->Texture1f80 != 0) {
            engine->Texture1f80 = 0;
            engine->Dirty1f9d = 1;
            engine->Dirty1fa4 = 1;
        }
    }
    self->Engine0c->Device08->SetVertexShader(0x44);
    {
        Engine_00493700* engine = self->Engine0c;
        uint32_t buffer = self->Buffer99c4;
        if (buffer != engine->StreamSource1fb0 || engine->Stride1fc0 != 0x14) {
            engine->StreamSource1fb0 = buffer;
            engine->Stride1fc0 = 0x14;
            engine->Device08->SetStreamSource(0, (IDirect3DVertexBuffer8*)buffer, 0x14);
        }
    }
    Engine_00493700* engine = self->Engine0c;
    gp4::thiscall_<0x0044d440, void>(engine);
    engine->Device08->DrawPrimitive(4, 0, 2);
}
GP4_IMPL(0x00493700, FUN_00493700, "thiscall(ptr[0x99c8]:{0xc:ptr[0x2500]:{*bytes, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 4:ptr[0x40]:{0x24:ptr[0x200]:bytes}, 8:ptr[16]:com=IDirect3DDevice8, 0x559:u8[0..4], 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x1f7c*8/4:u32{=0,1}, 0x1f9c*8/1:u8{0,1,0xff}, 0x1fa4:u8[0..1], 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8[0..1], 0x1fb0:u32{=0,1}, 0x1fc0:u32{=12,20,24}, 0x24b9:u8{=0}}, 0x99c4:u32{=0,1}}) -> void")

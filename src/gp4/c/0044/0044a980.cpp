#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct PendingRenderState {
    uint32_t Value;
    uint8_t State;
    uint8_t Unknown05[3];
};
struct PendingStageState {
    uint32_t Value;
    uint8_t Stage;
    uint8_t Type;
    uint8_t Unknown06[2];
};
struct Unknown_0044a980 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;
    uint8_t Unknown0c[0x34 - 0xc];
    uint32_t RenderCache[0x100];
    int8_t RenderDirty[0x100];
    uint8_t Unknown534[0x574 - 0x534];
    uint8_t RenderSlot[0x100];
    PendingRenderState RenderQueue[0x100];
    uint8_t RenderCount;
    uint8_t Unknown0e75[3];
    uint32_t StageCache[0x100];
    int8_t StageDirty[0x100];
    uint32_t StageSlot[0x100];
    PendingStageState StageQueue[0x100];
    uint8_t StageCount;
    uint8_t Unknown1f79[3];
    void* Textures[8];
    uint8_t TextureDirty[8];
    uint8_t AnyTextureDirty;
    uint8_t Unknown1fa5[3];
    void* Material;
    uint8_t MaterialDirty;
};
#pragma pack(pop)

static __forceinline void FlushQueues(Unknown_0044a980* self) {
    for (uint32_t i = 0; i < self->RenderCount; i++) {
        PendingRenderState* e = &self->RenderQueue[i];
        uint32_t state = e->State;
        if (self->RenderDirty[state] < 0 || e->Value != self->RenderCache[state]) {
            self->RenderCache[state] = e->Value;
            self->Device->SetRenderState(e->State, e->Value);
        }
        self->RenderSlot[e->State] = 0xff;
        self->RenderDirty[e->State] = 0;
    }
    self->RenderCount = 0;
    if (self->AnyTextureDirty) {
        self->AnyTextureDirty = 0;
        for (uint32_t i = 0; i < 8; i++) {
            if (self->TextureDirty[i] & 1) {
                self->TextureDirty[i] = 0;
                self->Device->SetTexture(i, (IDirect3DBaseTexture8*)self->Textures[i]);
            }
        }
    }
    if (self->MaterialDirty & 1) {
        self->MaterialDirty = 0;
        self->Device->SetMaterial((const D3DMATERIAL8*)self->Material);
    }
    for (uint32_t i = 0; i < self->StageCount; i++) {
        PendingStageState* e = &self->StageQueue[i];
        uint32_t slot = e->Stage * 32 + e->Type;
        if (self->StageDirty[slot] < 0 || e->Value != self->StageCache[slot]) {
            self->StageCache[slot] = e->Value;
            self->Device->SetTextureStageState(e->Stage, e->Type, e->Value);
        }
        self->StageSlot[e->Stage * 32 + e->Type] = 0xffffffffu;
        self->StageDirty[e->Stage * 32 + e->Type] = 0;
    }
    self->StageCount = 0;
}

// FUNCTION: GP4 0x0044a980
void __fastcall FUN_0044a980(Unknown_0044a980* self, void* /*edx*/) {
    FlushQueues(self);
    gp4::thiscall_<0x0044acb0, void>(self);
    gp4::thiscall_<0x0044cc80, void>(self);
    FlushQueues(self);
}
GP4_IMPL(0x0044a980, FUN_0044a980, "thiscall(ptr[0x24b0]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*3/4:u32{=0,1}, 0x434*3/1:u8{=0,0x80}, 0x559:u8{=0,1,2}, 0x55c:u32{=0,1}, 0x560:u32{=0,1}, 0x564:u32{=0,1}, 0x568:u32{=0,1}, 0x674*3/8:u32{=0,1},0x678*3/8:u8{=0,1,2}, 0xe74:u8{=0,1,2,3}, 0xe78*35/4:u32{=0,1}, 0x1278*35/1:u8{=0,0x80}, 0x1778*3/8:u32{=0,1}, 0x177c*3/8:u8{=0,1}, 0x177d*3/8:u8{=0,1,2}, 0x1f78:u8{=0,1,2,3}, 0x1f7c*8/4:u32{=0}, 0x1f9c*8/1:u8{=0,1}, 0x1fa4:u8{=0,1}, 0x1fa8:ptr[0x44]:bytes, 0x1fac:u8{=0,1}}) -> void")

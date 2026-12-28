#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct PendingState_0044ad60 {
    uint32_t value;
    uint8_t state;
    uint8_t pad05[3];
};
struct PendingStage_0044ad60 {
    uint32_t value;
    uint8_t stage;
    uint8_t type;
    uint8_t pad06[2];
};
struct Unknown_0044ad60 {
    uint8_t Unknown00[4];
    void* TextureSlots;                      // 0x04
    IDirect3DDevice8* Device;                // 0x08
    uint8_t Unknown0c[0x34 - 0xc];
    uint32_t StateCache[0x100];              // 0x34
    uint8_t StateFlags[0x100];               // 0x434
    uint8_t Unknown534[0x40];
    uint8_t StateSlot[0x100];                // 0x574
    PendingState_0044ad60 Pending[0x100];    // 0x674
    uint8_t PendingCount;                    // 0xe74
    uint8_t Unknowne75[3];
    uint32_t StageCache[8][32];              // 0xe78
    uint8_t StageFlags[8][32];               // 0x1278
    uint32_t StageSlot[8][32];               // 0x1378
    PendingStage_0044ad60 PendingStages[0x100]; // 0x1778
    uint8_t PendingStageCount;               // 0x1f78
    uint8_t Unknown1f79[3];
    void* Textures[8];                       // 0x1f7c
    uint8_t TextureFlags[8];                 // 0x1f9c
    uint8_t TexturesDirty;                   // 0x1fa4
    uint8_t Unknown1fa5[3];
    void* Material;                          // 0x1fa8
    uint8_t MaterialDirty;                   // 0x1fac
    uint8_t Unknown1fad[0x24a4 - 0x1fad];
    uint8_t NeedsRebuild;                    // 0x24a4
    uint8_t Unknown24a5[3];
    uint32_t Zero24a8;                       // 0x24a8
    uint8_t Unknown24ac[0x24b8 - 0x24ac];
    uint8_t Flag24b8;                        // 0x24b8
    uint8_t Unknown24b9;
    uint8_t Flag24ba;                        // 0x24ba

    __forceinline void ApplyRenderStates() {
        for (int i = 0; i < PendingCount; i++) {
            uint8_t state = Pending[i].state;
            if ((signed char)StateFlags[state] < 0 || Pending[i].value != StateCache[state]) {
                StateCache[state] = Pending[i].value;
                Device->SetRenderState(Pending[i].state, Pending[i].value);
            }
            StateSlot[Pending[i].state] = 0xff;
            StateFlags[Pending[i].state] = 0;
        }
        PendingCount = 0;
    }
    __forceinline void ApplyTextures() {
        if (TexturesDirty) {
            TexturesDirty = 0;
            for (uint32_t i = 0; i < 8; i++) {
                if (TextureFlags[i] & 1) {
                    TextureFlags[i] = 0;
                    Device->SetTexture(i, (IDirect3DBaseTexture8*)Textures[i]);
                }
            }
        }
    }
    __forceinline void ApplyMaterial() {
        if (MaterialDirty & 1) {
            MaterialDirty = 0;
            Device->SetMaterial((const D3DMATERIAL8*)Material);
        }
    }
    __forceinline void ApplyStageStates() {
        for (int i = 0; i < PendingStageCount; i++) {
            uint8_t stage = PendingStages[i].stage;
            uint8_t type = PendingStages[i].type;
            if ((signed char)StageFlags[stage][type] < 0 || PendingStages[i].value != StageCache[stage][type]) {
                StageCache[stage][type] = PendingStages[i].value;
                Device->SetTextureStageState(PendingStages[i].stage, PendingStages[i].type, PendingStages[i].value);
            }
            StageSlot[PendingStages[i].stage][PendingStages[i].type] = 0xffffffffu;
            StageFlags[PendingStages[i].stage][PendingStages[i].type] = 0;
        }
        PendingStageCount = 0;
    }
    __forceinline void Flush() {
        ApplyRenderStates();
        ApplyTextures();
        ApplyMaterial();
        ApplyStageStates();
    }
    __forceinline void Reset() {
        Flush();
        gp4::thiscall_<0x0044acb0, void>(this);
        gp4::thiscall_<0x0044cc80, void>(this);
        Flush();
    }
};
#pragma pack(pop)

// FUNCTION: GP4 0x0044ad60
bool __fastcall FUN_0044ad60(Unknown_0044ad60* self, void* /*edx*/, uint8_t beginScene) {
    if (self->NeedsRebuild) {
        gp4::thiscall_<0x00450fa0, void>(self->TextureSlots);
        self->Reset();
        self->NeedsRebuild = 0;
    }
    self->Reset();
    self->Zero24a8 = 0;
    self->Flag24b8 = 1;
    self->Flag24ba = 0;
    if (beginScene) {
        if (self->Device->BeginScene() < 0) {
            return false;
        }
    }
    return true;
}
GP4_IMPL(0x0044ad60, FUN_0044ad60, "thiscall(ptr[0x24c0]:{*bytes, 4:ptr[0x48]:{8:u32{=0}, 0x44:u32{=0}}, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x434*256/1:u8{0,0x80}, 0x559:u8{=0,1,2}, 0x674*256/8:u32{=0,1}, 0xe74:u8{=0,1,3}, 0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:u8{0,0x80}, 0x1778*256/8:u32{=0,1,2}, 0x177c*256/8:u8{=0,1,7}, 0x177d*256/8:u8{=0,1,4,31}, 0x1f78:u8{=0,1,3}, 0x1f9c*8/1:u8{0,1}, 0x1fa4:u8{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8{=0,1}, 0x24a4:u8{=0,1}}, i32{=0,1}) -> u8")

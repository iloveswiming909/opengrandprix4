#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00483ee0_Set {
    uint8_t Unknown00[0x24];
    int32_t Count24;
    uint8_t Unknown28[8];
    void* Textures30[1];
};

struct Unknown_00483ee0 {
    uint8_t Unknown00[0x68];
    int32_t UseBmp68;
    uint8_t Unknown6C[0x20];
    int32_t Active8C;
    uint8_t Unknown90[0x40498 - 0x90];
    Unknown_00483ee0_Set* Set40498;
    uint8_t Unknown4049C[8];
    int32_t Current404A4;
    int32_t Pending404A8;
    int32_t Previous404AC;
    int32_t PendingPrevious404B0;
    uint8_t Unknown404B4[8];
    uint8_t Rebuild404BC;
};
#pragma pack(pop)

#define DAT_00a4c3d8 GP4_GLOBAL(int32_t, 0x00a4c3d8)
#define DAT_00a4c3dc GP4_GLOBAL(int32_t, 0x00a4c3dc)
#define DAT_006439a0 GP4_ARRAY(int32_t, 0x006439a0)
#define DAT_006439e0 GP4_ARRAY(int32_t, 0x006439e0)

// Refreshes the cloud tile textures: all of them at once when a rebuild is flagged, otherwise one
// tile per call, updating the light map every 64th pass.
// FUNCTION: GP4 0x00483ee0
void __fastcall FUN_00483ee0(Unknown_00483ee0* self, void* /*edx*/, int mapX, int mapY) {
    self->Current404A4 = 0;
    if (self->Active8C == 0) return;
    if (self->Rebuild404BC == 1) {
        self->Rebuild404BC = 0;
        gp4::thiscall_<0x00483bf0, int>(self, mapX, mapY);
        if (self->Active8C == 0) return;
        self->Previous404AC = self->PendingPrevious404B0;
        self->Current404A4 = self->Pending404A8;
        for (int i = 0; i < self->Set40498->Count24; i++) {
            void* texture = self->Set40498->Textures30[i];
            if (self->UseBmp68 != 0) {
                gp4::thiscall_<0x00483ac0, int>(self, texture, i);
            } else {
                gp4::thiscall_<0x00483cb0, int>(self, texture, i, mapX, mapY, 0, 0, 1);
            }
        }
    } else {
        int phase = DAT_00a4c3dc % 16;
        int destX = DAT_006439a0[phase];
        int destY = DAT_006439e0[phase];
        if (DAT_00a4c3d8 >= self->Set40498->Count24) {
            DAT_00a4c3d8 = 0;
            DAT_00a4c3dc++;
        }
        void* texture = self->Set40498->Textures30[DAT_00a4c3d8];
        if (self->UseBmp68 != 0) {
            gp4::thiscall_<0x00483ac0, int>(self, texture, DAT_00a4c3d8);
        } else {
            gp4::thiscall_<0x00483cb0, int>(self, texture, DAT_00a4c3d8, mapX, mapY, destX, destY, 4);
        }
        DAT_00a4c3d8++;
        if (DAT_00a4c3dc % 64 == 0) {
            gp4::thiscall_<0x00483bf0, int>(self, mapX, mapY);
        }
    }
}
GP4_IMPL(0x00483ee0, FUN_00483ee0, "thiscall(ptr[0x404c4]:{0:ptr[0x1100]:bytes, 0x68:u32{=0,1}, 0x6c:i32[0..4], 0x70:i32[0..4], 0x74:i32[1..4], 0x78:i32[1..4], 0x7c:i32[1..16], 0x80:i32[1..8], 0x84:i32[1..8], 0x8c:u32{=0,1,2}, 0x40494:ptr[0x2100]:bytes, 0x40498:ptr[0x48]:{0x24:i32[0..4], 0x30:ptr[16]:com=IDirect3DTexture8, 0x34:ptr[16]:com=IDirect3DTexture8, 0x38:ptr[16]:com=IDirect3DTexture8, 0x3c:ptr[16]:com=IDirect3DTexture8}, 0x404a4:i32, 0x404a8:i32, 0x404b0:i32, 0x404b8:ptr[0x1000]:bytes, 0x404bc:u8{=0,1}}, i32[0..15], i32[0..31]) -> void; comfail=off; gfields={0x00643998:u8{=0,1}, 0x00643999:u8{=0,1}, 0x00a4bfd8*256/4:u32, 0x00a4c3d8:u32{=0,1,2,3}, 0x00a4c3dc:u32{=0,1,5,15,16,63,64,127}}")

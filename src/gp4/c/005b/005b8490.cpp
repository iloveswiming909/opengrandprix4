#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005b8490 { uint8_t Unknown00[4]; int32_t Mode04; };
#pragma pack(pop)

// Selects one of seven texture-stage-state presets on the D3D device when the requested mode
// differs from the one recorded at +4. Every preset reprograms stage 0 (modes 0 and 2 do it
// through a shared tail call) and ends by setting stage 1 types 1 and 4 to 1; any other mode is
// only recorded.
// FUNCTION: GP4 0x005b8490
void __fastcall Video_SetTextureStageMode(Unknown_005b8490* self, void* /*edx*/, int32_t mode) {
    if (mode == self->Mode04) return;
    switch (mode) {
    case 0:
        GP4_D3D_DEVICE->SetTextureStageState(0, 3, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 1, 3);
        GP4_D3D_DEVICE->SetTextureStageState(0, 2, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 4, 4);
        GP4_D3D_DEVICE->SetTextureStageState(0, 6, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 5, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x11, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x10, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0xd, 3);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0xe, 3);
        break;
    case 1:
    case 4:
        GP4_D3D_DEVICE->SetTextureStageState(0, 1, 4);
        GP4_D3D_DEVICE->SetTextureStageState(0, 2, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 3, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 4, 4);
        GP4_D3D_DEVICE->SetTextureStageState(0, 6, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 5, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x11, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x10, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0xd, 1);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0xe, 1);
        break;
    case 2:
        GP4_D3D_DEVICE->SetTextureStageState(0, 1, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 2, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 4, 4);
        GP4_D3D_DEVICE->SetTextureStageState(0, 5, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x11, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x10, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 6, 1);
        break;
    case 3:
        GP4_D3D_DEVICE->SetTextureStageState(0, 1, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 2, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 4, 4);
        GP4_D3D_DEVICE->SetTextureStageState(0, 6, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 5, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x11, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x10, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0xd, 3);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0xe, 3);
        break;
    case 5:
        GP4_D3D_DEVICE->SetTextureStageState(0, 1, 4);
        GP4_D3D_DEVICE->SetTextureStageState(0, 2, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 3, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 4, 4);
        GP4_D3D_DEVICE->SetTextureStageState(0, 6, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 5, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x11, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x10, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0xd, 3);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0xe, 3);
        break;
    case 6:
        GP4_D3D_DEVICE->SetTextureStageState(0, 1, 4);
        GP4_D3D_DEVICE->SetTextureStageState(0, 3, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 2, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 4, 4);
        GP4_D3D_DEVICE->SetTextureStageState(0, 6, 0);
        GP4_D3D_DEVICE->SetTextureStageState(0, 5, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x11, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0x10, 2);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0xd, 3);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0xe, 3);
        break;
    default:
        self->Mode04 = mode;
        return;
    }
    GP4_D3D_DEVICE->SetTextureStageState(1, 1, 1);
    GP4_D3D_DEVICE->SetTextureStageState(1, 4, 1);
    self->Mode04 = mode;
}
GP4_IMPL(0x005b8490, Video_SetTextureStageMode, "thiscall(ptr[0x10]:{4:i32{=0,1,2,3,4,5,6,99}}, i32{=0,1,2,3,4,5,6,7,99}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")

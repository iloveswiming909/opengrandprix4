#include <gp4/gp4.h>

#define CurrentView GP4_GLOBAL(int32_t, 0x00645950)
#define SavedFlag GP4_GLOBAL(uint32_t, 0x00645954)
#define SecondViewActive GP4_GLOBAL(int32_t, 0x00a53ad0)

#pragma pack(push, 1)
struct Unknown_00481ac0 {
    uint8_t Unknown00[8];
    uint8_t Active08;
    uint8_t Value09;
    uint8_t Flag0a;
    uint8_t Unknown0b[9];
    uint8_t ViewOpen14;
};
#pragma pack(pop)

// Per-frame update of the pit lollipop: opens or closes the second view as the animation
// position starts or ends, and draws the lollipop while it is active.
// FUNCTION: GP4 0x00481ac0
void __fastcall FUN_00481ac0(Unknown_00481ac0* self, void* /*edx*/, const void* parent) {
    if (SavedFlag == 0) {
        self->Flag0a = 1;
    }
    if (GP4_GLOBAL(uint8_t, 0x0066d7a4) != 0) {
        return;
    }
    if (SecondViewActive != 0 && CurrentView != 2) {
        return;
    }
    if (GP4_GLOBAL(uint32_t, 0x0066d820) == GP4_GLOBAL(uint32_t, 0x00679d30)) {
        SavedFlag = self->Value09;
    } else {
        SavedFlag = 0;
    }
    if (GP4_GLOBAL(uint16_t, 0x0066d886) != 0x8000) {
        self->Active08 = 1;
        SecondViewActive = 1;
        GP4_GLOBAL(uint8_t, 0x00a4b92c) = 1;
        if (self->ViewOpen14 == 0) {
            GP4_GLOBAL(int32_t, 0x00a4b930) = 0x82;
            gp4::stdcall_<0x00510700, void>(1);
            CurrentView = 2;
            GP4_GLOBAL(int32_t, 0x0073d1c0) = -1;
            GP4_GLOBAL(int32_t, 0x0073d1c4) = -1;
            gp4::cdecl_<0x0050f609, void>();
            gp4::stdcall_<0x00510700, void>(2);
            CurrentView = 1;
            self->ViewOpen14 = 1;
        }
    } else {
        self->Active08 = 0;
        SecondViewActive = 0;
        if (self->ViewOpen14 == 1) {
            GP4_GLOBAL(int32_t, 0x00a4b930) = 0;
            GP4_GLOBAL(uint8_t, 0x00a4b92c) = 0;
            gp4::stdcall_<0x00510711, void>(2);
            gp4::stdcall_<0x00510700, void>(1);
            self->ViewOpen14 = 0;
        }
    }
    if (self->Active08 == 1) {
        gp4::thiscall_<0x004819e0, void>(self, parent);
    }
}
GP4_IMPL(0x00481ac0, FUN_00481ac0, "thiscall(ptr[0x20]:{8:u8{=0,1}, 9:u8, 0x10:ptr[0x2a0]:{0x1b0:u32{=0}, 0x1b4:u32{=0}, 0x1c4:ptr[0x40]:bytes, 0x1f8:u8{=0}, 0x1fc:i32{=0}, 0x294:u8{=0,1}}, 0x14:u8{=0,1}, 0x18:u32{=0,0,1}}, ptr[0x40]:f32[-10..10]) -> void; globals=fuzz:i32; gfields={0x00645950:u32{=0,1,2}, 0x00645954:u32{=0,1}, 0x0066d7a4:u8{=0,0,1}, 0x00a53ad0:u32{=0,1}, 0x0066d820:u32{=0x1000,0x2000}, 0x00679d30:u32{=0x1000,0x2000}, 0x0066d886:u16{=0x8000,0x100,0x900}}; model=0x50f609")

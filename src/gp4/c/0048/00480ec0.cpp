#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_00480ec0 {
    uint8_t Unknown00[0x34];
    void* FontMgr34;
    int32_t* Text38;
};
#pragma pack(pop)

#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)
#define DAT_00ae6624 GP4_GLOBAL(uint32_t, 0x00ae6624)
#define DAT_005f08e4 GP4_GLOBAL(float, 0x005f08e4)

static __declspec(noinline) void SetCentred(void* mgr, int slot, int on) {
    gp4::thiscall_<0x004779a0, void>(mgr, slot, on);
}

static __declspec(noinline) void SetScale(void* mgr, int slot, float x, float y) {
    gp4::thiscall_<0x00477980, void>(mgr, slot, x, y);
}

// Draws the centred text at +0x38 with font slot 2, scaled from the two globals, then
// restores the slot's centring and scale.
// FUNCTION: GP4 0x00480ec0
void __fastcall FUN_00480ec0(Unknown_00480ec0* self, void* /*edx*/) {
    float scale = 0.0f;
    if (DAT_00ae6620 / DAT_00ae6624 >= 2) {
        scale = (float)((double)(int64_t)DAT_00ae6620 / (int32_t)DAT_00ae6624);
    }
    SetScale(self->FontMgr34, 2, 1.0f, scale);
    SetCentred(self->FontMgr34, 2, 1);
    gp4::thiscall_<0x00477950, int>(self->FontMgr34, 0.5f, 0.5f, 0, 2, *self->Text38, 1);
    SetCentred(self->FontMgr34, 2, 0);
    float scale2 = 0.0f;
    if (DAT_00ae6620 / DAT_00ae6624 >= 2) {
        scale2 = (float)((double)(int64_t)DAT_00ae6620 * DAT_005f08e4 / (int32_t)DAT_00ae6624);
    }
    SetScale(self->FontMgr34, 2, 1.4f, scale2);
}
GP4_IMPL(0x00480ec0, FUN_00480ec0, "thiscall(ptr[0x40]:{0x34:ptr[0xc]:{0*3/4:ptr[0xb30]:{0x468:u32{=2,3,7}, 0x474:u32{=0}}}, 0x38:ptr[8]:{0:ptr[0x40]:{0:u32{=0,0x41,0x00420041}}}}) -> void; gfields={0x00ae6620:u32{=0,640,1024,1600,4000}, 0x00ae6624:u32{=1,3,480,768,1200}}")

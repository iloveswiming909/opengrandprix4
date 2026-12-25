#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0a68 GP4_GLOBAL(float, 0x005f0a68)
#define DAT_00a532bc GP4_GLOBAL(uint32_t, 0x00a532bc)
#define DAT_00a532c0 GP4_GLOBAL(uint32_t, 0x00a532c0)
#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)
#define DAT_00ae6624 GP4_GLOBAL(uint32_t, 0x00ae6624)

#pragma pack(push, 1)
struct Overlay_004bff20 {
    uint8_t Unknown00[4];
    void* FontMgr04;
    uint8_t Unknown08[0x1b24 - 8];
    uint32_t Text1b24;
};
#pragma pack(pop)

// Draws the overlay's text string at a pixel position, right-aligned by its width, over the font
// manager state set from the ratio of 0x00ae6620 to 0x00ae6624 (zero while the quotient is below 2).
// FUNCTION: GP4 0x004bff20
void __fastcall FUN_004bff20(Overlay_004bff20* self, void* /*edx*/, float x, float y) {
    using namespace gp4::x87;
    float ratio = 0.0f;
    const uint32_t num = DAT_00ae6620;
    const uint32_t den = DAT_00ae6624;
    if (num / den >= 2) {
        ratio = narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(num))) * ext_f32(DAT_005f0a68) /
                           ext_i32(static_cast<int32_t>(den)));
    }
    gp4::thiscall_<0x00477980, void>(self->FontMgr04, 2, 0x3f99999a, ratio);
    gp4::thiscall_<0x004778a0, void>(self->FontMgr04, 2, 0xffffff);
    float width;
    float height;
    gp4::thiscall_<0x00477a60, void>(self->FontMgr04, self->Text1b24, 2, &width, &height);
    x = narrow_f32(ext_f32(x) / ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532bc))) - ext_f32(width));
    y = narrow_f32(ext_f32(y) / ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532c0))));
    gp4::thiscall_<0x00477950, void>(self->FontMgr04, x, y, 0, 2, self->Text1b24, 1);
}
GP4_IMPL(0x004bff20, FUN_004bff20, "thiscall(ptr[0x1b30]:{4:ptr[0x40]:{0*4/4:ptr[0x480]:{0x468:u32{=2,3,7}, 0x474:u32{=0}}}, 0x1b24:ptr[0x40]:{0:u8{0x41,0x20}, 1:u8{0x42,0x00}, 2:u8{=0}}}, f32{=0.0,100.0,320.5,-7.25}, f32{=0.0,50.0,240.5,-3.75}) -> void; globals=fuzz:i32; gfields={0x00a532bc:u32{=640,800,1024,3}, 0x00a532c0:u32{=480,600,768,7}, 0x00ae6620:u32{=0,1,5,13,1000,0x90000001}, 0x00ae6624:u32{=1,2,3,7,500}}")

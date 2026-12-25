#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_00a532bc GP4_GLOBAL(uint32_t, 0x00a532bc)
#define DAT_00a532c0 GP4_GLOBAL(uint32_t, 0x00a532c0)

#pragma pack(push, 1)
struct Overlay_004bfa40 {
    uint8_t Unknown00[4];
    void* FontMgr04;
    uint8_t Unknown08[0x1ad0 - 8];
    char TimeText1ad0[0x40];
};
#pragma pack(pop)

// Formats a time into the overlay's text buffer and draws it in yellow at a pixel position. Align 0
// shifts x left by the text width, align 2 draws it centred.
// FUNCTION: GP4 0x004bfa40
void __fastcall CGP4TVOverlay_DrawTimeText_OptSign(Overlay_004bfa40* self, void* /*edx*/, float x, float y,
                                                   uint32_t timeMs, int32_t align, uint32_t sign) {
    using namespace gp4::x87;
    gp4::thiscall_<0x004bf8b0, void>(self, timeMs, sign, 0);
    x = narrow_f32(ext_f32(x) / ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532bc))));
    y = narrow_f32(ext_f32(y) / ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532c0))));
    gp4::thiscall_<0x004778a0, void>(self->FontMgr04, 2, 0xffff00);
    if (align == 2) {
        gp4::thiscall_<0x004779a0, void>(self->FontMgr04, align, 1);
    } else if (align == 0) {
        float width;
        float height;
        const uint32_t wide = gp4::thiscall_<0x00477aa0, uint32_t>(self->FontMgr04, self->TimeText1ad0);
        gp4::thiscall_<0x00477a60, void>(self->FontMgr04, wide, 2, &width, &height);
        x = narrow_f32(ext_f32(x) - ext_f32(width));
    }
    gp4::thiscall_<0x00477920, void>(self->FontMgr04, x, y, 0, 2, self->TimeText1ad0, 1);
}
GP4_IMPL(0x004bfa40, CGP4TVOverlay_DrawTimeText_OptSign, "thiscall(ptr[0x1b10]:{4:ptr[0x40]:{0*4/4:ptr[0x480]:{0x468:u32{=2,3,7}, 0x474:u32{=0}}}}, f32{=0.0,100.0,320.5,-7.25}, f32{=0.0,50.0,240.5,-3.75}, u32{0,999,60000,61234,3600000}, i32{=0,1,2}, u32{0,1}) -> void; globals=fuzz:i32; gfields={0x00a532bc:u32{=640,800,1024,3}, 0x00a532c0:u32{=480,600,768,7}}")

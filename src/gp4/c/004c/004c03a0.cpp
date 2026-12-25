#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f05c0 GP4_GLOBAL(double, 0x005f05c0)
#define DAT_005f0bd0 GP4_GLOBAL(float, 0x005f0bd0)
#define DAT_007ad8ac GP4_GLOBAL(int16_t, 0x007ad8ac)
#define DAT_00a532bc GP4_GLOBAL(uint32_t, 0x00a532bc)
#define DAT_00a532c0 GP4_GLOBAL(uint32_t, 0x00a532c0)

#pragma pack(push, 1)
struct Overlay_004c03a0 {
    uint8_t Unknown00[4];
    void* FontMgr;
};
#pragma pack(pop)

// Draws a speed value with its unit (or without, when noUnit is set), left (0), right (1) or
// centred (2) at a screen position given in pixels. Name: provisional, from gp4-decomp by deoka31.
// FUNCTION: GP4 0x004c03a0
void __fastcall CGP4TVOverlay_DrawSpeedText(Overlay_004c03a0* self, void* /*edx*/, float x, float y,
                                            double speed, int32_t align, int32_t noUnit) {
    using namespace gp4::x87;
    wchar_t text[64];
    float height;
    float extent;

    if (speed < DAT_005f05c0)
        speed = 0.0;
    const int16_t metric = DAT_007ad8ac;
    if (metric == 0) {
        gp4::Regs regs = {};
        regs.st_in = 1;
        set_in_st(regs, 0, ext(speed) * ext_f32(DAT_005f0bd0));
        gp4::call_regs(0x005daabc, regs);
        speed = static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(regs.eax))));
    }

    const wchar_t* format;
    if (noUnit == 0) {
        if (metric == 0)
            format = GP4_ARRAY(const wchar_t, 0x0065efbc);
        else
            format = GP4_ARRAY(const wchar_t, 0x0065efa8);
    } else {
        format = GP4_ARRAY(const wchar_t, 0x0065ef9c);
    }
    gp4::cdecl_<0x005dd478, int32_t>(text, format, speed);

    x = narrow_f32(ext_f32(x) / ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532bc))));
    y = narrow_f32(ext_f32(y) / ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532c0))));
    gp4::thiscall_<0x004778a0, void>(self->FontMgr, 2, 0xffff00);

    if (align == 2) {
        gp4::thiscall_<0x004779a0, void>(self->FontMgr, align, 1);
        gp4::thiscall_<0x00477950, int32_t>(self->FontMgr, x, y, 0, 2, text, 1);
        gp4::thiscall_<0x004779a0, void>(self->FontMgr, 2, 0);
        return;
    }
    if (align == 0) {
        gp4::thiscall_<0x004779a0, void>(self->FontMgr, 2, align);
        gp4::thiscall_<0x00477a60, int32_t>(self->FontMgr, text, 2, &extent, &height);
        gp4::thiscall_<0x00477950, int32_t>(self->FontMgr, x - extent, y, 0, 2, text, 1);
    } else if (align == 1) {
        gp4::thiscall_<0x004779a0, void>(self->FontMgr, 2, 0);
        gp4::thiscall_<0x00477950, int32_t>(self->FontMgr, x, y, 0, 2, text, 1);
    } else {
        return;
    }
    gp4::thiscall_<0x004779a0, void>(self->FontMgr, 2, 1);
}
GP4_IMPL(0x004c03a0, CGP4TVOverlay_DrawSpeedText, "thiscall(ptr[0x10]:{4:ptr[0xc]:{8:ptr[0x480]:{0x24:f32{=1.0,2.0,640.0,3.0},0x28:f32{=1.0,2.0,480.0,7.0},0x68*0x101/4:nptr[0x20]:f32[-100..100],0x468:u32{=2,3,7},0x474:u32{=0}}}}, f32{=0.0,100.0,320.5,-7.25}, f32{=0.0,50.0,240.25}, u32, u32{=0,0x3ff00000,0x40590000,0x4072c000,0xc0000000}, i32{=0,1,2,3}, i32{=0,1}) -> void; gfields={0x007ad8ac:u16{=0,1}, 0x00a532bc:u32{=640,800,1024,1}, 0x00a532c0:u32{=480,600,768,1}}")

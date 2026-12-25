#include <gp4/gp4.h>
#include <gp4/x87.h>

// FUNCTION: GP4 0x004fe670
int __stdcall FUN_004fe670(int arg0, int arg1, int arg2, int arg3, int arg4) {
    char label[8];
    *reinterpret_cast<uint32_t*>(label) = GP4_GLOBAL(uint32_t, 0x0066a0c0);  // "gear"
    label[4] = GP4_GLOBAL(uint8_t, 0x0066a0c4);

    const int channel = GP4_GLOBAL(int32_t, 0x00abbc70);
    const char* text = nullptr;
    if (channel == 6) {
        arg3 = static_cast<int32_t>(static_cast<uint32_t>(arg3) + 1u);
        text = label;
    } else if (channel >= 0) {
        text = reinterpret_cast<const char*>(gp4::stdcall_<0x00542d8b, int>(channel - 1));
        while (*text == '-' || (*text >= '0' && *text <= '9')) {
            ++text;
        }
    }

    const float f80 = static_cast<float>(GP4_GLOBAL(int32_t, 0x00abbc80));
    const int r60 = gp4::cdecl_<0x005b4c60, int>(0x14af, 0, f80, 0, 0);

    const float f3 = static_cast<float>(arg2);
    const float f4 = static_cast<float>(arg3);
    gp4::Regs c = {};
    c.eax = static_cast<uint32_t>(r60);
    const uint32_t args90[5] = {
        0x14af,
        *reinterpret_cast<const uint32_t*>(&f3),
        *reinterpret_cast<const uint32_t*>(&f4),
        0,
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(text)),
    };
    gp4::call_regs_cdecl(0x005b4c90, c, args90);

    const float p5 = static_cast<float>(arg4);
    float p4f, p5f;
    if (gp4::x87::fcom(gp4::x87::ext_f32(p5), gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x4100) {
        p4f = 0.0f;
        p5f = 1.0f;
    } else {
        const gp4::x87::Ext t = (gp4::x87::ext_f32(p5) - gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428)))
                              * gp4::x87::ext(GP4_GLOBAL(double, 0x005f0568));
        p4f = gp4::x87::narrow_f32(t);
        p5f = gp4::x87::narrow_f32(t + gp4::x87::ext(GP4_GLOBAL(double, 0x005f0568)));
    }

    gp4::Regs d = {};
    d.eax = *reinterpret_cast<const uint32_t*>(&p4f);
    gp4::call_regs(0x005b4c20, d);
    return static_cast<int>(d.eax);
}
GP4_IMPL(0x004fe670, FUN_004fe670, "stdcall(i32, i32{=100}, i32, i32, i32[-300..300]) -> i32; globals=layout=strtab_00542da8; gfields={0x00abbc70:i32{=0xfffffffe,0xffffffff,0x1,0x2,0x3,0x4,0x5,0x6,0x7,0x8,0x9}, 0x00abbc80:i32[0..200], 0x00836c46*189/4:ptr[0x40]:u8{0,0x30,0x31,0x32,0x2d,0x41}, 0x00b2dd0c:u32{=0}}")

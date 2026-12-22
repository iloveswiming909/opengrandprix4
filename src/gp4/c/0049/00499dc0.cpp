#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct WeatherManager { uint8_t pad[0x50]; uint32_t Color; };
#pragma pack(pop)

namespace {
using gp4::x87::Ext;

// __ftol (CRT, excluded) at 0x005daabc: truncates st0 and returns the low dword in eax.
int32_t ftol(const Ext& v) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// One channel of the blend: trunc(src * (a - b) + base * b), kept in extended precision.
int32_t blend_channel(int src, int base, const Ext& k, const Ext& bval) {
    const Ext p1 = gp4::x87::ext_i64(static_cast<int64_t>(src)) * k;
    const Ext p2 = gp4::x87::ext_i32(static_cast<int32_t>(base)) * bval;
    return ftol(p1 + p2);
}
}  // namespace

// Blends the weather manager's colour toward the fog colour and clears the frame once.
// FUNCTION: GP4 0x00499dc0
uint8_t __cdecl Render_InitWeatherFogColor() {
    const uint8_t flag = GP4_GLOBAL(uint8_t, 0x00a562ee);
    if (flag != 0) return flag;

    const float a = GP4_GLOBAL(float, 0x005f0428);
    const float bf = GP4_GLOBAL(float, 0x006459c0);
    const uint32_t other = GP4_GLOBAL(uint32_t, 0x006459c4);
    const uint8_t other_hi = GP4_GLOBAL(uint8_t, 0x006459c6);

    const Ext k = gp4::x87::ext_f32(a) - gp4::x87::ext_f32(bf);
    const Ext bval = gp4::x87::ext_f32(bf);

    const WeatherManager* wm =
        reinterpret_cast<const WeatherManager*>(GP4_GLOBAL(const uint32_t*, 0x00a53348));
    const uint32_t src = wm->Color;

    const int32_t r1 = blend_channel((src >> 16) & 0xff, other_hi & 0xff, k, bval);
    const int32_t r2 = blend_channel((src >> 8) & 0xff, (other >> 8) & 0xff, k, bval);
    const int32_t r3 = blend_channel(src & 0xff, other & 0xff, k, bval);

    uint32_t ebp = static_cast<uint32_t>(r1);
    ebp = (ebp | 0xFFFFFF00u) << 8;
    ebp = (ebp | static_cast<uint32_t>(r2)) << 8;
    ebp = ebp | static_cast<uint32_t>(r3);
    GP4_GLOBAL(uint32_t, 0x00a4fd54) = ebp;

    const uint32_t mode = (GP4_GLOBAL(uint32_t, 0x00ae6644) == 0x4b) ? 7u : 3u;
    const int cleared = gp4::thiscall_<0x0044cb20, int>(GP4_GLOBAL(uint8_t*, 0x00a4dc28), 0, 0,
                                                        mode, 0x465040u, 1.0f, 0);

    GP4_GLOBAL(uint8_t, 0x00a562ee) = 1;
    return static_cast<uint8_t>(cleared);
}
GP4_IMPL(0x00499dc0, Render_InitWeatherFogColor,
         "cdecl() -> u8; gfields={0x006459c0:f32{=0.25,0.75}, "
         "0x006459c4:u32{=0x00204080,0x00102030}, 0x006459c6:u8{=0x00,0xff}, "
         "0x00a562ee:u8{=0,1}, 0x00ae6644:u32{=0x4b,0}, "
         "0x00a4dc28:ptr[0x100]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0x00a53348:ptr[0x58]:bytes}")

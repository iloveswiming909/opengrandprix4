#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
enum { kFogEnable = 0x1c, kFogColour = 0x22, kFogStart = 0x24, kFogEnd = 0x25, kRangeFog = 0x30, kFogTableMode = 0x8c, kLinear = 3 };
#define g_start GP4_GLOBAL(float, 0x006459cc)
#define g_end GP4_GLOBAL(float, 0x006459d0)
#define g_haze GP4_GLOBAL(float, 0x00a53a70)
#define g_range GP4_GLOBAL(float, 0x006459c8)

static __forceinline Ext Constant(const float& value) { return ext_f32(value); }

static __declspec(noinline) bool Above(const Ext& a, const Ext& b) { return (gp4::x87::fcom(a, b) & 0x4100) == 0; }

static __declspec(noinline) void Queue(uint32_t state, uint32_t value)
{
    gp4::thiscall_<0x0044d290, int>(GP4_GLOBAL(void*, 0x00a4dc28), state, value);  // g_pD3DEngine, DeviceQueueRenderState
}

static __declspec(noinline) Ext Power(float base, double exponent)
{
    gp4::Regs regs = {};
    regs.st_in = 2;
    regs.st_out = 1;
    gp4::x87::set_in_st(regs, 0, gp4::x87::ext(exponent));
    gp4::x87::set_in_st(regs, 1, ext_f32(base));
    gp4::call_regs(0x005dbcd0, regs);  // pow
    return gp4::x87::out_st(regs, 0);
}

// Sets the fog for the visibility (0 to 1) and its colour: where it starts and where nothing can be seen any more. Except
// for the view 0x80 the haze of the track brings both nearer.
static __declspec(noinline) void SetFog(float& visibility, const uint32_t& colour)
{
    const Ext clear = Constant(GP4_GLOBAL(float, 0x005f0428)) - ext_f32(visibility);  // 1
    g_range = GP4_GLOBAL(float, 0x00a51fb4);
    GP4_GLOBAL(uint32_t, 0x006459c4) = colour;
    GP4_GLOBAL(float, 0x006459c0) = visibility;
    visibility = gp4::x87::narrow_f32(clear);
    g_start = gp4::x87::narrow_f32(clear * ext_f32(g_range) * Constant(GP4_GLOBAL(float, 0x005f0628)));  // 0.05
    Ext end = Power(visibility, GP4_GLOBAL(double, 0x005f0a60)) * ext_f32(g_range) * Constant(GP4_GLOBAL(float, 0x005f09cc)) +
              ext_f32(g_start) + Constant(GP4_GLOBAL(float, 0x005f09a8));  // 5, 10, 80
    g_end = gp4::x87::narrow_f32(end);
    if (GP4_GLOBAL(uint8_t, 0x00a6e21c) != 0x80) {  // g_bView_ModeForRenderer
        g_start = gp4::x87::narrow_f32(ext_f32(g_start) - ext_f32(g_haze) * Constant(GP4_GLOBAL(float, 0x005f0770)));  // 1000
        if (Above(Constant(GP4_GLOBAL(float, 0x005f0a58)), ext_f32(g_start))) g_start = -100.0f;
        Ext nearest = ext_f32(g_start) + Constant(GP4_GLOBAL(float, 0x005f0a54));  // 200
        if (Above(Constant(GP4_GLOBAL(float, 0x005f0a50)), nearest)) nearest = Constant(GP4_GLOBAL(float, 0x005f0a50));  // 50
        end = (Constant(GP4_GLOBAL(float, 0x005f0428)) - ext_f32(g_haze)) * end + ext_f32(g_haze) * nearest;
        g_end = gp4::x87::narrow_f32(end);
    }
    GP4_GLOBAL(float, 0x00a5328c) = gp4::x87::narrow_f32(end);
    GP4_GLOBAL(uint32_t, 0x00a51f98) = GP4_GLOBAL(uint32_t, 0x006459cc);
    if (GP4_GLOBAL(uint32_t, 0x00a6633c) != 0) {
        Queue(kFogTableMode, kLinear);
        Queue(kFogColour, GP4_GLOBAL(uint32_t, 0x006459c4));
        Queue(kFogStart, GP4_GLOBAL(uint32_t, 0x006459cc));
        Queue(kFogEnd, GP4_GLOBAL(uint32_t, 0x006459d0));
        Queue(kRangeFog, 0);
        Queue(kFogEnable, 1);
    } else {
        Queue(kRangeFog, 0);
        Queue(kFogEnable, 0);
    }
}

// FUNCTION: GP4 0x00498f10
void __cdecl Render_SetupFog(float visibility, uint32_t colour) { SetFog(visibility, colour); }
GP4_IMPL(0x00498f10, Render_SetupFog, "cdecl(f32[0..1], u32) -> void; gfields={0x00a51fb4:f32[100..5000], 0x00a6e21c:u8{=0x80,0x40,0}, 0x00a53a70:f32{=0.0,0.25,0.9,1.0}, 0x00a6633c:u32{=0,1}}; model=0x44d290")

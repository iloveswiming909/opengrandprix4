#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Sub_00a53aa0 {
    uint8_t  pad00[0x10];
    uint32_t v10;
    uint32_t v14;
    uint32_t v18;
    uint32_t v1c;
};
struct WeatherManager {
    uint8_t pad00[0x1c];
    float   v1c;
    float   v20;
};
struct TrackModel {
    uint8_t pad00[0x280];
    float   v280;
    float   v284;
    uint8_t pad288[4];
    float   v28c;
    float   v290;
};
#pragma pack(pop)

// FUNCTION: GP4 0x00499fc0
void __cdecl FUN_00499fc0() {
    using namespace gp4::x87;

    Sub_00a53aa0* sub = reinterpret_cast<Sub_00a53aa0*>(GP4_GLOBAL(uint32_t, 0x00a53aa0));
    WeatherManager* wm = reinterpret_cast<WeatherManager*>(GP4_GLOBAL(uint32_t, 0x00a53348));
    TrackModel* tm = reinterpret_cast<TrackModel*>(GP4_GLOBAL(uint32_t, 0x00a512b4));

    float l10 = 0.0f;
    if (sub->v10 != 0) l10 = static_cast<float>(sub->v10);

    Ext f2 = ext_f32(GP4_GLOBAL(float, 0x005f0420));
    if (sub->v14 != 0 && sub->v14 < 100u)
        f2 = ext_i64(static_cast<int64_t>(sub->v14)) * ext_f32(GP4_GLOBAL(float, 0x005f04e4));

    Ext f3 = ext_f32(GP4_GLOBAL(float, 0x005f0428))
           - (ext_f32(wm->v1c) + ext_f32(wm->v20));
    {
        const Ext c = ext_f32(GP4_GLOBAL(float, 0x005f06b4));
        if ((fcom(c, f3) & 0x4100u) == 0) f3 = c;
    }

    const Ext a = ext_f32(GP4_GLOBAL(float, 0x005f0424));
    const Ext b = ext_f32(GP4_GLOBAL(float, 0x00a64e6c));
    const Ext m = ((fcom(a, b) & 0x4100u) != 0) ? b : a;

    Ext v;
    {
        const Ext c = ext_f32(GP4_GLOBAL(float, 0x005f0a74));
        const Ext p = m * f3 * ext_f32(l10);
        const uint16_t bits = fcom(p, c) & 0x500u;
        if (bits == 0 || bits == 0x500) v = p;
        else v = c;
    }
    if (GP4_GLOBAL(uint8_t, 0x00a5630a) != 0) v = ext_f32(GP4_GLOBAL(float, 0x005f0a70));

    tm->v28c = narrow_f32(v);
    tm->v290 = narrow_f32(f2);
    tm->v280 = narrow_f32(ext_i64(static_cast<int64_t>(sub->v18))
                          * ext_f32(GP4_GLOBAL(float, 0x005f04e4)));
    tm->v284 = narrow_f32(ext_i64(static_cast<int64_t>(sub->v1c)));
}
GP4_IMPL(0x00499fc0, FUN_00499fc0,
         "cdecl() -> void; "
         "gfields={0x00a53aa0:ptr[0x20]:{0x10:u32[0..100000], 0x14:u32[0..200], "
         "0x18:u32[0..100000], 0x1c:u32[0..100000]}, "
         "0x00a53348:ptr[0x24]:{0x1c:f32[-8..8], 0x20:f32[-8..8]}, "
         "0x00a512b4:ptr[0x2a0]:bytes, 0x00a64e6c:f32[-16..16], 0x00a5630a:u8{=0,1}}")

#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0958 GP4_GLOBAL(float, 0x005f0958)
#define DAT_005f0a40 GP4_GLOBAL(float, 0x005f0a40)
#define DAT_005f0e8c GP4_GLOBAL(float, 0x005f0e8c)
#define DAT_005f0eac GP4_GLOBAL(float, 0x005f0eac)
#define DAT_005f0f5c GP4_GLOBAL(float, 0x005f0f5c)

static uint32_t fbits_4d7920(float f) { union { float f; uint32_t u; } v; v.f = f; return v.u; }

// Calls a one-f32-argument x87 helper (0x005a79f0 sin, 0x005a7a00 cos) and returns its result
// at the original's full 80-bit precision: the callee's st0 survives gp4_call_regs_cdecl and a
// second call to 0x005a7a00 (an address the original also calls) pushes one level, so
// st_xout[1] is the preserved value (same trick as 0x005aa660).
static gp4::x87::Ext call_f32_ext_4d7920(uint32_t addr, float arg) {
    gp4::Regs c = {};
    const uint32_t a[1] = {fbits_4d7920(arg)};
    gp4::call_regs_cdecl(addr, c, a);
    gp4::Regs cap = {};
    cap.st_out = 2;
    gp4::call_regs(0x005a7a00, cap);
    return gp4::x87::out_st(cap, 1);
}

// Updates the sound driver (object at +0x238, a CAAudioDriverDX8EAX with vtable 0x005f9c80)
// from the record block at +0x258: record `blk[0x74+idx]` supplies a 6-float base vector at
// +0xbc..+0xd0 of its 0xc0-byte record, the word at +0x34+idx*2 is a heading angle and the
// dword at +0x14+idx*4 selects the mode: 0 = record axes, 0x80 = three indexed floats,
// 0xa0/0xb0 = yaw+180 table lookup, 0xc0 = per-submode offset+scale. The computed triples go
// to vtable slots 0xf8/0x100/0x108 (listener set-position/velocity/orientation), or into the
// pending-entry stores at 0x110/0x114/0x118 when idx != 0 and the flag at +0x86 is clear.
// FUNCTION: GP4 0x004d7920
void __fastcall GPAudio_UpdateListener3D(uint8_t* self, void* /*edx*/, uint32_t arg) {
    using namespace gp4::x87;
    gp4::cdecl_<0x005ae990, void>();
    uint8_t* blk = *reinterpret_cast<uint8_t**>(self + 0x258);
    const uint32_t idx = arg & 0xff;
    uint8_t* rp = blk + static_cast<int32_t>(*reinterpret_cast<int8_t*>(blk + 0x74 + idx)) * 0xc0;
    const float R0 = *reinterpret_cast<float*>(rp + 0xbc);
    const float R1 = narrow_f32(ext_f32(*reinterpret_cast<float*>(rp + 0xc0)));
    const float R2 = *reinterpret_cast<float*>(rp + 0xc4);
    const float R3 = *reinterpret_cast<float*>(rp + 0xc8);
    const float R4 = *reinterpret_cast<float*>(rp + 0xcc);
    const float R5 = *reinterpret_cast<float*>(rp + 0xd0);
    const int32_t ang16 = *reinterpret_cast<int16_t*>(blk + 0x34 + idx * 2);
    const float angle = narrow_f32(ext_i32(ang16) * ext_f32(DAT_005f0eac));
    const uint32_t mode = *reinterpret_cast<uint32_t*>(blk + 0x14 + idx * 4);
    float S18 = 0, S1c = 0, S20 = 0, S24 = 0, S28 = 0, S2c = 0, S30 = 0, S34 = 0, S38 = 0;
    if (mode == 0 || mode == 0x80) {
        if (mode == 0) {
            S20 = narrow_f32(ext_f32(R0));
            S1c = narrow_f32(ext_f32(R1));
            S18 = narrow_f32(ext_f32(R2));
            S2c = R3; S28 = R4; S24 = R5;
        } else {
            S20 = narrow_f32(ext_f32(*reinterpret_cast<float*>(blk + 0x1c + idx * 4)));
            S1c = narrow_f32(ext_f32(*reinterpret_cast<float*>(blk + 0x24 + idx * 4)));
            S18 = narrow_f32(ext_f32(*reinterpret_cast<float*>(blk + 0x2c + idx * 4)));
        }
        const float a2 = narrow_f32(ext_f32(angle) * ext_f32(DAT_005f0f5c));
        S38 = narrow_f32(call_f32_ext_4d7920(0x005a79f0, a2));
        S34 = narrow_f32(call_f32_ext_4d7920(0x005a7a00, a2));
        S30 = 1.0f;
    } else if (mode == 0xa0 || mode == 0xb0) {
        const float a1 = narrow_f32((ext_f32(angle) + ext_f32(DAT_005f0a40)) * ext_f32(DAT_005f0e8c));
        S20 = narrow_f32(call_f32_ext_4d7920(0x005a79f0, a1) * ext_f32(DAT_005f0958) + ext_f32(R0));
        S1c = narrow_f32(ext_f32(R1));
        S18 = narrow_f32(call_f32_ext_4d7920(0x005a7a00, a1) * ext_f32(DAT_005f0958) + ext_f32(R2));
        S2c = R3; S28 = R4; S24 = R5;
        const float a2 = narrow_f32(ext_f32(angle) * ext_f32(DAT_005f0f5c));
        S38 = narrow_f32(call_f32_ext_4d7920(0x005a79f0, a2));
        S34 = narrow_f32(call_f32_ext_4d7920(0x005a7a00, a2));
        S30 = 1.0f;
    } else if (mode == 0xc0) {
        int32_t off = 0;
        float param = 0.0f;
        switch (*reinterpret_cast<int16_t*>(blk + 0x3c + idx * 2)) {
        case 1:  param = 1.0f;   off = 0xb4; break;
        case 2:
        case 6:  param = 0.5f;   off = 0x5a; break;
        case 3:  param = 0.5f;   off = 0x78; break;
        case 4:
        case 8:  param = 0.5f;   off = -0x5a; break;
        case 5:  param = 1.0f;   off = 0; break;
        case 7:  param = 0.5f;   off = -0x78; break;
        case 9:  param = 0.125f; off = 0; break;
        case 10: param = 1.0f;   off = 0x14; break;
        case 11: param = 0.25f;  off = 0xb4; break;
        }
        const float oa = narrow_f32((ext_i32(off) + ext_f32(angle)) * ext_f32(DAT_005f0e8c));
        S20 = narrow_f32(call_f32_ext_4d7920(0x005a79f0, oa) * ext_f32(param) + ext_f32(R0));
        S1c = narrow_f32(ext_f32(R1));
        S18 = narrow_f32(call_f32_ext_4d7920(0x005a7a00, oa) * ext_f32(param) + ext_f32(R2));
        S2c = R3; S28 = R4; S24 = R5;
        const float a2 = narrow_f32(ext_f32(angle) * ext_f32(DAT_005f0f5c));
        S38 = narrow_f32(call_f32_ext_4d7920(0x005a79f0, a2));
        S34 = narrow_f32(call_f32_ext_4d7920(0x005a7a00, a2));
        S30 = 1.0f;
    }
    blk = *reinterpret_cast<uint8_t**>(self + 0x258);
    uint8_t* drv = *reinterpret_cast<uint8_t**>(self + 0x238);
    const uint32_t* vt = *reinterpret_cast<const uint32_t**>(drv);
    gp4::Regs c;
    if (idx != 0 && blk[0x86] == 0) {
        const uint32_t a110[4] = {0, fbits_4d7920(S20), fbits_4d7920(S1c), fbits_4d7920(S18)};
        const uint32_t a114[4] = {0, fbits_4d7920(S2c), fbits_4d7920(S28), fbits_4d7920(S24)};
        const uint32_t a118[7] = {0, fbits_4d7920(S38), 0, fbits_4d7920(S34), 0, fbits_4d7920(S30), 0};
        c = {}; c.ecx = reinterpret_cast<uint32_t>(drv); c.eax = reinterpret_cast<uint32_t>(vt);
        gp4::call_regs_stdcall(vt[0x110 / 4], c, a110);
        c = {}; c.ecx = reinterpret_cast<uint32_t>(drv); c.eax = reinterpret_cast<uint32_t>(vt);
        gp4::call_regs_stdcall(vt[0x114 / 4], c, a114);
        c = {}; c.ecx = reinterpret_cast<uint32_t>(drv); c.eax = reinterpret_cast<uint32_t>(vt);
        gp4::call_regs_stdcall(vt[0x118 / 4], c, a118);
    } else {
        const uint32_t a0f8[3] = {fbits_4d7920(S20), fbits_4d7920(S1c), fbits_4d7920(S18)};
        const uint32_t a100[3] = {fbits_4d7920(S2c), fbits_4d7920(S28), fbits_4d7920(S24)};
        const uint32_t a108[6] = {fbits_4d7920(S38), 0, fbits_4d7920(S34), 0, fbits_4d7920(S30), 0};
        c = {}; c.ecx = reinterpret_cast<uint32_t>(drv); c.eax = reinterpret_cast<uint32_t>(vt);
        gp4::call_regs_stdcall(vt[0xf8 / 4], c, a0f8);
        c = {}; c.ecx = reinterpret_cast<uint32_t>(drv); c.eax = reinterpret_cast<uint32_t>(vt);
        gp4::call_regs_stdcall(vt[0x100 / 4], c, a100);
        c = {}; c.ecx = reinterpret_cast<uint32_t>(drv); c.eax = reinterpret_cast<uint32_t>(vt);
        gp4::call_regs_stdcall(vt[0x108 / 4], c, a108);
    }
}
GP4_IMPL(0x004d7920, GPAudio_UpdateListener3D, "thiscall(ptr[0x260]:{*bytes, 0x238:ptr[0x290]:{*bytes, 0:u32{=0x005f9c80}, 0x4c:i32{=0,4}, 0x1d0:nptr[16]:com=IDirectSound3DListener, 0x264:i32}, 0x258:ptr[0x320]:{*bytes, 0x14*2/4:u32{0,0x80,0xa0,0xb0,0xc0,0x40,0x1000}, 0x1c*9/4:f32[-1000..1000], 0x34*4/2:i16[-720..720], 0x3c*4/2:i16[0..12], 0x74*4/1:u8{=0,1,2,3}, 0x86:u8{=0,1}, 0xbc*6/4:f32[-1000..1000], 0x17c*6/4:f32[-1000..1000], 0x23c*6/4:f32[-1000..1000], 0x2fc*6/4:f32[-1000..1000]}}, u32{=0,1,2,3}) -> void")

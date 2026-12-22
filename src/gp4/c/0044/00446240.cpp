#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f042c GP4_GLOBAL(float, 0x005f042c)

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::fchs;
using gp4::x87::fptan;
using gp4::x87::fsin;
using gp4::x87::narrow_f32;

static __declspec(noinline) Ext Call_005da930(const Ext& v) {
    gp4::Regs r = {};
    r.st_in = 1;
    r.st_out = 1;
    gp4::x87::set_in_st(r, 0, v);
    gp4::call_regs(0x005da930, r);
    return gp4::x87::out_st(r, 0);
}

static __declspec(noinline) float AngleBetweenPlanes(const float* a, const float* b) {
    Ext d = ext_f32(a[2]) * ext_f32(b[2]);
    d = d + ext_f32(a[1]) * ext_f32(b[1]);
    d = d + ext_f32(a[0]) * ext_f32(b[0]);
    return narrow_f32(ext_f32(DAT_005f042c) - Call_005da930(d));
}

static __declspec(noinline) void ProjectionValues(const float* b, float* t, float* u) {
    const Ext q = fchs(ext_f32(b[14]) / ext_f32(b[10]));
    *t = narrow_f32(q);
    *u = narrow_f32((q * ext_f32(b[10])) /
        (ext_f32(b[10]) - ext_f32(DAT_005f0428)));
}

static __declspec(noinline) void TangentVector(float xangle, float yangle, float* out) {
    out[0] = narrow_f32(fptan(ext_f32(xangle) * ext_f32(DAT_005f0424)));
    out[1] = narrow_f32(fptan(ext_f32(yangle) * ext_f32(DAT_005f0424)));
    out[2] = 1.0f;
}

static __declspec(noinline) void AngleSinTan(float v, float* out) {
    const Ext angle = Call_005da930(ext_f32(v));
    out[0] = narrow_f32(fsin(angle));
    out[1] = narrow_f32(fptan(angle));
}

static __declspec(noinline) int Body_00446240(float* out, float* a, float* b) {
    if (out == nullptr) return 0;

    union {
        uint8_t bytes[0xcc];
        float f[0x33];
    } frame;
    float* const L = frame.f;
    float* const m = L + 10;
    gp4::stdcall_<0x0055c3ee, float*>(m, a, b);

    out[4] = -(m[0] + m[3]);
    out[5] = -(m[4] + m[7]);
    out[6] = -(m[8] + m[11]);
    out[7] = -(m[12] + m[15]);
    gp4::stdcall_<0x0055e1c5, float*>(out + 4, out + 4);

    out[8] = -(m[3] - m[0]);
    out[9] = -(m[7] - m[4]);
    out[10] = -(m[11] - m[8]);
    out[11] = -(m[15] - m[12]);
    gp4::stdcall_<0x0055e1c5, float*>(out + 8, out + 8);

    out[12] = -(m[3] - m[1]);
    out[13] = -(m[7] - m[5]);
    out[14] = -(m[11] - m[9]);
    out[15] = -(m[15] - m[13]);
    gp4::stdcall_<0x0055e1c5, float*>(out + 12, out + 12);

    out[16] = -(m[1] + m[3]);
    out[17] = -(m[5] + m[7]);
    out[18] = -(m[9] + m[11]);
    out[19] = -(m[13] + m[15]);
    gp4::stdcall_<0x0055e1c5, float*>(out + 16, out + 16);

    out[0] = -m[2];
    out[1] = -m[6];
    out[2] = -m[10];
    out[3] = -m[14];
    gp4::stdcall_<0x0055e1c5, float*>(out, out);

    out[20] = -(m[3] - m[2]);
    out[21] = -(m[7] - m[6]);
    out[22] = -(m[11] - m[10]);
    out[23] = -(m[15] - m[14]);
    gp4::stdcall_<0x0055e1c5, float*>(out + 20, out + 20);

    for (int i = 0; i < 6; ++i) {
        gp4::cdecl_<0x00446160, void>(out + i * 4,
            reinterpret_cast<uint32_t*>(out) + 0x18 + i * 2);
    }

    L[0] = AngleBetweenPlanes(out + 8, out + 4);
    L[9] = AngleBetweenPlanes(out + 16, out + 12);
    ProjectionValues(b, L + 1, L + 2);

    float* const inv = L + 32;
    gp4::stdcall_<0x0055c8fa, float*>(inv, (float*)nullptr, a);

    float* const v = L + 26;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    gp4::stdcall_<0x0055bdef, float*>(out + 0x2b, v, inv);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 1.0f;
    gp4::stdcall_<0x0055be02, float*>(out + 0x2e, v, inv);
    gp4::stdcall_<0x0055bad9, float*>(out + 0x2e, out + 0x2e);

    out[0x24] = L[0];
    out[0x25] = L[9];
    out[0x26] = L[1];
    out[0x27] = L[2];

    float* const t = L + 29;
    TangentVector(L[0], L[9], t);
    gp4::stdcall_<0x0055bad9, float*>(t, t);

    L[2] = (t[1] + t[0]) * DAT_005f0420 + t[2];
    out[0x28] = L[2];
    AngleSinTan(L[2], out + 0x29);
    return 0;
}
// FUNCTION: GP4 0x00446240
void __cdecl ViewFrustum_BuildFromViewProj(gp4::Regs* r) {
    float* const out = GP4_REGS_ARG(0, float*);
    float* const a = GP4_REGS_ARG(1, float*);
    float* const b = GP4_REGS_ARG(2, float*);
    r->eax = static_cast<uint32_t>(Body_00446240(out, a, b));
    GP4_WRITE_REGS_ARG(0, uint32_t, reinterpret_cast<uint32_t>(out));
    GP4_WRITE_REGS_ARG(1, uint32_t, reinterpret_cast<uint32_t>(a));
    GP4_WRITE_REGS_ARG(2, uint32_t, reinterpret_cast<uint32_t>(b));
}
GP4_IMPL(0x00446240, ViewFrustum_BuildFromViewProj,
    "regs(arg0:nptr[0xd0]:bytes, arg1:ptr[0x40]:f32[-2..2], arg2:ptr[0x40]:f32[-2..2]) -> (eax)")
// regs-adapter entry after #172 hint: the dispatched callee's scratch must not reach
// the caller-owned arg slots; the original leaves them untouched, so they are restored.

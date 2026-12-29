#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::narrow_f32;
using gp4::x87::fsqrt;
using gp4::x87::fsin;
using gp4::x87::fcos;
using gp4::x87::fchs;
using gp4::x87::fcom;

#pragma pack(push, 1)
struct Unknown_004e2100_seg {
    int32_t Unknown00;
    int32_t Count04;        // number of vertices
    int32_t Unknown08;
    float*  Pts0c;          // vertex xy pairs
};
struct Unknown_004e2100 {
    int32_t Unknown00;
    float*  Pos04;          // +4:  positions out (xy records)
    float*  Dir08;          // +8:  directions out (xy records)
    int32_t Count0c;        // +0xc: records written
    uint8_t Unknown10[0x10];
    Unknown_004e2100_seg* Seg20;
};
#pragma pack(pop)

static const float PI_F = 3.14159274f;   // 0x40490fdb literal in the original

#define G_ZERO  GP4_GLOBAL(float, 0x005f0420)
#define G_ONE   GP4_GLOBAL(float, 0x005f0428)
#define G_STEPN GP4_GLOBAL(float, 0x005f042c)
#define G_HI    GP4_GLOBAL(float, 0x005f0638)
#define G_NEG1  GP4_GLOBAL(float, 0x005f06b0)
#define G_2PI   GP4_GLOBAL(float, 0x005f084c)
#define G_LO    GP4_GLOBAL(float, 0x005f0f78)
#define G_RAD   GP4_GLOBAL(float, 0x006627f0)
#define G_STEPD GP4_GLOBAL(float, 0x006627f4)
#define G_EXT   GP4_GLOBAL(float, 0x006627f8)

// FNSTSW decoding as the original does it: sw carries C3=0x4000 C2=0x0400 C0=0x0100.
static inline bool sw_le(uint16_t sw)  { return (sw & 0x4100u) != 0u; }                  // and eax,0x4100; jne
static inline bool sw_gt(uint16_t sw)  { return (sw & 0x4100u) == 0u; }                  // and eax,0x4100; je
static inline bool sw_jp(uint16_t sw)  { const uint32_t m = (sw >> 8) & 5u; return m == 0u || m == 5u; }
static inline bool sw_jnp(uint16_t sw) { return !sw_jp(sw); }

// GP4 0x005da930 (excluded): st0 -> st0 angle routine (acos-like).
static Ext call_5da930(Ext v) {
    gp4::Regs r = {};
    gp4::x87::set_in_st(r, 0, v);
    r.st_in = 1;
    r.st_out = 1;
    gp4::call_regs(0x005da930, r);
    return gp4::x87::out_st(r, 0);
}

// FUNCTION: GP4 0x004e2100
int __fastcall FUN_004e2100(Unknown_004e2100* self, void* /*edx*/,
                            float a1, float a2, float a3, float a4)
{
    Unknown_004e2100_seg* seg = self->Seg20;
    const float* p = seg->Pts0c;
    const int count = seg->Count04;
    float* pos = self->Pos04;
    float* dir = self->Dir08;
    int edi = 0;
    int i = 1;

    pos[0] = p[0];
    pos[1] = p[1];
    const Ext d0 = ext_f32(p[2]) - ext_f32(p[0]);
    const Ext d1 = ext_f32(p[3]) - ext_f32(p[1]);
    const Ext sc0 = ext_f32(G_ONE) / fsqrt(d1 * d1 + d0 * d0);
    const float nx0 = narrow_f32(sc0 * d0);
    const float ny0 = narrow_f32(sc0 * d1);
    const float step = narrow_f32(ext_f32(G_STEPN) / ext_f32(G_STEPD));
    const Ext dot = ext_f32(nx0) * ext_f32(a1) + ext_f32(ny0) * ext_f32(a2);
    float slot14 = narrow_f32(dot);
    if (sw_gt(fcom(dot, ext_f32(G_HI)))) {
        dir[0] = a1;
        dir[1] = a2;
        edi = 1;
    } else {
        float slot20;
        if (gp4::cdecl_<0x005dde06, int>((double)slot14) != 0) {
            slot14 = 1.0f;
            slot20 = narrow_f32(ext_f32(ny0) * ext_f32(a1) - ext_f32(a2) * ext_f32(nx0));
        } else if (sw_jp(fcom(ext_f32(slot14), ext_f32(G_LO)))) {
            // slot14 keeps dot's f32 value
            slot20 = narrow_f32(ext_f32(ny0) * ext_f32(a1) - ext_f32(a2) * ext_f32(nx0));
        } else {
            slot14 = -1.0f;
            slot20 = 0.0f;
        }
        float a2c = a2;
        if (sw_gt(fcom(ext_f32(a2), ext_f32(G_ONE)))) a2c = 1.0f;
        else if (!sw_jp(fcom(ext_f32(a2), ext_f32(G_NEG1)))) a2c = -1.0f;
        const float ang1 = narrow_f32(call_5da930(ext_f32(slot14)));
        Ext ang2 = call_5da930(ext_f32(a2c));
        const uint16_t swCross = fcom(ext_f32(slot20), ext_f32(G_ZERO));
        const uint16_t swA1 = fcom(ext_f32(a1), ext_f32(G_ZERO));
        if (sw_jp(swCross)) {
            // cross >= 0: right-hand arc, angle descends
            if (!sw_jp(swA1)) ang2 = fchs(ang2);
            const float cx = narrow_f32(ext_f32(p[0]) - ext_f32(G_RAD) * ext_f32(a2));
            const float cy = narrow_f32(ext_f32(G_RAD) * ext_f32(a1) + ext_f32(p[1]));
            const float start = narrow_f32(ang2);
            const float limit = narrow_f32(ang2 - ext_f32(ang1));
            if (sw_gt(fcom(ang2, ext_f32(limit)))) {
                const Ext stepE = ext_f32(step), limE = ext_f32(limit);
                const Ext cxE = ext_f32(cx), cyE = ext_f32(cy), radE = ext_f32(G_RAD);
                Ext ang = ext_f32(start);
                do {
                    Ext asn, acs; gp4::x87::fsincos(ang, &asn, &acs);
                    dir[edi * 2] = narrow_f32(asn);
                    dir[edi * 2 + 1] = narrow_f32(acs);
                    const float af = narrow_f32(ext_f32(dir[edi * 2 + 1]) * radE);
                    const float as2 = narrow_f32(fchs(ext_f32(dir[edi * 2])) * radE);
                    pos[edi * 2] = narrow_f32(ext_f32(af) + cxE);
                    pos[edi * 2 + 1] = narrow_f32(ext_f32(as2) + cyE);
                    edi++;
                    ang = ang - stepE;
                } while (sw_gt(fcom(ang, limE)));
            }
        } else {
            // cross < 0: left-hand arc, angle ascends
            if (!sw_jp(swA1)) ang2 = fchs(ang2);
            if (sw_gt(fcom(ext_f32(ang1) + ang2, ext_f32(G_2PI))))
                ang2 = ang2 - ext_f32(G_2PI);
            const float cx = narrow_f32(ext_f32(G_RAD) * ext_f32(a2) + ext_f32(p[0]));
            const float cy = narrow_f32(fchs(ext_f32(G_RAD) * ext_f32(a1)) + ext_f32(p[1]));
            const float start = narrow_f32(ang2);
            const float limit = narrow_f32(ext_f32(ang1) + ang2);
            if (sw_jnp(fcom(ang2, ext_f32(limit)))) {
                const Ext stepE = ext_f32(step), limE = ext_f32(limit);
                const Ext cxE = ext_f32(cx), cyE = ext_f32(cy), radE = ext_f32(G_RAD);
                Ext ang = ext_f32(start);
                do {
                    Ext asn, acs; gp4::x87::fsincos(ang, &asn, &acs);
                    dir[edi * 2] = narrow_f32(asn);
                    dir[edi * 2 + 1] = narrow_f32(acs);
                    const float af = narrow_f32(fchs(ext_f32(dir[edi * 2 + 1])) * radE);
                    const float as2 = narrow_f32(ext_f32(dir[edi * 2]) * radE);
                    pos[edi * 2] = narrow_f32(cxE + ext_f32(af));
                    pos[edi * 2 + 1] = narrow_f32(cyE + ext_f32(as2));
                    edi++;
                    ang = ang + stepE;
                } while (sw_jnp(fcom(ang, limE)));
            }
        }
    }

    float prevAy = pos[edi * 2 - 1];
    Ext prevAx = ext_f32(pos[edi * 2 - 2]);
    if (count > 1) {
        const float* q = p + 3;        // &pt[1].y
        do {
            const Ext dx = ext_f32(q[-1]) - prevAx;
            const Ext dy = ext_f32(q[0]) - ext_f32(prevAy);
            const Ext sc = ext_f32(G_ONE) / fsqrt(dy * dy + dx * dx);
            const float nx = narrow_f32(sc * dx);
            const float ny = narrow_f32(sc * dy);
            Ext t0, t1;
            if (i == count - 1) {
                t0 = ext_f32(a3);
                t1 = ext_f32(a4);
            } else {
                const Ext ndx = ext_f32(q[1]) - ext_f32(q[-1]);
                const Ext ndy = ext_f32(q[2]) - ext_f32(q[0]);
                const float ndy_f = narrow_f32(ndy);
                const Ext nlen = fsqrt(ndy * ext_f32(ndy_f) + ndx * ndx);
                const float nsc = narrow_f32(ext_f32(G_ONE) / nlen);
                t0 = ndx * ext_f32(nsc);
                t1 = ext_f32(nsc) * ext_f32(ndy_f);
            }
            const float t1_f = narrow_f32(t1);            // [0x64] / [0x28]
            const float neg_nx = narrow_f32(fchs(ext_f32(nx)));                     // [0x4c]
            const Ext neg_t0 = fchs(t0);
            const Ext tlen = fsqrt(ext_f32(t1_f) * ext_f32(t1_f) + neg_t0 * neg_t0);
            const Ext nlen = fsqrt(ext_f32(neg_nx) * ext_f32(neg_nx) + ext_f32(ny) * ext_f32(ny));
            const Ext dt = ext_f32(neg_nx) * neg_t0 + ext_f32(t1_f) * ext_f32(ny);
            const Ext s = (dt / (nlen * tlen)) * tlen;   // fdivrp: st(1) = st(0)/st(1)
            const Ext ny_s = ext_f32(ny) * s;
            const float m84 = narrow_f32(s * ext_f32(neg_nx));
            const Ext k1 = ext_f32(t1_f) - ny_s;
            const Ext k0 = neg_t0 - ext_f32(m84);
            const float klen = narrow_f32(fsqrt(k0 * k0 + k1 * k1));
            const Ext ks = ext_f32(G_ONE) / ext_f32(klen);
            const float u1 = narrow_f32(ks * k1);
            const float u0 = narrow_f32(ks * k0);
            const Ext ulen = fsqrt(ext_f32(u0) * ext_f32(u0) + ext_f32(u1) * ext_f32(u1));
            const Ext nlen2 = fsqrt(ext_f32(nx) * ext_f32(nx) + ext_f32(ny) * ext_f32(ny));
            const float pu = narrow_f32(ulen * nlen2);
            const Ext s2 = (ext_f32(u0) * ext_f32(ny) + ext_f32(u1) * ext_f32(nx)) / ext_f32(pu);
            const bool dl = !sw_gt(fcom(s2, ext_f32(G_ZERO)));   // dl = 1 when s2 <= 0

            float cx, cy;
            if (!dl) {
                // centre = pt + R*(-t1, t0)
                cx = narrow_f32(fchs(ext_f32(t1_f)) * ext_f32(G_RAD) + ext_f32(q[-1]));
                cy = narrow_f32(ext_f32(narrow_f32(t0 * ext_f32(G_RAD))) + ext_f32(q[0]));
            } else {
                // centre = pt + R*(t1, -t0)
                cx = narrow_f32(ext_f32(t1_f) * ext_f32(G_RAD) + ext_f32(q[-1]));
                cy = narrow_f32(ext_f32(narrow_f32(neg_t0 * ext_f32(G_RAD))) + ext_f32(q[0]));
            }
            const float ddx = narrow_f32(ext_f32(q[-1]) - ext_f32(cx));   // [0x50]
            const Ext ddy_e = ext_f32(q[0]) - ext_f32(cy);
            const float ddy = narrow_f32(ddy_e);                        // [0x54]
            const Ext sc2 = ext_f32(G_ONE) / fsqrt(ddy_e * ext_f32(ddy) + ext_f32(ddx) * ext_f32(ddx));
            const float nx2 = narrow_f32(ext_f32(ddx) * sc2);
            const float ny2 = narrow_f32(sc2 * ext_f32(ddy));

            float am, start, limit;
            Ext a2e;
            if (dl) {
                // w = (-ny, nx)
                const float w0 = narrow_f32(fchs(ext_f32(ny))), w1 = nx;
                edi++;
                const float px = narrow_f32(ext_f32(w0) * ext_f32(G_RAD) + ext_f32(cx));
                const Ext q0 = prevAx - ext_f32(px);
                const Ext py_e = ext_f32(w1) * ext_f32(G_RAD) + ext_f32(cy);
                const Ext q1 = ext_f32(prevAy) - py_e;
                const Ext sc3 = ext_f32(G_ONE) / fsqrt(q1 * q1 + q0 * q0);
                const float nx3 = narrow_f32(sc3 * q0);
                const Ext ny3 = sc3 * q1;
                pos[(edi - 1) * 2] = narrow_f32(ext_f32(nx3) * ext_f32(G_EXT) + ext_f32(px));
                const Ext py2 = ext_f32(w1) * ext_f32(G_RAD) + ext_f32(cy);
                pos[(edi - 1) * 2 + 1] = narrow_f32(ny3 * ext_f32(G_EXT) + py2);
                dir[(edi - 1) * 2] = narrow_f32(fchs(ext_f32(nx3)));
                dir[(edi - 1) * 2 + 1] = narrow_f32(fchs(ny3));
                const Ext e1 = ext_f32(ny2) * ext_f32(w1) + ext_f32(nx2) * ext_f32(w0);
                const float e1_f = narrow_f32(e1);
                if (sw_gt(fcom(e1, ext_f32(G_HI)))) am = 0.0f;
                else if (!sw_jp(fcom(ext_f32(e1_f), ext_f32(G_LO)))) am = PI_F;
                else {
                    // only a computed angle is reflected; the clamped 0 and pi skip this test
                    am = narrow_f32(call_5da930(ext_f32(e1_f)));
                    const Ext nn2 = ext_f32(ny2) * ext_f32(w0) - ext_f32(nx2) * ext_f32(w1);
                    if (sw_gt(fcom(nn2, ext_f32(G_ZERO)))) am = narrow_f32(fchs(ext_f32(am)) + ext_f32(G_2PI));
                }
                if (sw_le(fcom(ext_f32(w1), ext_f32(G_HI)))) {
                    a2e = call_5da930(ext_f32(w1));
                    if (!sw_jp(fcom(ext_f32(w0), ext_f32(G_ZERO))))
                        a2e = fchs(a2e) + ext_f32(G_2PI);
                } else {
                    a2e = ext_f32(G_ZERO);
                }
                if (sw_gt(fcom(ext_f32(am) + a2e, ext_f32(G_2PI))))
                    a2e = a2e - ext_f32(G_2PI);
                start = narrow_f32(a2e);
                limit = narrow_f32(ext_f32(am) + a2e);
                if (sw_jnp(fcom(a2e, ext_f32(limit)))) {
                    const Ext stepE = ext_f32(step), limE = ext_f32(limit);
                    const Ext cxE = ext_f32(cx), cyE = ext_f32(cy), radE = ext_f32(G_RAD);
                    Ext ang = ext_f32(start);
                    do {
                        Ext asn, acs; gp4::x87::fsincos(ang, &asn, &acs);
                        dir[edi * 2] = narrow_f32(acs);
                        dir[edi * 2 + 1] = narrow_f32(fchs(asn));
                        const float af = narrow_f32(fchs(ext_f32(dir[edi * 2 + 1])) * radE);
                        const float as2 = narrow_f32(ext_f32(dir[edi * 2]) * radE);
                        pos[edi * 2] = narrow_f32(cxE + ext_f32(af));
                        pos[edi * 2 + 1] = narrow_f32(cyE + ext_f32(as2));
                        edi++;
                        ang = ang + stepE;
                    } while (sw_jnp(fcom(ang, limE)));
                }
                dir[edi * 2] = ny2;
                dir[edi * 2 + 1] = narrow_f32(fchs(ext_f32(nx2)));
            } else {
                // w' = (ny, -nx)
                edi++;
                const float px = narrow_f32(ext_f32(G_RAD) * ext_f32(ny) + ext_f32(cx));
                const Ext q0 = prevAx - ext_f32(px);
                const Ext py_e = ext_f32(neg_nx) * ext_f32(G_RAD) + ext_f32(cy);
                const Ext q1 = ext_f32(prevAy) - py_e;
                const Ext sc3 = ext_f32(G_ONE) / fsqrt(q1 * q1 + q0 * q0);
                const float nx3 = narrow_f32(sc3 * q0);
                const Ext ny3 = sc3 * q1;
                pos[(edi - 1) * 2] = narrow_f32(ext_f32(nx3) * ext_f32(G_EXT) + ext_f32(px));
                const Ext py2 = ext_f32(neg_nx) * ext_f32(G_RAD) + ext_f32(cy);
                pos[(edi - 1) * 2 + 1] = narrow_f32(ny3 * ext_f32(G_EXT) + py2);
                dir[(edi - 1) * 2] = narrow_f32(fchs(ext_f32(nx3)));
                dir[(edi - 1) * 2 + 1] = narrow_f32(fchs(ny3));
                const Ext e1 = ext_f32(ny2) * ext_f32(neg_nx) + ext_f32(nx2) * ext_f32(ny);
                const float e1_f = narrow_f32(e1);
                if (sw_gt(fcom(e1, ext_f32(G_HI)))) am = 0.0f;
                else if (!sw_jp(fcom(ext_f32(e1_f), ext_f32(G_LO)))) am = PI_F;
                else {
                    // only a computed angle is reflected; the clamped 0 and pi skip this test
                    am = narrow_f32(call_5da930(ext_f32(e1_f)));
                    const Ext dmn = ext_f32(ny2) * ext_f32(ny) - ext_f32(nx2) * ext_f32(neg_nx);
                    if (sw_jnp(fcom(dmn, ext_f32(G_ZERO)))) am = narrow_f32(fchs(ext_f32(am)) + ext_f32(G_2PI));
                }
                if (sw_le(fcom(ext_f32(neg_nx), ext_f32(G_HI)))) {
                    a2e = call_5da930(ext_f32(neg_nx));
                    if (!sw_jp(fcom(ext_f32(ny), ext_f32(G_ZERO))))
                        a2e = fchs(a2e) + ext_f32(G_2PI);
                } else {
                    a2e = ext_f32(G_ZERO);
                }
                start = narrow_f32(a2e);
                limit = narrow_f32(a2e - ext_f32(am));
                if (sw_gt(fcom(a2e, ext_f32(limit)))) {
                    const Ext stepE = ext_f32(step), limE = ext_f32(limit);
                    const Ext cxE = ext_f32(cx), cyE = ext_f32(cy), radE = ext_f32(G_RAD);
                    Ext ang = ext_f32(start);
                    do {
                        Ext asn, acs; gp4::x87::fsincos(ang, &asn, &acs);
                        dir[edi * 2] = narrow_f32(fchs(acs));
                        dir[edi * 2 + 1] = narrow_f32(asn);
                        const float af = narrow_f32(ext_f32(dir[edi * 2 + 1]) * radE);
                        const float as2 = narrow_f32(fchs(ext_f32(dir[edi * 2])) * radE);
                        pos[edi * 2] = narrow_f32(ext_f32(af) + cxE);
                        pos[edi * 2 + 1] = narrow_f32(ext_f32(as2) + cyE);
                        edi++;
                        ang = ang - stepE;
                    } while (sw_gt(fcom(ang, limE)));
                }
                dir[edi * 2] = narrow_f32(fchs(ext_f32(ny2)));
                dir[edi * 2 + 1] = nx2;
            }
            edi++;
            q += 2;
            pos[edi * 2 - 2] = narrow_f32(ext_f32(ddx) + ext_f32(cx));
            pos[edi * 2 - 1] = narrow_f32(ext_f32(ddy) + ext_f32(cy));
            prevAy = pos[edi * 2 - 1];
            prevAx = ext_f32(pos[edi * 2 - 2]);
            i++;
        } while (i < count);
    }
    self->Count0c = edi;
    return i;
}
GP4_IMPL(0x004e2100, FUN_004e2100,
    "thiscall(ptr[0x28]:{0x4:ptr[0x4000]:f32, 0x8:ptr[0x4000]:f32, 0x20:ptr[0x10]:{0x4:i32[1..8], 0xc:ptr[0x80]:f32}}, f32{=-10.0,-2.0,-1.0,-0.7071,-0.5,0.0,0.5,0.7071,1.0,2.0,10.0}, f32{=-10.0,-2.0,-1.0,-0.7071,-0.5,0.0,0.5,0.7071,1.0,2.0,10.0}, f32{=-2.0,-1.0,-0.5,0.0,0.5,1.0,2.0}, f32{=-2.0,-1.0,-0.5,0.0,0.5,1.0,2.0}) -> i32")

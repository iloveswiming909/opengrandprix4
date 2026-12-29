#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec3_491c90 { float x, y, z; };
// 0x18-byte triangle record handed out by FUN_00453ab0 (into DAT_009fb0bc).
struct Tri_491c90 {
    uint16_t i0, i1, i2;
    uint8_t pad_6[6];
    float f0c;
};
struct Obj_491c90 {
    uint8_t pad_0000[0x15c8];
    int32_t f15c8;                    // 0x15c8 fallback value for the slot word
    uint8_t pad_15cc[0x24];
    int32_t f15f0;                    // 0x15f0
    int32_t* f15f4;                   // 0x15f4
    uint8_t pad_15f8[0x8350];
    float* verts;                     // 0x9948 output vertex buffer, 5 floats per record
    int32_t vcount;                   // 0x994c
    int32_t f9950;                    // 0x9950
    int32_t f9954;                    // 0x9954 slot index
};
#pragma pack(pop)

#define SLOT32(self, base) \
    (*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(self) + (base) + (self)->f9954 * 0xc))

// FUNCTION: GP4 0x00491c90
void __fastcall FUN_00491c90(Obj_491c90* self, void* /*edx*/,
    float a0, float a1, float a2,
    float m00, float m01, float m02, float m03,
    float m10, float m11, float m12, float m13,
    float m20, float m21, float m22, float m23,
    float m30, float m31, float m32, float m33,
    float a19, int32_t a20, float a21, float a22, float a23, float a24)
{
    using namespace gp4::x87;

    self->f15f0 = *self->f15f4;
    if (gp4::cdecl_<0x00453630, uint8_t>(a0, a1, a2, 1, a19) == 0) return;

    Vec3_491c90 dir;
    Vec3_491c90 fwd = {0.0f, 0.0f, -1.0f};
    gp4::stdcall_<0x0055bd51, Vec3_491c90*>(&dir, &fwd, &m00);
    dir.y = 0.0f;

    const Ext inv = ext_f32(GP4_GLOBAL(float, 0x005f0428)) /
                    fsqrt(ext_f32(dir.z) * ext_f32(dir.z) + ext_f32(dir.x) * ext_f32(dir.x));
    dir.x = narrow_f32(ext_f32(dir.x) * inv);
    dir.z = narrow_f32(inv * ext_f32(dir.z));
    const Ext ang = fchs(fpatan(ext_f32(dir.x), ext_f32(dir.z)));
    const float sn = narrow_f32(fsin(ang) * ext_f32(GP4_GLOBAL(float, 0x005f0424)));
    const float cs = narrow_f32(fcos(ang) * ext_f32(GP4_GLOBAL(float, 0x005f0424)));

    SLOT32(self, 0x8b40) = (a20 == -1) ? self->f15c8 : a20;
    SLOT32(self, 0x8b38) = self->vcount;

    float pa = 1.0f, pb = 0.0f, refY = 0.0f;
    const uint32_t swEq = fcom(ext_f32(a24), ext_f32(GP4_GLOBAL(float, 0x005f09e8)));
    // jp taken = even parity of C3|C2 -> not an ordered equality
    if (((swEq & 0x4000) != 0) == ((swEq & 0x0400) != 0)) {
        *reinterpret_cast<uint8_t*>(&a20) = 1;
        refY = a24;
        const Ext r = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / ext_f32(a22);
        pa = narrow_f32(ext_f32(a21) * r);
        pb = narrow_f32(r * ext_f32(a23));
    } else {
        *reinterpret_cast<uint8_t*>(&a20) = 0;
    }
    a24 = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0428)) / ext_f32(a19));

    const Ext scale = ext_f32(a24);
    const Ext s0 = ext_f32(GP4_GLOBAL(float, 0x005f0428));
    const Ext s1 = ext_f32(GP4_GLOBAL(float, 0x005f0424));
    const Ext snE = ext_f32(sn), csE = ext_f32(cs);
    const Ext paE = ext_f32(pa), pbE = ext_f32(pb), ryE = ext_f32(refY);
    const uint8_t shear = *reinterpret_cast<uint8_t*>(&a20);

    uint32_t guard = static_cast<uint32_t>(self->vcount) + 3;
    const Tri_491c90* p = reinterpret_cast<const Tri_491c90*>(gp4::cdecl_<0x00453ab0, uint32_t>(0));
    while (p != 0 && (guard & 0xfffff000u) == 0) {
        guard += 3;
        const float* vtab = reinterpret_cast<const float*>(
            static_cast<uintptr_t>(GP4_GLOBAL(uint32_t, 0x009fb0c0)));
        const float* w0 = vtab + p->i0 * 3;
        const float* w1 = vtab + p->i1 * 3;
        const float* w2 = vtab + p->i2 * 3;
        const float x0 = w0[0], y0 = w0[1], z0 = w0[2];
        const float x1 = w1[0], y1 = w1[1], z1 = w1[2];
        const float x2 = w2[0], y2 = w2[1], z2 = w2[2];
        float* buf = self->verts;
        const int c = self->vcount;
        buf[c * 5] = x0;
        buf[self->vcount * 5 + 1] = y0;
        buf[self->vcount * 5 + 2] = z0;
        int t = self->vcount + 1; self->vcount = t;
        buf[t * 5] = x1;
        buf[self->vcount * 5 + 1] = y1;
        buf[self->vcount * 5 + 2] = z1;
        t = self->vcount + 1; self->vcount = t;
        buf[t * 5] = x2;
        buf[self->vcount * 5 + 1] = y2;
        buf[self->vcount * 5 + 2] = z2;
        t = self->vcount + 1; self->vcount = t;

        bool shearPath = false;
        if (shear != 0) {
            const uint32_t swF = fcom(fabs(ext_f32(p->f0c)), ext(GP4_GLOBAL(double, 0x005f0480)));
            shearPath = (swF & 0x100) != 0;
        }
        if (!shearPath) {
            const float xs[3] = {x0, x1, x2};
            const float zs[3] = {z0, z1, z2};
            for (int k = 0; k < 3; k++) {
                const Ext xp = (ext_f32(xs[k]) - ext_f32(a0)) * scale;
                const Ext zp = (ext_f32(zs[k]) - ext_f32(a2)) * scale;
                buf[(c + k) * 5 + 3] = narrow_f32(s0 - ((snE * zp + xp * csE) + s1));
                buf[(c + k) * 5 + 4] = narrow_f32(zp * csE - xp * snE + s1);
            }
        } else {
            // A,B,C and F stay on the x87 stack (extended); D,E and the two
            // stored normal components round-trip through f32 stack slots.
            const Ext ex = ext_f32(x1) - ext_f32(x0);   // A
            const Ext ey = ext_f32(y1) - ext_f32(y0);   // B
            const Ext ez = ext_f32(z1) - ext_f32(z0);   // C
            const float fx = narrow_f32(ext_f32(x2) - ext_f32(x0)); // D
            const float fy = narrow_f32(ext_f32(y2) - ext_f32(y0)); // E
            const Ext fz = ext_f32(z2) - ext_f32(z0);   // F
            const float cx = narrow_f32(fz * ey - ext_f32(fy) * ez);        // F*B - E*C
            const float cy = narrow_f32(fchs(fz * ex - ext_f32(fx) * ez));  // -(F*A - D*C)
            const Ext cz = ex * ext_f32(fy) - ext_f32(fx) * ey;             // A*E - D*B
            const Ext invn = s0 / fsqrt(cz * cz + ext_f32(cy) * ext_f32(cy) + ext_f32(cx) * ext_f32(cx));
            const float nx = narrow_f32(ext_f32(cx) * invn);
            const float ny = narrow_f32(ext_f32(cy) * invn);
            const Ext nz = cz * invn;
            const Ext dot = (nz * ext_f32(a23) + ext_f32(ny) * ext_f32(a22)) +
                            ext_f32(nx) * ext_f32(a21);
            const uint32_t swN = fcom(dot, ext_f32(GP4_GLOBAL(float, 0x005f0420)));
            // ordered dot < 0 keeps -1 (jnp taken: exactly one of C0, C2); otherwise +1
            const int32_t sign = (((swN & 0x100) != 0) != ((swN & 0x400) != 0)) ? -1 : 1;
            *reinterpret_cast<int32_t*>(&a19) = sign;
            const Ext sg = ext_i32(sign);
            const float xs[3] = {x0, x1, x2};
            const float ys[3] = {y0, y1, y2};
            const float zs[3] = {z0, z1, z2};
            for (int k = 0; k < 3; k++) {
                const Ext yp = ext_f32(ys[k]) - ryE;
                const Ext xp = ((paE * yp) * sg + ext_f32(xs[k]) - ext_f32(a0)) * scale;
                const Ext zp = ((pbE * yp) * sg + ext_f32(zs[k]) - ext_f32(a2)) * scale;
                // v2's x component is rounded to f32 through a stack slot
                const Ext xu = (k == 2) ? ext_f32(narrow_f32(xp)) : xp;
                buf[(c + k) * 5 + 3] = narrow_f32(s0 - ((snE * zp + xu * csE) + s1));
                buf[(c + k) * 5 + 4] = narrow_f32(zp * csE - xu * snE + s1);
            }
        }
        p = reinterpret_cast<const Tri_491c90*>(gp4::cdecl_<0x00453ab0, uint32_t>(0));
    }

    SLOT32(self, 0x8b3c) = self->vcount;
    self->f9950 += 1;
    self->f9954 += 1;
}
GP4_IMPL(0x00491c90, FUN_00491c90, "thiscall(ptr[0x9a00]:{*bytes, 0x15f4:ptr[4]:i32, 0x9948:ptr[0x15000]:f32, 0x994c:i32{=0,4,64,0xff7,0xffa}, 0x9954:i32[0..8]}, f32[-41000..41000], f32[-100000..100000], f32[-41000..41000], f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32{=0.5,1.0,2.0,100.0}, i32{=0xffffffff,0x0,0x7,0x1234}, f32, f32{=0.5,1.0,2.0,4.0}, f32, f32{=-1.0,0.0,1.0,2.0,3.5,3.402823466e+38,-3.402823466e+38,1e30,1e6,100000.0,1000.0,100.0,0.001,-1000.0}) -> void; globals=fuzz:i32+layout=mesh_00453330; gfields={0x009fb07c:u32{=0,1,2,3}, 0x009fb054:u32{=0,1}, 0x009fb058:u32{=0}, 0x009fb038:u32{=0,1,2}, 0x009fb070:f32[-100000..100000], 0x009fb078:f32[-100000..100000], 0x009fb074:f32[-100000..100000]}")

#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::ext_one;
using gp4::x87::narrow_f32;
using gp4::x87::fcom;
using gp4::x87::fsqrt;
using gp4::x87::fpatan;
using gp4::x87::fsin;

#pragma pack(push, 1)
struct Obj_004931c0 {
    uint8_t  Pad00[0x4bc];
    uint32_t F4bc;                        // zeroed on entry
    uint32_t F4c0;                        // zeroed on entry
    uint32_t Dim4c4;                      // <- DAT_00a4db88 each call
    uint32_t Dim4c8;                      // <- DAT_00a4db84 each call
    uint32_t F4cc;                        // zeroed on entry
    uint32_t F4d0;                        // <- 0x3f800000 (1.0f)
    IDirect3DVertexBuffer8* Vb4d4;        // locked, filled, unlocked
    uint32_t Count4d8;                    // N: rows = trunc(sqrt(N)), cols = N / rows
};
#pragma pack(pop)

static int32_t Ftol_004931c0(const Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// Locks Vb4d4 and fills it with 6-vertex strips of stride DAT_00a4dbd4: each strip's first
// column writes the {x,y,1,1} headers of all six vertices, then every column writes a uv pair
// at +0x10/+0x14+8k of each of the six rows. A strip ends when the column count reaches
// DAT_00a4db40[i] (cursor advances 6*stride, i++) or the element count runs out.
// FUNCTION: GP4 0x004931c0
int __fastcall CCarDynamicTexture_FillVertexGrid(Obj_004931c0* self, void* /*edx*/, float arg0) {
    const float d420 = GP4_GLOBAL(float, 0x005f0420);
    const float d424 = GP4_GLOBAL(float, 0x005f0424);
    const float d428 = GP4_GLOBAL(float, 0x005f0428);
    const float d570 = GP4_GLOBAL(float, 0x005f0570);
    const float d794 = GP4_GLOBAL(float, 0x005f0794);
    const float d8f0 = GP4_GLOBAL(float, 0x005f08f0);
    const uint32_t s = GP4_GLOBAL(uint32_t, 0x00a4dbd4);

    self->F4bc = 0;
    self->F4c0 = 0;
    self->Dim4c4 = GP4_GLOBAL(uint32_t, 0x00a4db88);
    self->Dim4c8 = GP4_GLOBAL(uint32_t, 0x00a4db84);
    self->F4cc = 0;
    self->F4d0 = 0x3f800000;

    IDirect3DVertexBuffer8* vb = self->Vb4d4;
    uint8_t* cursor = 0;
    const int lockHr = vb->Lock(0, 0, &cursor, 0x2000);
    if (lockHr < 0)
        return lockHr;

    const uint32_t N = self->Count4d8;
    const uint32_t rows = static_cast<uint32_t>(Ftol_004931c0(fsqrt(ext_i32(static_cast<int32_t>(N)))));
    const uint32_t cols = N / rows;

    const float frows = narrow_f32(ext_i64(static_cast<int64_t>(rows)));
    Ext rowsG = ext_i64(static_cast<int64_t>(rows)) * ext_f32(d794);
    const float f48init = narrow_f32(ext_i64(static_cast<int64_t>(cols)) * ext_f32(d794));
    const Ext x = ext_f32(d428) / ext_i64(static_cast<int64_t>(self->Dim4c4));
    const Ext ang = fpatan(x, ext_one());
    const Ext scale = ext_f32(d570) / ext_f32(frows) * ext_f32(d8f0);

    const float argm = arg0 - d424;
    const float fv2 = (fcom(ext_f32(d420), ext_f32(argm)) & 0x4100) ? argm : d420;
    const Ext fv2e = ext_f32(fv2);
    const unsigned sw = fcom(ext_f32(d428), fv2e + fv2e);
    const Ext fv17 = ((sw & 0x500) == 0 || (sw & 0x500) == 0x500) ? fv2e + fv2e : ext_f32(d428);

    const float f1c = narrow_f32(((ext_f32(d428) - fv17) * ext_f32(d424) + ext_f32(d428)) * scale * x);
    const float f20 = narrow_f32(fsin(ang) * x);

    uint32_t remaining = N;
    uint32_t i = 0, k = 0;
    if (rows != 0) {
        uint32_t r = rows;
        do {
            r--;
            Ext f48 = ext_f32(f48init);
            if (cols != 0) {
                const float f2c = narrow_f32(ext_f32(f1c) * rowsG);
                uint32_t j = 0;
                do {
                    const float f3c = narrow_f32(ext_i64(static_cast<int64_t>(self->Dim4c4)));
                    const float f38 = narrow_f32(ext_i64(static_cast<int64_t>(self->Dim4c8)));
                    const float f28 = narrow_f32(ext_f32(f1c) * f48);
                    const Ext f9 = ext_f32(((j ^ r) & 1) ? f20 : d420);
                    if (k == 0) {
                        const float v = narrow_f32(ext_f32(f3c) - ext_f32(d424));
                        const float w = narrow_f32(ext_f32(f38) - ext_f32(d424));
                        *reinterpret_cast<float*>(cursor)           = -0.5f;
                        *reinterpret_cast<float*>(cursor + 4)       = -0.5f;
                        *reinterpret_cast<float*>(cursor + 8)       = 1.0f;
                        *reinterpret_cast<float*>(cursor + 0xc)     = 1.0f;
                        *reinterpret_cast<float*>(cursor + s)       = v;
                        *reinterpret_cast<float*>(cursor + s + 4)   = -0.5f;
                        *reinterpret_cast<float*>(cursor + s + 8)   = 1.0f;
                        *reinterpret_cast<float*>(cursor + s + 0xc) = 1.0f;
                        *reinterpret_cast<float*>(cursor + 2*s)     = v;
                        *reinterpret_cast<float*>(cursor + 2*s + 4) = w;
                        *reinterpret_cast<float*>(cursor + 2*s + 8)   = 1.0f;
                        *reinterpret_cast<float*>(cursor + 2*s + 0xc) = 1.0f;
                        *reinterpret_cast<float*>(cursor + 3*s)     = -0.5f;
                        *reinterpret_cast<float*>(cursor + 3*s + 4) = -0.5f;
                        *reinterpret_cast<float*>(cursor + 3*s + 8)   = 1.0f;
                        *reinterpret_cast<float*>(cursor + 3*s + 0xc) = 1.0f;
                        *reinterpret_cast<float*>(cursor + 4*s)     = v;
                        *reinterpret_cast<float*>(cursor + 4*s + 4) = w;
                        *reinterpret_cast<float*>(cursor + 4*s + 8)   = 1.0f;
                        *reinterpret_cast<float*>(cursor + 4*s + 0xc) = 1.0f;
                        *reinterpret_cast<float*>(cursor + 5*s)     = -0.5f;
                        *reinterpret_cast<float*>(cursor + 5*s + 4) = w;
                        *reinterpret_cast<float*>(cursor + 5*s + 8)   = 1.0f;
                        *reinterpret_cast<float*>(cursor + 5*s + 0xc) = 1.0f;
                    }
                    const Ext c4n = ext_f32(d424) / ext_i64(static_cast<int64_t>(self->Dim4c4));
                    const float f24 = narrow_f32(c4n);
                    const Ext S1 = c4n + f9 + ext_f32(f28);
                    const float f4c = narrow_f32(ext_f32(d428) + S1);
                    const Ext c8n = ext_f32(d424) / ext_i64(static_cast<int64_t>(self->Dim4c8));
                    const Ext S2 = c8n + f9 + ext_f32(f2c);
                    const float f50 = narrow_f32(S2);
                    const Ext f28e = ext_f32(f24) + ext_f32(f28);
                    const float f28n = narrow_f32(f28e);
                    const float f38n = narrow_f32(f28e + ext_f32(d428) - f9);
                    const float f3cn = narrow_f32(S2 + ext_f32(d428));
                    const float f30 = narrow_f32(S1);
                    const Ext t2 = c8n + ext_f32(f2c);
                    const float f24b = narrow_f32(t2);
                    const float f34 = narrow_f32(t2 - f9);
                    const float f28s = narrow_f32(ext_f32(f24b) + ext_f32(d428) - f9);

                    uint8_t* PA = cursor + 8*k + 0x10;
                    *reinterpret_cast<float*>(PA)           = f30;
                    *reinterpret_cast<float*>(PA + 4)       = f34;
                    *reinterpret_cast<float*>(PA + s)       = f4c;
                    *reinterpret_cast<float*>(PA + s + 4)   = f50;
                    *reinterpret_cast<float*>(PA + 2*s)     = f38n;
                    *reinterpret_cast<float*>(PA + 2*s + 4) = f3cn;
                    *reinterpret_cast<float*>(PA + 3*s)     = f30;
                    *reinterpret_cast<float*>(PA + 3*s + 4) = f34;
                    *reinterpret_cast<float*>(PA + 4*s)     = f38n;
                    *reinterpret_cast<float*>(PA + 4*s + 4) = f3cn;
                    *reinterpret_cast<float*>(PA + 5*s)     = narrow_f32(ext_f32(f28n) - f9);
                    *reinterpret_cast<float*>(PA + 5*s + 4) = f28s;

                    k++;
                    remaining--;
                    if (k >= GP4_ARRAY(uint32_t, 0x00a4db40)[i] || remaining == 0) {
                        cursor += 6u * s;
                        i++;
                        k = 0;
                    }
                    f48 = f48 + ext_f32(d428);
                    j++;
                } while (j < cols);
            }
            rowsG = rowsG + ext_f32(d428);
        } while (r != 0);
    }
    return vb->Unlock();
}
GP4_IMPL(0x004931c0, CCarDynamicTexture_FillVertexGrid,
    "thiscall(ptr[0x4e0]:{0x4d4:ptr[16]:com=IDirect3DVertexBuffer8, 0x4d8:u32{=36}}, f32{=-4.0,0.0,0.5,1.0,2.0,4.0,16.0,256.0,1000000.0}) -> i32; gfields={0x00a4db40*37/4:u32[0..4], 0x00a4dbd4:u32{=0x28}}")

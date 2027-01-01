#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_004623a0 { uint8_t Unknown00[0x38]; IDirect3DCubeTexture8* CubeTex38; };
struct Unknown_004623a0_Ctx { uint8_t Unknown00[8]; IDirect3DDevice8* Device08; };
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f06ac GP4_GLOBAL(float, 0x005f06ac)
#define DAT_005f06b0 GP4_GLOBAL(float, 0x005f06b0)

// The CRT float-to-int conversion (__ftol, 0x005daabc): fistp under a truncating control word,
// low dword returned. The in-range result is the same fistp done here; anything fistp32 cannot
// hold (the integer indefinite) goes to the CRT routine itself for its 64-bit low dword.
static int32_t FToI(const gp4::x87::Ext& v) {
    const uint16_t cw = gp4::x87::get_cw();
    gp4::x87::set_cw(static_cast<uint16_t>(cw | 0x0c00));
    const int32_t r = gp4::x87::fistp32(v);
    gp4::x87::set_cw(cw);
    if (r != static_cast<int32_t>(0x80000000u)) return r;
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// CRT pow (0x005dbcd0): base in st1, exponent in st0, result left in st0.
static gp4::x87::Ext Pow(const gp4::x87::Ext& exponent, const gp4::x87::Ext& base) {
    gp4::Regs c = {};
    c.st_in = 2;
    c.st_out = 1;
    gp4::x87::set_in_st(c, 0, exponent);
    gp4::x87::set_in_st(c, 1, base);
    gp4::call_regs(0x005dbcd0, c);
    return gp4::x87::out_st(c, 0);
}

static inline uint32_t Bits(float f) { return *reinterpret_cast<const uint32_t*>(&f); }

// Renders each of the six faces of the cube texture at +0x38: locks the face (DXT faces go through
// a temporary uncompressed texture and a helper blit), computes a per-pixel intensity from a light
// direction and two packed colours, and writes ARGB or R5G6B5 pixels.
// FUNCTION: GP4 0x004623a0
int __fastcall FUN_004623a0(Unknown_004623a0* self, void* /*edx*/,
                            const float* dir, uint32_t color1, uint32_t color2,
                            float arg3, float arg4, float arg5, float arg6, float arg7,
                            float arg8, Unknown_004623a0_Ctx* ctx, int arg10) {
    using namespace gp4::x87;
    IDirect3DDevice8* dev = ctx->Device08;
    IDirect3DCubeTexture8* cube = self->CubeTex38;
    float v0[3] = { dir[0], dir[1], dir[2] };
    cube->GetLevelCount();
    const float r1 = narrow_f32(ext_i64((int64_t)((color1 >> 16) & 0xff)));
    const float g1 = narrow_f32(ext_i64((int64_t)((color1 >> 8) & 0xff)));
    const float b1 = narrow_f32(ext_i64((int64_t)(color1 & 0xff)));
    const float r2 = narrow_f32(ext_i64((int64_t)((color2 >> 16) & 0xff)));
    const float g2 = narrow_f32(ext_i64((int64_t)((color2 >> 8) & 0xff)));
    const float b2 = narrow_f32(ext_i64((int64_t)(color2 & 0xff)));
    v0[0] = narrow_f32(ext_f32(v0[0]) * ext_f32(DAT_005f06b0));
    v0[1] = narrow_f32(ext_f32(v0[1]) * ext_f32(DAT_005f06b0));
    v0[2] = narrow_f32(ext_f32(v0[2]) * ext_f32(DAT_005f06b0));
    gp4::stdcall_<0x0055bad9, int>(v0, v0);

    // pow is a pure function of its inputs: remember the last result of each call site.
    bool pow1Valid = false;
    uint32_t pow1Key = 0;
    Ext pow1Val = ext_zero();
    bool pow2Valid = false;
    uint32_t pow2Key = 0;
    Ext pow2Val = ext_zero();

    const float* mat = GP4_ARRAY(const float, 0x0063f4d0);
    int remaining = 6;
    uint32_t face = 0;
    do {
        IDirect3DSurface8* surf = nullptr;
        D3DLOCKED_RECT lr = { 0, 0 };
        if (cube->GetCubeMapSurface(face, 0, &surf) < 0) goto next_face;
        {
            D3DSURFACE_DESC desc;
            if (surf->GetDesc(&desc) < 0) goto release_surf;
            D3DSURFACE_DESC desc2 = {};
            IDirect3DTexture8* tex = nullptr;
            IDirect3DSurface8* surf2 = nullptr;
            int created = 0;
            if (desc.Format == 0x31545844 || desc.Format == 0x32545844 || desc.Format == 0x33545844 ||
                desc.Format == 0x34545844 || desc.Format == 0x35545844) {
                created = 1;
                if (gp4::cdecl_<0x00464b20, int>((uint32_t)dev, desc.Width, desc.Height, 1, 0, 0x16, 2,
                                               (uint32_t)&tex) < 0)
                    goto release_surf;
                if (tex->GetSurfaceLevel(0, &surf2) < 0) {
                    tex->Release();
                    goto release_surf;
                }
                if (surf2->GetDesc(&desc2) < 0) {
                    surf2->Release();
                    tex->Release();
                    goto release_surf;
                }
                if (surf2->LockRect(&lr, nullptr, 0) < 0) {
                    surf2->Release();
                    tex->Release();
                    goto release_surf;
                }
            } else {
                if (surf->LockRect(&lr, nullptr, 0) < 0) goto release_surf;
                desc2 = desc;
            }
            {
                uint32_t old_a = 0, old_b = 0, old_r = 0, old_g = 0;
                const uint32_t W = desc2.Width, H = desc2.Height, fmt = desc2.Format;
                float v = -1.0f;
                const int bpp = (fmt == 0x16 || fmt == 0x15) ? 4 : (fmt == 0x17 ? 2 : 0);
                const float step_v = narrow_f32(ext_f32(DAT_005f06ac) / ext_i64((int64_t)H));
                const float step_u = narrow_f32(ext_f32(DAT_005f06ac) / ext_i64((int64_t)W));
                for (uint32_t row = 0; row < H; ++row) {
                    uint8_t* px = (uint8_t*)lr.pBits + (int32_t)lr.Pitch * (int32_t)row;
                    float u = -1.0f;
                    if (W == 0) {
                        v = narrow_f32(ext_f32(step_v) + ext_f32(v));
                        continue;
                    }
                    const float g2a = narrow_f32(ext_f32(g2) * ext_f32(arg3));
                    const float b2a = narrow_f32(ext_f32(b2) * ext_f32(arg3));
                    const float r2a = narrow_f32(ext_f32(r2) * ext_f32(arg3));
                    for (uint32_t col = 0; col < W; ++col) {
                        float dirv[3];
                        dirv[0] = narrow_f32(ext_f32(v) * ext_f32(mat[0]) + ext_f32(u) * ext_f32(mat[1]) +
                                             ext_f32(mat[2]));
                        dirv[1] = narrow_f32(ext_f32(u) * ext_f32(mat[4]) + ext_f32(v) * ext_f32(mat[3]) +
                                             ext_f32(mat[5]));
                        dirv[2] = narrow_f32(ext_f32(u) * ext_f32(mat[7]) + ext_f32(v) * ext_f32(mat[6]) +
                                             ext_f32(mat[8]));
                        gp4::stdcall_<0x0055bad9, int>(dirv, dirv);
                        const Ext intenE =
                            (ext_f32(dirv[2]) * ext_f32(v0[2]) + ext_f32(dirv[1]) * ext_f32(v0[1])) +
                            ext_f32(dirv[0]) * ext_f32(v0[0]);
                        float inten = narrow_f32(intenE);
                        if ((fcom(intenE, ext_f32(DAT_005f0420)) & 0x500) == 0x100) inten = 0.0f;
                        if (!pow1Valid || pow1Key != Bits(inten)) {
                            pow1Val = Pow(ext_f32(arg4), ext_f32(inten));
                            pow1Key = Bits(inten);
                            pow1Valid = true;
                        }
                        const Ext specE = pow1Val * ext_f32(arg5);
                        const float spec_f = narrow_f32(specE);
                        const float h = narrow_f32((ext_f32(dirv[2]) + ext_f32(dirv[0])) * ext_f32(DAT_005f0420) +
                                                   ext_f32(dirv[1]));
                        Ext T;
                        if (arg6 == DAT_005f0420) {
                            T = specE + ((ext_f32(h) + ext_f32(DAT_005f0428)) * ext_f32(DAT_005f0424)) *
                                            ext_f32(arg7);
                        } else if (fcom(ext_f32(h), ext_f32(arg8)) & 0x100) {
                            T = specE;
                        } else {
                            if (!pow2Valid || pow2Key != Bits(h)) {
                                pow2Val = Pow(ext_f32(arg6), (ext_f32(h) - ext_f32(arg8)) /
                                                                 (ext_f32(DAT_005f0428) - ext_f32(arg8)));
                                pow2Key = Bits(h);
                                pow2Valid = true;
                            }
                            T = pow2Val * ext_f32(arg7) + ext_f32(spec_f);
                        }
                        uint32_t rch = (uint32_t)FToI(ext_f32(r1) * T + ext_f32(r2a));
                        if (rch > 0xff) rch = 0xff;
                        uint32_t gch = (uint32_t)FToI(ext_f32(g1) * T + ext_f32(g2a));
                        if (gch > 0xff) gch = 0xff;
                        uint32_t bch = (uint32_t)FToI(T * ext_f32(b1) + ext_f32(b2a));
                        if (bch > 0xff) bch = 0xff;
                        uint32_t ach = 0xff;
                        if ((uint8_t)arg10 == 1) {
                            if (bpp == 4) {
                                const uint32_t oc = *(const uint32_t*)px;
                                old_a = oc >> 24;
                                old_r = (oc >> 16) & 0xff;
                                old_g = (oc >> 8) & 0xff;
                                old_b = oc & 0xff;
                            } else if (fmt == 0x17) {
                                const uint32_t oc = *(const uint16_t*)px;
                                old_a = 0;
                                old_r = (oc >> 8) & 0xf8;
                                old_g = (oc >> 3) & 0xfc;
                                old_b = (oc & 0x1f) << 3;
                            }
                            ach = old_a + 0xff;
                            if (ach > 0xff) ach = 0xff;
                            rch += old_r;
                            if (rch > 0xff) rch = 0xff;
                            gch += old_g;
                            if (gch > 0xff) gch = 0xff;
                            bch = old_b + bch;
                            if (bch > 0xff) bch = 0xff;
                        }
                        if (bpp == 4) {
                            *(uint32_t*)px = (ach << 24) | (rch << 16) | (gch << 8) | bch;
                        } else if (fmt == 0x17) {
                            *(uint16_t*)px =
                                (uint16_t)(((rch & 0xf8) << 8) | ((gch & 0xfc) << 3) | (bch >> 3));
                        }
                        px += bpp;
                        u = narrow_f32(ext_f32(step_u) + ext_f32(u));
                    }
                    v = narrow_f32(ext_f32(step_v) + ext_f32(v));
                }
            }
            if (created) {
                surf2->UnlockRect();
                gp4::stdcall_<0x0055fc94, int>((uint32_t)surf, 0, 0, (uint32_t)surf2, 0, 0, 1, 0);
                surf2->Release();
                tex->Release();
            } else {
                surf->UnlockRect();
            }
        }
    release_surf:
        surf->Release();
    next_face:
        ++face;
        mat += 9;
    } while (--remaining != 0);
    return 0;
}
GP4_IMPL(0x004623a0, FUN_004623a0, "thiscall(ptr[0x40]:{0x38:ptr[16]:com=IDirect3DCubeTexture8{w=2|4|8,h=2|4|8,fmt=0x15|0x16|0x17|0x31545844|0x35545844}}, ptr[0x14]:f32, i32, i32, f32{=0.5,1.0,0.0}, f32{=1.2,2.0,0.5}, f32{=0.7,0.0,1.0}, f32{=0.8,0.0,2.0}, f32{=0.2,0.0,1.0}, f32{=0.0,-1.0,0.5}, ptr[0x10]:{0x8:ptr[16]:com=IDirect3DDevice8}, i32{=0,1,2}) -> i32; maxinsn=1000000000; wall=3600; comfail=off:IDirect3DDevice8::GetDisplayMode")

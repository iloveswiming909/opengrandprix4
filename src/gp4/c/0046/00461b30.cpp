#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_00461b30 { uint8_t Unknown00[0x28]; uint32_t Flags28; uint8_t Unknown2c[0x0c]; IDirect3DCubeTexture8* CubeTexture38; };
struct Unknown_00461b30_ctx { uint8_t Unknown00[8]; IDirect3DDevice8* Device08; };
struct Unknown_00461b30_glow { uint8_t Unknown00[0x38]; IDirect3DTexture8* Texture38; };
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f06ac GP4_GLOBAL(float, 0x005f06ac)
#define DAT_005f06b0 GP4_GLOBAL(float, 0x005f06b0)

using gp4::x87::Ext;

// CRT pow: base in st1, exponent in st0.
static Ext PowExt(const Ext& base, const Ext& exponent) {
    gp4::Regs c = {};
    c.st_in = 2;
    gp4::x87::set_in_st(c, 0, exponent);
    gp4::x87::set_in_st(c, 1, base);
    c.st_out = 1;
    gp4::call_regs(0x005dbcd0, c);
    return gp4::x87::out_st(c, 0);
}

// CRT __ftol.
static uint32_t Ftol(const Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return c.eax;
}

static uint32_t ClampByte(uint32_t v) { return v > 0xff ? 0xff : v; }

// One row of a 3x3 face matrix applied to (v, u, 1).
static float FaceAxis(const float* row, float v, float u) {
    using namespace gp4::x87;
    return narrow_f32(ext_f32(v) * ext_f32(row[0]) + ext_f32(u) * ext_f32(row[1]) + ext_f32(row[2]));
}

// Lights the six faces of the cube texture at +0x38: each texel's direction comes from the face
// matrix at 0x0063f4d0, its intensity from the light direction (a wide lobe of `range`/`power` plus a
// highlight above `threshold`). DXT faces are drawn in a temporary A/X8R8G8B8 texture and copied back.
// `glowTextures` (optional, one per face) receives the lit colour alone, with r|g|b as its alpha.
// Objects without flag 0x100 hold a plain 2D texture and are forwarded to 0x00462b10; the spec does
// not exercise that path (its +0x38 would have to be an IDirect3DTexture8).
// FUNCTION: GP4 0x00461b30
void __fastcall FUN_00461b30(Unknown_00461b30* self, void* /*edx*/, const float* light, uint32_t colour,
                             float power, float range, float threshold, float power2, float scale2,
                             Unknown_00461b30_ctx* ctx, int32_t addSource, Unknown_00461b30_glow** glowTextures) {
    using namespace gp4::x87;
    IDirect3DDevice8* device = ctx->Device08;
    if (!(self->Flags28 & 0x100)) {
        gp4::thiscall_<0x00462b10, void>(self, light, colour, power, range, threshold, power2, scale2, ctx,
                                         addSource, glowTextures);
        return;
    }
    IDirect3DCubeTexture8* cube = self->CubeTexture38;
    float dir[3];
    dir[0] = light[0];
    dir[1] = light[1];
    dir[2] = light[2];
    cube->GetLevelCount();
    const float red = narrow_f32(ext_i64((colour >> 16) & 0xff));
    const float green = narrow_f32(ext_i64((colour >> 8) & 0xff));
    const float blue = narrow_f32(ext_i64(colour & 0xff));
    dir[0] = narrow_f32(ext_f32(dir[0]) * ext_f32(DAT_005f06b0));
    dir[1] = narrow_f32(ext_f32(dir[1]) * ext_f32(DAT_005f06b0));
    dir[2] = narrow_f32(ext_f32(dir[2]) * ext_f32(DAT_005f06b0));
    gp4::stdcall_<0x0055bad9, int>(dir, dir);

    const float* matrix = GP4_ARRAY(const float, 0x0063f4d0);
    // Kept across faces: the original releases whatever is here even when GetCubeMapSurface fails.
    IDirect3DSurface8* surface;
    for (uint32_t face = 0; face < 6; face++, matrix += 9) {
        D3DLOCKED_RECT lock;
        lock.Pitch = 0;
        lock.pBits = 0;
        if (cube->GetCubeMapSurface(face, 0, &surface) < 0)
            goto release;
        {
            D3DSURFACE_DESC source;
            bool compressed = false;
            if (surface->GetDesc(&source) < 0)
                goto release;
            D3DSURFACE_DESC desc = {};
            IDirect3DTexture8* copy = 0;
            IDirect3DSurface8* copySurface = 0;
            const uint32_t sourceFormat = static_cast<uint32_t>(source.Format);
            if (sourceFormat == 0x31545844 || sourceFormat == 0x32545844 || sourceFormat == 0x33545844 ||
                sourceFormat == 0x34545844 || sourceFormat == 0x35545844) {
                compressed = true;
                if (gp4::cdecl_<0x00464b20, int>(device, source.Width, source.Height, 1, 0, 0x16, 2, &copy) < 0)
                    goto release;
                if (copy->GetSurfaceLevel(0, &copySurface) < 0) {
                    copy->Release();
                    goto release;
                }
                if (copySurface->GetDesc(&desc) < 0) {
                    copySurface->Release();
                    copy->Release();
                    goto release;
                }
                if (copySurface->LockRect(&lock, 0, 0) < 0) {
                    copySurface->Release();
                    copy->Release();
                    goto release;
                }
            } else {
                if (surface->LockRect(&lock, 0, 0) < 0)
                    goto release;
                desc = source;
            }

            const uint32_t format = static_cast<uint32_t>(desc.Format);
            const float stepV = narrow_f32(ext_f32(DAT_005f06ac) / ext_i64(desc.Height));
            const float stepU = narrow_f32(ext_f32(DAT_005f06ac) / ext_i64(desc.Width));
            float v = -1.0f;
            uint32_t bpp = 0;
            if (format == 0x16 || format == 0x15)
                bpp = 4;
            else if (format == 0x17)
                bpp = 2;

            uint32_t srcRed = 0;
            uint32_t srcGreen = 0;
            uint32_t srcBlue = 0;
            uint32_t srcAlpha = 0;
            D3DLOCKED_RECT glowLock;
            glowLock.Pitch = 0;
            glowLock.pBits = 0;
            IDirect3DSurface8* glowSurface = 0;
            bool glowLocked = false;
            if (glowTextures) {
                if (glowTextures[face]->Texture38->GetSurfaceLevel(0, &glowSurface) >= 0) {
                    D3DSURFACE_DESC glowDesc;
                    if (glowSurface->GetDesc(&glowDesc) < 0)
                        glowSurface->Release();
                    else if (glowSurface->LockRect(&glowLock, 0, 0) < 0)
                        glowSurface->Release();
                    else
                        glowLocked = true;
                }
            }

            for (uint32_t row = 0; row < desc.Height; row++) {
                uint8_t* texel = static_cast<uint8_t*>(lock.pBits) + lock.Pitch * row;
                float u = -1.0f;
                if (desc.Width > 0) {
                    const float edge = narrow_f32(ext_f32(DAT_005f0428) - ext_f32(range));
                    for (uint32_t column = 0; column < desc.Width; column++) {
                        float normal[3];
                        normal[0] = FaceAxis(matrix, v, u);
                        normal[1] = FaceAxis(matrix + 3, v, u);
                        normal[2] = FaceAxis(matrix + 6, v, u);
                        gp4::stdcall_<0x0055bad9, int>(normal, normal);
                        const float dot = narrow_f32(ext_f32(normal[2]) * ext_f32(dir[2]) +
                                                     ext_f32(normal[1]) * ext_f32(dir[1]) +
                                                     ext_f32(normal[0]) * ext_f32(dir[0]));
                        const int status = fcom(ext_f32(dot), ext_f32(edge)) & 0x4100;
                        Ext level;
                        if (status == 0x100 || status == 0x4000)
                            level = ext_f32(DAT_005f0420);
                        else
                            level = PowExt((ext_f32(dot) - ext_f32(edge)) / ext_f32(range), ext_f32(power));
                        const float base = narrow_f32(level);
                        if (!(fcom(ext_f32(dot), ext_f32(threshold)) & 0x100)) {
                            const Ext t = (ext_f32(dot) - ext_f32(threshold)) /
                                          (ext_f32(DAT_005f0428) - ext_f32(threshold));
                            const Ext sum = PowExt(t, ext_f32(power2)) * ext_f32(scale2) + ext_f32(base);
                            const Ext capped =
                                (fcom(ext_f32(DAT_005f0428), sum) & 0x500) == 0x100 ? ext_f32(DAT_005f0428) : sum;
                            level = (fcom(ext_f32(base), capped) & 0x4100) ? capped : ext_f32(base);
                        }
                        uint32_t r = ClampByte(Ftol(ext_f32(red) * level));
                        uint32_t g = ClampByte(Ftol(ext_f32(green) * level));
                        uint32_t b = ClampByte(Ftol(level * ext_f32(blue)));
                        uint32_t a = 0xff;
                        if (glowLocked) {
                            uint32_t* glowRow = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(glowLock.pBits) +
                                                                            glowLock.Pitch * row);
                            glowRow[column] = ((((((b | g | r) << 8) | r) << 8) | g) << 8) | b;
                        }
                        if (static_cast<uint8_t>(addSource) == 1) {
                            if (bpp == 4) {
                                const uint32_t pixel = *reinterpret_cast<uint32_t*>(texel);
                                srcAlpha = pixel >> 24;
                                srcRed = (pixel >> 16) & 0xff;
                                srcGreen = (pixel >> 8) & 0xff;
                                srcBlue = pixel & 0xff;
                            } else if (format == 0x17) {
                                const uint32_t pixel = *reinterpret_cast<uint16_t*>(texel);
                                srcAlpha = 0;
                                srcRed = (pixel >> 8) & 0xf8;
                                srcGreen = (pixel >> 3) & 0xfc;
                                srcBlue = (pixel & 0x1f) << 3;
                            }
                            a = ClampByte(srcAlpha + 0xff);
                            r = ClampByte(r + srcRed);
                            g = ClampByte(g + srcGreen);
                            b = ClampByte(b + srcBlue);
                        }
                        if (bpp == 4)
                            *reinterpret_cast<uint32_t*>(texel) = (((((a << 8) | r) << 8) | g) << 8) | b;
                        else if (format == 0x17)
                            *reinterpret_cast<uint16_t*>(texel) =
                                static_cast<uint16_t>(((((r & 0xfff8) << 5) | (g & 0xfffc)) << 3) | (b >> 3));
                        texel += bpp;
                        u = narrow_f32(ext_f32(stepU) + ext_f32(u));
                    }
                }
                v = narrow_f32(ext_f32(stepV) + ext_f32(v));
            }

            if (glowLocked) {
                glowSurface->UnlockRect();
                glowSurface->Release();
            }
            if (compressed) {
                copySurface->UnlockRect();
                gp4::stdcall_<0x0055fc94, int>(surface, 0, 0, copySurface, 0, 0, 1, 0);
                copySurface->Release();
                copy->Release();
            } else {
                surface->UnlockRect();
            }
        }
    release:
        surface->Release();
    }
}
GP4_IMPL(0x00461b30, FUN_00461b30, "thiscall(ptr[0x40]:{0x28:u32{=0x100,0x101,0xffffffff},0x38:ptr[16]:com=IDirect3DCubeTexture8{w=4|8,h=4|8,fmt=21|22|23|24|0x31545844|0x32545844|0x33545844|0x34545844|0x35545844}}, ptr[0x10]:f32, u32, f32{=0.5,1.0,2.0,8.0,-1.0}, f32{=0.25,0.5,1.0,1.5}, f32{=-0.5,0.0,0.25,0.9}, f32{=0.5,1.1,2.0,4.0}, f32{=0.25,0.4,1.0,3.0,-1.0}, ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, i32{=0,1,1,0x101}, nptr[0x20]:{0*6/4:ptr[0x40]:{0x38:ptr[16]:com=IDirect3DTexture8{w=8,h=8,fmt=21}}}) -> void; gfields={0x0063f4d0*54/4:f32{=-1.0,0.0,1.0,0.5}}; maxinsn=1000000000; wall=3600; comfail=off:IDirect3D8::CheckDeviceFormat+IDirect3DCubeTexture8::GetCubeMapSurface+IDirect3DDevice8::GetDisplayMode+IDirect3D8::GetAdapterDisplayMode")

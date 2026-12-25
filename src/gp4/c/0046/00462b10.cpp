#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_00462b10 { uint8_t Unknown00[0x28]; uint32_t Flags28; uint8_t Unknown2c[0x0c]; IDirect3DTexture8* Texture38; };
struct Unknown_00462b10_ctx { uint8_t Unknown00[8]; IDirect3DDevice8* Device08; };
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f06ac GP4_GLOBAL(float, 0x005f06ac)
#define DAT_005f06b0 GP4_GLOBAL(float, 0x005f06b0)

using gp4::x87::Ext;

static Ext PowExt(Ext base, Ext exponent) {
    gp4::Regs c = {};
    c.st_in = 2;
    gp4::x87::set_in_st(c, 0, exponent);
    gp4::x87::set_in_st(c, 1, base);
    c.st_out = 1;
    gp4::call_regs(0x005dbcd0, c);
    return gp4::x87::out_st(c, 0);
}

static uint32_t Ftol(Ext v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return c.eax;
}

// Fills the texture's top level with a lit hemisphere map (normal from texel position).
// Flag 0x100 at +0x28 forwards to 0x00461b30; that path is not exercised by the spec (the
// original faults inside the callee on generated objects), only read from the disassembly.
// FUNCTION: GP4 0x00462b10
void __fastcall FUN_00462b10(Unknown_00462b10* self, void* /*edx*/, const float* light, uint32_t colour,
                             float power, float range, float threshold, float power2, float scale2,
                             Unknown_00462b10_ctx* ctx, int32_t addSource, int32_t arg10) {
    using namespace gp4::x87;
    IDirect3DDevice8* device = ctx->Device08;
    if (self->Flags28 & 0x100) {
        gp4::thiscall_<0x00461b30, void>(self, light, colour, power, range, threshold, power2, scale2, ctx,
                                         addSource, arg10);
        return;
    }
    IDirect3DTexture8* texture = self->Texture38;
    float dir[3];
    dir[0] = light[0];
    dir[1] = light[1];
    dir[2] = light[2];
    texture->GetLevelCount();
    float red = narrow_f32(ext_i64((colour >> 16) & 0xff));
    float green = narrow_f32(ext_i64((colour >> 8) & 0xff));
    float blue = narrow_f32(ext_i64(colour & 0xff));
    dir[1] = narrow_f32(ext_f32(dir[1]) * ext_f32(DAT_005f06b0));
    gp4::stdcall_<0x0055bad9, int>(dir, dir);
    D3DLOCKED_RECT lock;
    lock.Pitch = 0;
    lock.pBits = 0;
    IDirect3DSurface8* surface;
    if (texture->GetSurfaceLevel(0, &surface) < 0)
        goto release;
    {
        D3DSURFACE_DESC source;
        if (surface->GetDesc(&source) < 0)
            goto release;
        D3DSURFACE_DESC desc = {};
        IDirect3DTexture8* copy = 0;
        IDirect3DSurface8* copySurface = 0;
        uint32_t format = static_cast<uint32_t>(source.Format);
        if (format == 0x31545844 || format == 0x32545844 || format == 0x33545844 || format == 0x34545844 ||
            format == 0x35545844) {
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

        float stepV = narrow_f32(ext_f32(DAT_005f06ac) / ext_i64(desc.Height));
        float v = -1.0f;
        uint32_t bpp = 0;
        float stepU = narrow_f32(ext_f32(DAT_005f06ac) / ext_i64(desc.Width));
        if (desc.Format == 0x16 || desc.Format == 0x15)
            bpp = 4;
        else if (desc.Format == 0x17)
            bpp = 2;

        uint32_t srcRed = 0;
        uint32_t srcAlpha = 0;
        uint32_t srcGreen = 0;
        uint32_t srcBlue = 0;
        for (uint32_t row = 0; row < desc.Height; row++) {
            uint8_t* texel = static_cast<uint8_t*>(lock.pBits) + lock.Pitch * row;
            float u = -1.0f;
            if (desc.Width > 0) {
                float vSquared = narrow_f32(ext_f32(v) * ext_f32(v));
                float edge = narrow_f32(ext_f32(DAT_005f0428) - ext_f32(range));
                float vZero = narrow_f32(ext_f32(v) * ext_f32(DAT_005f0420));
                for (uint32_t column = 0; column < desc.Width; column++) {
                    float height;
                    Ext dot = ext_f32(DAT_005f0428) - (ext_f32(u) * ext_f32(u) + ext_f32(vSquared));
                    if (!(fcom(dot, ext_f32(DAT_005f0420)) & 0x4100)) {
                        height = narrow_f32(gp4::x87::fsqrt(dot));
                        dot = ext_f32(dir[0]) * ext_f32(u) + ext_f32(dir[2]) * ext_f32(v) +
                              ext_f32(height) * ext_f32(dir[1]);
                    } else {
                        dot = ext_f32(DAT_005f0420);
                        height = 0.0f;
                    }
                    float spill = narrow_f32(dot);
                    int status = fcom(dot, ext_f32(edge)) & 0x4100;
                    Ext level;
                    if (status == 0x100 || status == 0x4000)
                        level = ext_f32(DAT_005f0420);
                    else
                        level = PowExt((ext_f32(spill) - ext_f32(edge)) / ext_f32(range), ext_f32(power));
                    spill = narrow_f32(level);
                    Ext rim = ext_f32(u) * ext_f32(DAT_005f0420) + ext_f32(vZero) + ext_f32(height);
                    float rimSpill = narrow_f32(rim);
                    if (!(fcom(rim, ext_f32(threshold)) & 0x100)) {
                        Ext t = (ext_f32(rimSpill) - ext_f32(threshold)) /
                                (ext_f32(DAT_005f0428) - ext_f32(threshold));
                        Ext w = PowExt(t, ext_f32(power2)) * ext_f32(scale2) + ext_f32(spill);
                        Ext capped = (fcom(ext_f32(DAT_005f0428), w) & 0x500) == 0x100 ? ext_f32(DAT_005f0428) : w;
                        if (!(fcom(ext_f32(spill), capped) & 0x4100))
                            level = ext_f32(spill);
                        else
                            level = (fcom(ext_f32(DAT_005f0428), w) & 0x500) == 0x100 ? ext_f32(DAT_005f0428) : w;
                    }
                    uint32_t r = Ftol(ext_f32(red) * level);
                    if (r > 0xff) r = 0xff;
                    uint32_t g = Ftol(ext_f32(green) * level);
                    if (g > 0xff) g = 0xff;
                    uint32_t b = Ftol(level * ext_f32(blue));
                    if (b > 0xff) b = 0xff;
                    uint32_t a = 0xff;
                    if (static_cast<uint8_t>(addSource) == 1) {
                        if (bpp == 4) {
                            uint32_t pixel = *reinterpret_cast<uint32_t*>(texel);
                            srcRed = (pixel >> 16) & 0xff;
                            srcAlpha = pixel >> 24;
                            srcGreen = (pixel >> 8) & 0xff;
                            srcBlue = pixel & 0xff;
                        } else if (desc.Format == 0x17) {
                            uint32_t pixel = *reinterpret_cast<uint16_t*>(texel);
                            srcAlpha = 0;
                            srcRed = (pixel >> 8) & 0xf8;
                            srcGreen = (pixel >> 3) & 0xfc;
                            srcBlue = (pixel & 0x1f) << 3;
                        }
                        a = srcAlpha + 0xff;
                        if (a > 0xff) a = 0xff;
                        r += srcRed;
                        if (r > 0xff) r = 0xff;
                        g += srcGreen;
                        if (g > 0xff) g = 0xff;
                        b += srcBlue;
                        if (b > 0xff) b = 0xff;
                    }
                    if (bpp == 4)
                        *reinterpret_cast<uint32_t*>(texel) = (((((a << 8) | r) << 8) | g) << 8) | b;
                    else if (desc.Format == 0x17)
                        *reinterpret_cast<uint16_t*>(texel) = static_cast<uint16_t>(
                            ((((r & 0xfff8) << 5) | (g & 0xfffc)) << 3) | (b >> 3));
                    texel += bpp;
                    u = narrow_f32(ext_f32(stepU) + ext_f32(u));
                }
            }
            v = narrow_f32(ext_f32(stepV) + ext_f32(v));
        }
        surface->UnlockRect();
    }
release:
    surface->Release();
}
GP4_IMPL(0x00462b10, FUN_00462b10, "thiscall(ptr[0x40]:{0x28:u32{=0},0x38:ptr[16]:com=IDirect3DTexture8}, ptr[0x10]:f32, u32, f32{=0.5,1.0,2.0,8.0}, f32{=0.25,0.5,1.0,1.5}, f32{=0.0,0.25,0.5,0.9}, f32{=0.5,2.0,4.0}, f32{=0.25,1.0,3.0}, ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, i32{=0,1,1,0x101}, i32[0..3]) -> void; comfail=off:IDirect3DTexture8::GetSurfaceLevel+IDirect3DDevice8::GetDisplayMode+IDirect3D8::GetAdapterDisplayMode")

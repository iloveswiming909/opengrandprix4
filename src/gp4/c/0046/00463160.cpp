#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct TexRec_00463160 {
    uint8_t Unknown00[0x28];
    uint32_t Flags28;
    uint8_t Unknown2c[0xc];
    IDirect3DTexture8* Texture;
};
struct TexCtx_00463160 {
    uint8_t Unknown00[4];
    uint32_t Field04;
    IDirect3DDevice8* Device;
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f06ac GP4_GLOBAL(float, 0x005f06ac)
#define DAT_005f06b4 GP4_GLOBAL(float, 0x005f06b4)
#define DAT_005f06b8 GP4_GLOBAL(double, 0x005f06b8)

// Fills the texture's level-0 surface with a per-pixel spherical/env style image: u,v sweep [-1,1],
// z = sqrt(DAT_005f0428 - u*u - v*v), a value shaped/clamped by the DAT_005f04xx constants scales
// (u, z, v) and 0x00451580 packs it to RGB; written as 32-bit 0xFFRRGGBB (formats 0x15/0x16) or
// R5G6B5 (format 0x17). DXT1-5 textures go through a temporary A8R8G8B8 texture from 0x00464b20
// (device->CreateTexture forwarder) whose level-0 surface takes the pixels instead (the original
// still unlocks and releases only the real texture's surface).
// FUNCTION: GP4 0x00463160
int __fastcall Texture_FillSphereMap(TexRec_00463160* self, void* /*edx*/, TexCtx_00463160* ctx) {
    using namespace gp4::x87;
    uint32_t flags = self->Flags28;
    if (flags & 0x100)
        return static_cast<int>(flags);

    IDirect3DTexture8* tex = self->Texture;
    IDirect3DSurface8* surf;
    D3DLOCKED_RECT lr = {0, 0};
    tex->GetLevelCount();
    int hr = tex->GetSurfaceLevel(0, &surf);
    if (hr >= 0) {
        D3DSURFACE_DESC desc;
        hr = surf->GetDesc(&desc);
        if (hr >= 0) {
            D3DSURFACE_DESC d2;
            for (int i = 0; i < 8; ++i)
                reinterpret_cast<uint32_t*>(&d2)[i] = 0;
            IDirect3DTexture8* tex2 = 0;
            IDirect3DSurface8* surf2 = 0;
            bool locked = false;
            if (desc.Format == 0x31545844 || desc.Format == 0x32545844 || desc.Format == 0x33545844 ||
                desc.Format == 0x34545844 || desc.Format == 0x35545844) {
                // 0x00464b20 = device->CreateTexture forwarder (8 args, via 0x0055faf5).
                // Re-try of v6 under the fixed oracle: the only divergence left was callee-side
                // uninitialised stack reaching CheckDeviceFormat's AdapterFormat.
                hr = gp4::cdecl_<0x00464b20, int>(
                    static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ctx->Device)), desc.Width, desc.Height,
                    1u, 0u, 0x16u, 2u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&tex2)));
                if (hr >= 0) {
                    hr = tex2->GetSurfaceLevel(0, &surf2);
                    if (hr < 0) {
                        tex2->Release();
                    } else {
                        hr = surf2->GetDesc(&d2);
                        if (hr >= 0)
                            hr = surf2->LockRect(&lr, 0, 0);
                        if (hr < 0) {
                            surf2->Release();
                            tex2->Release();
                        } else {
                            locked = true;
                        }
                    }
                }
            } else {
                hr = surf->LockRect(&lr, 0, 0);
                if (hr >= 0) {
                    for (int i = 0; i < 8; ++i)
                        reinterpret_cast<uint32_t*>(&d2)[i] = reinterpret_cast<const uint32_t*>(&desc)[i];
                    locked = true;
                }
            }
            if (locked) {
                int bpp = 0;
                if (d2.Format == 0x16 || d2.Format == 0x15)
                    bpp = 4;
                else if (d2.Format == 0x17)
                    bpp = 2;
                float scaleY = narrow_f32(ext_f32(DAT_005f06ac) / ext_i64(static_cast<int64_t>(d2.Height)));
                float scaleX = narrow_f32(ext_f32(DAT_005f06ac) / ext_i64(static_cast<int64_t>(d2.Width)));
                float v = -1.0f;
                for (uint32_t i = 0; i < d2.Height; ++i) {
                    uint8_t* px = reinterpret_cast<uint8_t*>(lr.pBits) + i * static_cast<uint32_t>(lr.Pitch);
                    float u = -1.0f;
                    for (uint32_t j = 0; j < d2.Width; ++j) {
                        float v2 = narrow_f32(ext_f32(v) * ext_f32(v));
                        Ext d = ext_f32(DAT_005f0428) - (ext_f32(u) * ext_f32(u) + ext_f32(v2));
                        float z;
                        Ext x;
                        if (fcom(d, ext_f32(DAT_005f0420)) & 0x4100) {
                            z = 0.0f;
                            x = ext_f32(DAT_005f0420);
                        } else {
                            z = narrow_f32(fsqrt(d));
                            Ext t = (ext_f32(u) + ext_f32(v)) * ext_f32(DAT_005f0420) + ext_f32(z);
                            float f24 = narrow_f32(t);
                            uint16_t r2 = fcom(t, ext_f32(DAT_005f0420));
                            if (r2 == 0x0100 || r2 == 0x4000) {
                                x = ext_f32(DAT_005f0420);
                            } else {
                                gp4::Regs rr = {};
                                rr.st_in = 2;
                                rr.st_out = 1;
                                set_in_st(rr, 0, ext(DAT_005f06b8));
                                set_in_st(rr, 1, ext_f32(f24));
                                gp4::call_regs(0x005dbcd0, rr);
                                x = out_st(rr, 0);
                            }
                        }
                        x = x * ext_f32(DAT_005f0424) + ext_f32(DAT_005f06b4);
                        if (fcom(ext_f32(DAT_005f0428), x) == 0x0100)
                            x = ext_f32(DAT_005f0428);
                        float vec[3];
                        vec[0] = narrow_f32(ext_f32(u) * x);
                        z = narrow_f32(ext_f32(z) * x);
                        vec[1] = z;
                        vec[2] = narrow_f32(x * ext_f32(v));
                        uint32_t rgb = static_cast<uint32_t>(gp4::stdcall_<0x00451580, int>(vec, 0.0f));
                        uint32_t b0 = rgb & 0xff, b1 = (rgb >> 8) & 0xff, b2 = (rgb >> 16) & 0xff;
                        if (bpp == 4) {
                            *reinterpret_cast<uint32_t*>(px) = 0xff000000u | (b2 << 16) | (b1 << 8) | b0;
                        } else if (d2.Format == 0x17) {
                            *reinterpret_cast<uint16_t*>(px) =
                                static_cast<uint16_t>(((b2 & 0xf8) << 8) | ((b1 & 0xfc) << 3) | (b0 >> 3));
                        }
                        u = narrow_f32(ext_f32(scaleX) + ext_f32(u));
                        px += bpp;
                    }
                    v = narrow_f32(ext_f32(scaleY) + ext_f32(v));
                }
                surf->UnlockRect();
            }
        }
    }
    return surf->Release();
}
GP4_IMPL(0x00463160, Texture_FillSphereMap,
         "thiscall(ptr[0x4c]:{0x28:u32{=0,0x100}, 0x38:ptr[0x10]:com=IDirect3DTexture8}, "
         "ptr[0x10]:{0x4:u32, 0x8:ptr[0x10]:com=IDirect3DDevice8}) -> i32; "
         "comfail=off:IDirect3DDevice8::GetDeviceCaps+IDirect3DDevice8::GetDisplayMode"
         "+IDirect3D8::GetAdapterDisplayMode+IDirect3DTexture8::GetSurfaceLevel; "
         "maxinsn=134217728; wall=900")

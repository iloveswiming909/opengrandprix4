#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct ReflSelf_00463500 {
    uint8_t Unknown00[4];
    const char* NameFormat;
    uint8_t Levels;
    uint8_t Unknown09[0x2f];
    IDirect3DTexture8* Texture;
};
struct ReflCtx_00463500 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f06ac GP4_GLOBAL(float, 0x005f06ac)
#define DAT_005f06b0 GP4_GLOBAL(float, 0x005f06b0)
#define DAT_0063f5a8 GP4_GLOBAL(signed char, 0x0063f5a8)
#define DAT_00a05c28 GP4_GLOBAL(int, 0x00a05c28)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);

static __declspec(noinline) int Ftol_00463500(gp4::x87::Ext value) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int>(c.eax);
}

// Loads the six cube-face images, creates a texture of the first face's size and fills its level 0
// with a sphere map looked up in the faces.
// The spec keeps Levels <= 1: the D3DXFilterTexture call (Levels > 1) is not run by the emulator, because
// D3DX over the device model depends on leftover stack contents.
// FUNCTION: GP4 0x00463500
void __fastcall BuildReflectionSphereMapFromCubeFaces(ReflSelf_00463500* self, void* /*edx*/,
                                                      ReflCtx_00463500* ctx) {
    using namespace gp4::x87;
    char names[6][8] = {"RIGHT", "LEFT", "TOP", "BOTTOM", "BACK", "FRONT"};
    uint8_t* faces[6];
    char path[512];
    int width = 0;
    int height = 0;

    for (uint32_t i = 0; i < 6; i++) {
        gp4::cdecl_<0x005db088, int>(path, self->NameFormat, names[i]);
        faces[i] = 0;
        int handle = gp4::stdcall_<0x0046b1a0, int>(path, GP4_ARRAY(const char, 0x0063ea60));
        if (handle != 0) {
            int size;
            if (DAT_00a05c28 != 0)
                size = gp4::stdcall_<0x0046b740, int>(path);
            else
                size = gp4::stdcall_<0x0046b3c0, int>(gp4::stdcall_<0x0046b3b0, int>(handle));
            uint8_t* buffer = static_cast<uint8_t*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(
                GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size + 8));
            faces[i] = buffer;
            gp4::stdcall_<0x0046b390, int>(buffer, size, 1, handle);
            gp4::stdcall_<0x0046b280, int>(handle);
            if (i == 0) {
                width = *reinterpret_cast<int16_t*>(buffer + 0xc);
                height = *reinterpret_cast<int16_t*>(buffer + 0xe);
            }
        }
    }

    if (width != 0 && height != 0 &&
        gp4::cdecl_<0x00464b20, int>(ctx->Device, width, height, static_cast<uint32_t>(self->Levels), 0, 0x16,
                                     1, &self->Texture) >= 0) {
        IDirect3DSurface8* surf;
        if (self->Texture->GetSurfaceLevel(0, &surf) >= 0) {
            D3DSURFACE_DESC desc;
            D3DLOCKED_RECT lr;
            if (surf->GetDesc(&desc) >= 0 && (desc.Format == 0x16 || desc.Format == 0x15) &&
                surf->LockRect(&lr, 0, 0) >= 0) {
                uint8_t* bits = static_cast<uint8_t*>(lr.pBits);
                {
                    uint8_t* row = bits;
                    for (uint32_t y = 0; y < desc.Height; y++) {
                        uint32_t* dst = reinterpret_cast<uint32_t*>(row);
                        for (uint32_t x = 0; x < desc.Width; x++)
                            dst[x] = 0xffff0000;
                        row += lr.Pitch;
                    }
                }
                Ext v = ext_f32(DAT_005f06b0);
                float stepV = narrow_f32(ext_f32(DAT_005f06ac) / ext_i64(static_cast<uint32_t>(desc.Height)));
                float stepU = narrow_f32(ext_f32(DAT_005f06ac) / ext_i64(static_cast<uint32_t>(desc.Width)));
                float srcW = narrow_f32(ext_i64(static_cast<uint32_t>(width)));
                float srcH = narrow_f32(ext_i64(static_cast<uint32_t>(height)));
                uint32_t texel = 0;
                uint8_t* row = static_cast<uint8_t*>(lr.pBits);
                for (uint32_t y = 0; y < desc.Height; y++) {
                    Ext u = ext_f32(DAT_005f06b0);
                    uint32_t* dst = reinterpret_cast<uint32_t*>(row);
                    if (desc.Width > 0) {
                        Ext vv = v * v;
                        Ext av = fabs(v);
                        uint32_t x = 0;
                        do {
                            Ext w = ext_f32(DAT_005f0428) - (u * u + vv);
                            if ((fcom(w, ext_f32(DAT_005f0420)) & 0x4100) == 0)
                                w = fsqrt(w);
                            else
                                w = ext_f32(DAT_005f0420);
                            float mag = narrow_f32(fabs(u));
                            Ext a;
                            Ext b;
                            int face;
                            bool yMajor = false;
                            if ((fcom(fabs(w), fabs(u)) & 0x500) == 0x100) {
                                if ((fcom(ext_f32(mag), av) & 0x4100) == 0) {
                                    int negative = fcom(u, ext_f32(DAT_005f0420)) & 0x100;
                                    Ext k = ext_f32(DAT_005f06b0) / ext_f32(mag);
                                    if (!negative) {
                                        float kf = narrow_f32(k);
                                        b = w * ext_f32(kf);
                                        a = v * ext_f32(kf);
                                        face = 0;
                                    } else {
                                        b = w * k;
                                        a = v / ext_f32(mag);
                                        face = 1;
                                    }
                                } else {
                                    yMajor = true;
                                }
                            } else {
                                mag = narrow_f32(fabs(w));
                                if ((fcom(fabs(w), av) & 0x4100) == 0) {
                                    if ((fcom(w, ext_f32(DAT_005f0420)) & 0x100) == 0) {
                                        Ext k = ext_f32(DAT_005f0428) / ext_f32(mag);
                                        float kf = narrow_f32(k);
                                        face = 2;
                                        b = k * v;
                                        a = ext_f32(kf) * u;
                                    } else {
                                        Ext k = ext_f32(DAT_005f06b0) / ext_f32(mag);
                                        face = 3;
                                        b = k * v;
                                        a = u / ext_f32(mag);
                                    }
                                } else {
                                    yMajor = true;
                                }
                            }
                            if (yMajor) {
                                if ((fcom(v, ext_f32(DAT_005f0420)) & 0x100) == 0) {
                                    mag = narrow_f32(fabs(v));
                                    Ext k = ext_f32(DAT_005f06b0) / ext_f32(mag);
                                    face = 4;
                                    b = w * k;
                                    a = u / ext_f32(mag);
                                } else {
                                    float kf = narrow_f32(ext_f32(DAT_005f06b0) / fabs(v));
                                    face = 5;
                                    b = w * ext_f32(kf);
                                    a = u * ext_f32(kf);
                                }
                            }
                            float af = narrow_f32(a);
                            b = b * ext_f32(DAT_005f06b0);
                            signed char forced = DAT_0063f5a8;
                            if (forced != -1)
                                face = forced;
                            Ext s = (ext_f32(af) + ext_f32(DAT_005f0428)) * ext_f32(DAT_005f0424);
                            uint8_t* image = faces[face];
                            float t = narrow_f32((b + ext_f32(DAT_005f0428)) * ext_f32(DAT_005f0424));
                            int bytes = static_cast<signed char>(image[0x10]) / 8;
                            int sx = Ftol_00463500(s * ext_f32(srcW));
                            int maxX = width - 1;
                            int px = (maxX < sx ? maxX : sx) < 0 ? 0 : (maxX < sx ? maxX : sx);
                            int sy = Ftol_00463500(ext_f32(t) * ext_f32(srcH));
                            int maxY = height - 1;
                            int py = (maxY < sy ? maxY : sy) < 0 ? 0 : (maxY < sy ? maxY : sy);
                            uint8_t* source = image + 0x12 + (py * width + px) * bytes;
                            if (bytes == 4)
                                texel = *reinterpret_cast<uint32_t*>(source);
                            else if (bytes == 3)
                                texel = *reinterpret_cast<uint32_t*>(source) & 0xffffff;
                            *dst++ = texel;
                            x++;
                            u = u + ext_f32(stepU);
                        } while (x < desc.Width);
                    }
                    v = v + ext_f32(stepV);
                    row += lr.Pitch;
                }
                surf->UnlockRect();
            }
            surf->Release();
        }
    }

    if (self->Texture != 0 && self->Levels > 1)
        gp4::stdcall_<0x0055fec0, int>(self->Texture, 0, 0, -1);

    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    for (int i = 0; i < 6; i++) {
        if (faces[i] != 0)
            heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, faces[i]);
    }
}
GP4_IMPL(0x00463500, BuildReflectionSphereMapFromCubeFaces, "thiscall(ptr[0x40]:{4:ptr[0x20]:{0:u8{=65}},8:u8{=0,1},0x38:u32{=0}}, ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}) -> void; gfields={0x00a05c28:u32{=1},0x00a05c2c:u32{=0},0x00a05c30:u32{=0},0x00a05c38:u32{=0},0x0063f5a8:u8{=255,255,255,0,3},0x00a03608:u32{=3},0x00a03a1c:u32{=1},0x00a05c3c:u32{=0},0x00a03a20:ptr[0x100]:{0:u8{=65},0x80:u32{=0xffffffff},0x84:u32{=0x52}},0x00a03a18:ptr[0x40]:{0:ptr[0x200]:{*bytes,0x0c:u16{=16,8,5,0},0x0e:u16{=16,8,5},0x10:u8{=24,32,8},0x62:u8{=24,32},0xb4:u8{=24,32},0x106:u8{=24,32},0x158:u8{=24,32},0x1aa:u8{=24,32}},4:u32{=0x200},0xc:u32{=0x149},0x10:u32{=0xffffffff},0x18:u32{=0x1000}}}; comfail=off:IDirect3DDevice8::GetDisplayMode")

#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct GlyphRec_004727e0 {
    uint8_t SetId;
    uint8_t Pad01[3];
    float U0;
    float V0;
    float U1;
    float V1;
};

// Vtable layout of the IDirect3DTexture8 COM object: +0x38 GetLevelDesc,
// +0x40 LockRect, +0x44 UnlockRect (D3D8 vtable order).
struct TexVtbl_004727e0 {
    void* F00[14];
    int32_t (__stdcall* GetLevelDesc)(void* self, uint32_t level, void* desc);
    void* F3c;
    int32_t (__stdcall* LockRect)(void* self, uint32_t level, void* locked, void* rect, uint32_t flags);
    int32_t (__stdcall* UnlockRect)(void* self, uint32_t level);
};

struct Tex_004727e0 { TexVtbl_004727e0* Vtbl; };

struct Unknown_004727e0 {
    Tex_004727e0* Objects[26];        // 0x00
    GlyphRec_004727e0* Glyph[256];    // 0x68
    uint8_t Pad468[0x18];
    uint32_t Color480;                // 0x480
};

struct BmpInfo_004727e0 {
    uint32_t biSize;
    int32_t biWidth;
    int32_t biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t biXPelsPerMeter;
    int32_t biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
};
#pragma pack(pop)

typedef void* (__stdcall* CreateCompatibleDC_004727e0)(void* hdc);
typedef void* (__stdcall* CreateDIBSection_004727e0)(void* hdc, const BmpInfo_004727e0* bmi, uint32_t usage, void** bits, void* section, uint32_t offset);
typedef void* (__stdcall* SelectObject_004727e0)(void* hdc, void* obj);
typedef uint32_t (__stdcall* SetTextColor_004727e0)(void* hdc, uint32_t color);
typedef uint32_t (__stdcall* SetBkColor_004727e0)(void* hdc, uint32_t color);
typedef uint32_t (__stdcall* SetTextAlign_004727e0)(void* hdc, uint32_t mode);
typedef int (__stdcall* SetMapMode_004727e0)(void* hdc, int mode);
typedef int (__stdcall* GetTextExtentPoint32W_004727e0)(void* hdc, const uint16_t* str, int len, int32_t* size);
typedef int (__stdcall* ExtTextOutW_004727e0)(void* hdc, int x, int y, uint32_t options, void* rect, const uint16_t* str, uint32_t count, const int32_t* dx);
typedef int (__stdcall* DeleteObject_004727e0)(void* obj);
typedef int (__stdcall* DeleteDC_004727e0)(void* hdc);
typedef void* (__stdcall* GetProcessHeap_004727e0)(void);
typedef void* (__stdcall* HeapAlloc_004727e0)(void* heap, uint32_t flags, uint32_t bytes);

// Renders glyphs [arg2*arg3, arg2*arg3+arg4) of the font arg1 into the texture
// self->Objects[arg2] (packed left-to-right, wrapping rows), caching a 0x14-byte
// uv record per character at self->Glyph[i]. Downsamples each rendered glyph
// 8x in place in the scratch DIB, then writes it to the locked texture in its
// pixel format (0x15=A8R8G8B8, 0x1a=A4R4G4B4, else A8).
// FUNCTION: GP4 0x004727e0
int __fastcall GlyphCache_RenderChars(Unknown_004727e0* self, void* /*edx*/, int32_t font, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6) {
    BmpInfo_004727e0 bmi;
    uint32_t* zb = (uint32_t*)&bmi;
    for (int k = 0; k < 10; k++) zb[k] = 0;
    bmi.biSize = 0x28;
    bmi.biWidth = arg5;
    bmi.biHeight = -arg6;
    bmi.biPlanes = 1;
    bmi.biBitCount = 0x20;
    bmi.biCompression = 0;

    void* hdc = GP4_IAT(CreateCompatibleDC_004727e0, 0x5f0080)((void*)0);
    void* bits = (void*)0;
    void* hbm = GP4_IAT(CreateDIBSection_004727e0, 0x5f0084)(hdc, &bmi, 0, &bits, (void*)0, 0);
    GP4_IAT(SelectObject_004727e0, 0x5f0088)(hdc, hbm);
    void* oldFont = GP4_IAT(SelectObject_004727e0, 0x5f0088)(hdc, (void*)(uintptr_t)font);
    GP4_IAT(SetTextColor_004727e0, 0x5f008c)(hdc, 0xffffff);
    GP4_IAT(SetBkColor_004727e0, 0x5f0090)(hdc, 0);
    GP4_IAT(SetTextAlign_004727e0, 0x5f0094)(hdc, 0);
    GP4_IAT(SetMapMode_004727e0, 0x5f0098)(hdc, 1);

    Tex_004727e0* obj = self->Objects[arg2];
    int32_t locked[2];
    obj->Vtbl->LockRect(obj, 0, locked, (void*)0, 0);
    int32_t desc[8];
    obj->Vtbl->GetLevelDesc(obj, 0, desc);
    int32_t fmt = desc[0];

    int32_t bmpW = locked[0];
    char* sheet = (char*)(uintptr_t)locked[1];
    uint32_t* dib = (uint32_t*)bits;

    int32_t xpos = 0;
    int32_t ypos = 0;
    int32_t i = arg2 * arg3;
    int32_t end = i + arg4;
    if (i < end) {
        GlyphRec_004727e0** slot = &self->Glyph[i];
        do {
            uint16_t wch = (uint16_t)i;
            if (i >= 0x100) break;
            if (*slot == (GlyphRec_004727e0*)0) {
                *slot = (GlyphRec_004727e0*)GP4_IAT(HeapAlloc_004727e0, 0x5f02a8)(
                    GP4_IAT(GetProcessHeap_004727e0, 0x5f02a4)(), 0, 0x14);
                int32_t sz[2];
                GP4_IAT(GetTextExtentPoint32W_004727e0, 0x5f009c)(hdc, &wch, 1, sz);
                int32_t cw = sz[0] / 8;
                int32_t ch = sz[1] / 8;
                if ((uint32_t)(xpos + cw + 1) > (uint32_t)arg5) {
                    xpos = 0;
                    ypos += ch + 2;
                }
                for (int32_t r = 0; r < cw; r++)
                    for (int32_t q = 0; q < ch; q++)
                        dib[q * arg5 + r] = 0;
                GP4_IAT(ExtTextOutW_004727e0, 0x5f00a0)(hdc, 0, 0, 2, (void*)0, &wch, 1, (const int32_t*)0);
                GlyphRec_004727e0* rec = *slot;
                rec->SetId = (uint8_t)arg2;
                gp4::x87::Ext w = gp4::x87::ext_i64((int64_t)(uint32_t)arg5);
                gp4::x87::Ext h = gp4::x87::ext_i64((int64_t)(uint32_t)arg6);
                rec->U0 = gp4::x87::narrow_f32(gp4::x87::ext_i64((int64_t)(uint32_t)xpos) / w);
                rec->V0 = gp4::x87::narrow_f32(gp4::x87::ext_i64((int64_t)(uint32_t)ypos) / h);
                rec->U1 = gp4::x87::narrow_f32(gp4::x87::ext_i64((int64_t)(uint32_t)(xpos + cw)) / w);
                rec->V1 = gp4::x87::narrow_f32(gp4::x87::ext_i64((int64_t)(uint32_t)(ypos + ch)) / h);
                for (int32_t y = 0; y < ch * 8; y += 8) {
                    for (int32_t x = 0; x < cw * 8; x += 8) {
                        int32_t count = 0;
                        for (int32_t r = 0; r < 8; r++)
                            for (int32_t c = 0; c < 8; c++)
                                if (dib[(y + r) * arg5 + x + c] != 0) count++;
                        uint32_t cell;
                        if (GP4_GLOBAL(uint32_t, 0x009fa994) != 0 && GP4_GLOBAL(uint32_t, 0x009fa9e0) != 0)
                            cell = (uint32_t)(count * 255) >> 6;
                        else
                            cell = count > 45 ? 0xffu : 0u;
                        dib[(y >> 3) * arg5 + (x >> 3)] = cell;
                    }
                }
                if (fmt == 0x15) {
                    char* dst = sheet + (((uint32_t)(bmpW * ypos) >> 2) + (uint32_t)xpos) * 4;
                    int32_t stride = (bmpW / 4) * 4;
                    for (int32_t r = 0; r < ch; r++) {
                        uint32_t* d = (uint32_t*)dst;
                        for (int32_t c = 0; c < cw; c++) {
                            uint32_t cell = dib[r * arg5 + c];
                            if (GP4_GLOBAL(uint32_t, 0x009fa9e0) == 1) d[c] = cell << 24;
                            else if (cell == 0xff) d[c] = self->Color480;
                            else d[c] = 0;
                        }
                        dst += stride;
                    }
                } else if (fmt == 0x1a) {
                    char* dst = sheet + (((uint32_t)(bmpW * ypos) >> 1) + (uint32_t)xpos) * 2;
                    int32_t stride = (bmpW / 2) * 2;
                    for (int32_t r = 0; r < ch; r++) {
                        uint16_t* d = (uint16_t*)dst;
                        for (int32_t c = 0; c < cw; c++)
                            d[c] = (uint16_t)(dib[r * arg5 + c] << 12);
                        dst += stride;
                    }
                } else {
                    char* dst = sheet + bmpW * ypos + xpos;
                    for (int32_t r = 0; r < ch; r++) {
                        for (int32_t c = 0; c < cw; c++)
                            dst[c] = (char)(dib[r * arg5 + c]);
                        dst += bmpW;
                    }
                }
                xpos += cw + 1;
            }
            i++;
            slot++;
        } while (i < end);
    }
    obj->Vtbl->UnlockRect(obj, 0);
    GP4_IAT(DeleteObject_004727e0, 0x5f00b0)(hbm);
    GP4_IAT(SelectObject_004727e0, 0x5f0088)(hdc, oldFont);
    return GP4_IAT(DeleteDC_004727e0, 0x5f00b8)(hdc);
}
GP4_IMPL(0x004727e0, GlyphCache_RenderChars, "thiscall(ptr[0x490]:{0:ptr[16]:com=IDirect3DTexture8, 4:ptr[16]:com=IDirect3DTexture8, 0x480:u32}, i32, i32{=0,1}, i32{=255}, i32{=0x100}, i32{=0x100}, i32{=0x100}) -> i32; gfields={0x009fa994:u32{=0,1},0x009fa9e0:u32{=0,1,2}}; comfail=off; emu=skip:win32 CreateCompatibleDC+CreateDIBSection+GetTextExtentPoint32W+ExtTextOutW+SetTextAlign+SetMapMode+DeleteObject+DeleteDC")

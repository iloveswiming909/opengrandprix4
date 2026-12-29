#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
// Win32 ICONINFO, BITMAP and BITMAPINFO (a header and one colour).
struct ICONINFO_0050a360 {
    int32_t fIcon;
    uint32_t xHotspot, yHotspot;
    void* hbmMask;
    void* hbmColor;
};
struct BITMAP_0050a360 {
    int32_t bmType, bmWidth, bmHeight, bmWidthBytes;
    uint16_t bmPlanes, bmBitsPixel;
    void* bmBits;
};
struct BITMAPINFO_0050a360 {
    uint32_t biSize;
    int32_t biWidth, biHeight;
    uint16_t biPlanes, biBitCount;
    uint32_t biCompression, biSizeImage;
    int32_t biXPelsPerMeter, biYPelsPerMeter;
    uint32_t biClrUsed, biClrImportant;
    uint32_t bmiColors[1];
};
#pragma pack(pop)
static_assert(sizeof(BITMAP_0050a360) == 0x18 && sizeof(BITMAPINFO_0050a360) == 0x2c, "Win32 bitmap layouts");

typedef int32_t(__stdcall* GetIconInfo_t)(void* icon, ICONINFO_0050a360* info);
typedef int32_t(__stdcall* GetObjectA_t)(void* object, int32_t size, void* out);
typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int32_t(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* block);
typedef void*(__stdcall* GetDC_t)(void* window);
typedef void*(__stdcall* CreateCompatibleDC_t)(void* dc);
typedef void*(__stdcall* SelectObject_t)(void* dc, void* object);
typedef int32_t(__stdcall* GetDIBits_t)(void* dc, void* bitmap, uint32_t start, uint32_t lines, void* bits,
                                        BITMAPINFO_0050a360* info, uint32_t usage);
typedef int32_t(__stdcall* DeleteDC_t)(void* dc);

static void* AllocPixels(uint32_t width, uint32_t height) {
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, height * width * 4);
}

static const int32_t kFail = static_cast<int32_t>(0x80004005);

// Makes a Windows cursor the Direct3D device's cursor: reads the cursor's bitmaps as 32-bit pixels, draws them
// into an A8R8G8B8 surface (opaque where the mask is black, clear elsewhere) and hands it to the device with the
// hot spot. A black and white cursor has no colour bitmap: its mask bitmap is twice as high and holds the mask
// above the picture. The rows Windows returns run from the bottom up.
// Name: provisional, from the DirectX 8 SDK sample helper that does the same.
// FUNCTION: GP4 0x0050a360
int32_t __cdecl D3DUtil_SetDeviceCursor(IDirect3DDevice8* device, void* icon) {
    IDirect3DSurface8* surface = nullptr;
    void* colorDC = nullptr;
    uint32_t* colorBits = nullptr;
    int32_t hr = kFail;

    ICONINFO_0050a360 info;
    BITMAP_0050a360 maskBitmap;
    if (GP4_IAT(GetIconInfo_t, 0x005f0318)(icon, &info) != 0 &&
        GP4_IAT(GetObjectA_t, 0x005f007c)(info.hbmMask, sizeof(maskBitmap), &maskBitmap) != 0) {
        const uint32_t width = maskBitmap.bmWidth;
        const uint32_t maskHeight = maskBitmap.bmHeight;
        uint32_t height = maskHeight;
        const bool blackAndWhite = info.hbmColor == nullptr;
        if (blackAndWhite) height >>= 1;

        hr = device->CreateImageSurface(width, height, 0x15 /* D3DFMT_A8R8G8B8 */, &surface);
        if (hr >= 0) {
            uint32_t* maskBits = static_cast<uint32_t*>(AllocPixels(width, maskHeight));

            BITMAPINFO_0050a360 format = {};
            format.biSize = sizeof(format);
            format.biWidth = width;
            format.biHeight = maskHeight;
            format.biPlanes = 1;
            format.biBitCount = 32;
            format.biCompression = 0;

            const GetDC_t getDC = GP4_IAT(GetDC_t, 0x005f0358);
            void* maskDC = GP4_IAT(CreateCompatibleDC_t, 0x005f0080)(getDC(nullptr));
            if (maskDC == nullptr) {
                hr = kFail;
            } else {
                GP4_IAT(SelectObject_t, 0x005f0088)(maskDC, info.hbmMask);
                GP4_IAT(GetDIBits_t, 0x005f0030)(maskDC, info.hbmMask, 0, maskHeight, maskBits, &format, 0);
                if (!blackAndWhite) {
                    colorBits = static_cast<uint32_t*>(AllocPixels(width, height));
                    colorDC = GP4_IAT(CreateCompatibleDC_t, 0x005f0080)(getDC(nullptr));
                    if (colorDC != nullptr) {
                        GP4_IAT(SelectObject_t, 0x005f0088)(colorDC, info.hbmColor);
                        GP4_IAT(GetDIBits_t, 0x005f0030)(colorDC, info.hbmColor, 0, height, colorBits, &format, 0);
                    }
                }
                if (!blackAndWhite && colorDC == nullptr) {
                    hr = kFail;
                } else {
                    D3DLOCKED_RECT locked;
                    surface->LockRect(&locked, nullptr, 0);
                    uint32_t* out = static_cast<uint32_t*>(locked.pBits);   // the pitch is taken to be the width
                    for (uint32_t y = 0; y < height; y++) {
                        for (uint32_t x = 0; x < width; x++) {
                            const uint32_t pixel = (height - 1 - y) * width + x;
                            uint32_t color, mask;
                            if (blackAndWhite) {
                                color = maskBits[pixel];
                                mask = maskBits[(maskHeight - 1 - y) * width + x];
                            } else {
                                color = colorBits[pixel];
                                mask = maskBits[pixel];
                            }
                            *out++ = mask == 0 ? color | 0xff000000 : 0;
                        }
                    }
                    surface->UnlockRect();
                    hr = device->SetCursorProperties(info.xHotspot, info.yHotspot, surface);
                    if (hr >= 0) hr = 0;
                }
                if (colorDC != nullptr) GP4_IAT(DeleteDC_t, 0x005f00b8)(colorDC);
            }
            if (maskDC != nullptr) GP4_IAT(DeleteDC_t, 0x005f00b8)(maskDC);

            const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
            if (colorBits != nullptr) heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, colorBits);
            if (maskBits != nullptr) heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, maskBits);
        }
    }
    if (surface != nullptr) surface->Release();
    return hr;
}
GP4_IMPL(0x0050a360, D3DUtil_SetDeviceCursor,
    "cdecl(ptr[16]:com=IDirect3DDevice8, u32{=0x1357,0x2468}) -> i32; comfail=off:IDirect3DSurface8::LockRect")

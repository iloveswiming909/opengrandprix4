#include <gp4/gp4.h>
#include <gp4/d3d8.h>

typedef void (__stdcall* OutputDebugStringA_t)(const char*);

#pragma pack(push, 1)
struct Unknown_0044c990 { uint8_t Unknown00[8]; IDirect3DDevice8* Device; };
#pragma pack(pop)

// Copies a surface rectangle with IDirect3DDevice8::CopyRects. Formats must match; a size
// mismatch is warned about and the destination size is used.
// FUNCTION: GP4 0x0044c990
bool __fastcall FUN_0044c990(Unknown_0044c990* self, void* /*edx*/, IDirect3DSurface8* src,
                             const RECT_* srcRect, IDirect3DSurface8* dst, const RECT_* dstRect) {
    int32_t srcWidth = srcRect->right - srcRect->left;
    int32_t srcHeight = srcRect->bottom - srcRect->top;
    int32_t dstWidth = dstRect->right - dstRect->left;
    int32_t dstHeight = dstRect->bottom - dstRect->top;
    D3DSURFACE_DESC srcDesc;
    D3DSURFACE_DESC dstDesc;
    src->GetDesc(&srcDesc);
    dst->GetDesc(&dstDesc);
    if (srcDesc.Format != dstDesc.Format) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(
            GP4_ARRAY(const char, 0x0063e440));
        return false;
    }
    if (srcWidth == dstWidth && srcHeight == dstHeight) {
        POINT_ point;
        point.x = dstRect->left;
        point.y = dstRect->top;
        return self->Device->CopyRects(src, srcRect, 1, dst, &point) >= 0;
    }
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0063e480));
    POINT_ point;
    point.x = dstRect->left;
    point.y = dstRect->top;
    RECT_ rect = *srcRect;
    rect.bottom = srcRect->top + dstHeight;
    rect.right = srcRect->left + dstWidth;
    return self->Device->CopyRects(src, &rect, 1, dst, &point) >= 0;
}
GP4_IMPL(0x0044c990, FUN_0044c990, "thiscall(ptr[0x10]:{8:ptr[0x10]:com=IDirect3DDevice8}, ptr[0x10]:com=IDirect3DSurface8, ptr[0x10]:i32[0..2], ptr[0x10]:com=IDirect3DSurface8, ptr[0x10]:i32[0..2]) -> u8")

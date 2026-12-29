#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_004b1730 {
    uint8_t Unknown00[0x100];
    uint8_t* Buffer;
};
#pragma pack(pop)

// Unpacks a locked surface into the 32-bit work buffer, filters it with 0x004b1520 into the
// second half of that buffer, then packs the result back into the surface.
// FUNCTION: GP4 0x004b1730
bool __fastcall FUN_004b1730(Unknown_004b1730* self, void* /*edx*/, IDirect3DSurface8* surface)
{
    D3DSURFACE_DESC desc;
    D3DLOCKED_RECT locked;
    if (surface->GetDesc(&desc) < 0 || surface->LockRect(&locked, 0, 0x800) < 0) {
        return false;
    }
    const uint32_t height = desc.Height;
    const uint32_t width = desc.Width;
    uint8_t* const buffer = self->Buffer;
    uint8_t* const filtered = buffer + height * width * 4;
    const int32_t format = (int32_t)desc.Format - 0x15;
    switch (format) {
    case 0:
    case 1: {
        const int32_t pitch = locked.Pitch;
        uint8_t* dst = buffer;
        const uint8_t* row = (const uint8_t*)locked.pBits;
        for (uint32_t y = 0; y < height; y++) {
            const uint8_t* src = row;
            for (uint32_t x = 0; x < width; x++) {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst += 4;
                src += 4;
            }
            row += pitch;
        }
        break;
    }
    case 2: {
        uint8_t* dst = buffer;
        const uint32_t* src = (const uint32_t*)locked.pBits;
        const int32_t stride = locked.Pitch / 4;
        for (uint32_t y = 0; y < height; y++) {
            for (uint32_t x = 0; x < width >> 1; x++) {
                const uint32_t v = src[x];
                dst[0] = (uint8_t)((uint8_t)v << 3);
                dst[1] = (uint8_t)((uint8_t)(v >> 5) << 2);
                dst[2] = (uint8_t)((uint8_t)(v >> 11) << 3);
                dst[4] = (uint8_t)((uint8_t)(v >> 16) << 3);
                dst[5] = (uint8_t)((uint8_t)(v >> 21) << 2);
                dst[6] = (uint8_t)((uint8_t)(v >> 27) << 3);
                dst += 8;
            }
            src += stride;
        }
        break;
    }
    case 3:
    case 4: {
        uint8_t* dst = buffer;
        const uint32_t* src = (const uint32_t*)locked.pBits;
        const int32_t stride = locked.Pitch / 4;
        for (uint32_t y = 0; y < height; y++) {
            for (uint32_t x = 0; x < width >> 1; x++) {
                const uint32_t v = src[x];
                dst[0] = (uint8_t)((uint8_t)v << 3);
                dst[1] = (uint8_t)((uint8_t)(v >> 5) << 3);
                dst[2] = (uint8_t)((uint8_t)(v >> 10) << 3);
                dst[4] = (uint8_t)((uint8_t)(v >> 16) << 3);
                dst[5] = (uint8_t)((uint8_t)(v >> 21) << 3);
                dst[6] = (uint8_t)((uint8_t)(v >> 26) << 3);
                dst += 8;
            }
            src += stride;
        }
        break;
    }
    }

    gp4::cdecl_<0x004b1520, void>(buffer, width, height, filtered);

    switch (format) {
    case 0:
    case 1: {
        const int32_t stride = locked.Pitch / 4;
        const uint32_t* src = (const uint32_t*)filtered;
        uint32_t* dst = (uint32_t*)locked.pBits;
        for (uint32_t y = 0; y < height; y++) {
            for (uint32_t x = 0; x < width; x++) {
                dst[x] = *src++;
            }
            dst += stride;
        }
        break;
    }
    case 2: {
        const int32_t stride = locked.Pitch / 4;
        const uint8_t* src = filtered;
        uint32_t* dst = (uint32_t*)locked.pBits;
        for (uint32_t y = 0; y < height; y++) {
            for (uint32_t x = 0; x < width >> 1; x++) {
                uint32_t v = (uint32_t)(src[0] >> 3) | ((uint32_t)(src[1] & 0xfc) << 3);
                v |= (uint32_t)(src[2] & 0xf8) << 8;
                v |= (uint32_t)(src[4] & 0xf8) << 13;
                v |= (uint32_t)(src[5] & 0xfc) << 19;
                v |= (uint32_t)(src[6] & 0xf8) << 24;
                dst[x] = v;
                src += 8;
            }
            dst += stride;
        }
        break;
    }
    case 3:
    case 4: {
        const int32_t stride = locked.Pitch / 4;
        const uint8_t* src = filtered;
        uint32_t* dst = (uint32_t*)locked.pBits;
        for (uint32_t y = 0; y < height; y++) {
            for (uint32_t x = 0; x < width >> 1; x++) {
                uint32_t v = (uint32_t)(src[0] >> 3) | ((uint32_t)(src[1] & 0xf8) << 2);
                v |= (uint32_t)(src[2] & 0xf8) << 7;
                v |= (uint32_t)(src[4] & 0xf8) << 13;
                v |= (uint32_t)(src[5] & 0xf8) << 18;
                v |= (uint32_t)(src[6] & 0xf8) << 23;
                dst[x] = v;
                src += 8;
            }
            dst += stride;
        }
        break;
    }
    }
    surface->UnlockRect();
    return true;
}
GP4_IMPL(0x004b1730, FUN_004b1730, "thiscall(ptr[0x108]:{0x100:ptr[0x1000]+0x100:bytes}, ptr[16]:com=IDirect3DSurface8{w=1|2|4|8|16,h=2|4|8|16}) -> u8; maxinsn=200000; wall=1500")

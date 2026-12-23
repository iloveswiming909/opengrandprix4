#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_005cbea0 {
    IDirect3DTexture8* texture;
    uint8_t Unknown04[0x10c - 4];
    int32_t loaded;
    uint8_t Unknown110[0x118 - 0x110];
    float scaleU;
    float scaleV;
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

// Loads "<dir>Images\<id>.gpi" into a new power-of-two texture (16-bit A4R4G4B4 packed from 32-bit
// source pixels when the texture format is 0x1a, else raw 32-bit rows) and records the used UV scale.
// FUNCTION: GP4 0x005cbea0
void __fastcall FUN_005cbea0(Unknown_005cbea0* self, void* /*edx*/, int32_t id, int32_t width, int32_t height) {
    char name[16];
    char path[240];
    gp4::cdecl_<0x005db088, int>(name, GP4_ARRAY(const char, 0x00642998), id);
    strcpy(path, GP4_GLOBAL(const char*, 0x009ed5d4));
    strcat(path, "Images\\");
    strcat(path, name);
    strcat(path, ".gpi");
    int32_t stream = gp4::cdecl_<0x005c27a0, int32_t>(path, GP4_ARRAY(const char, 0x0063ea60));
    if (stream != 0) {
        int32_t v = width - 1;
        int32_t bits = 1;
        while (v != 1) {
            v >>= 1;
            bits++;
        }
        int32_t potW = v << bits;
        v = height - 1;
        bits = 1;
        while (v != 1) {
            v >>= 1;
            bits++;
        }
        int32_t potH = v << bits;
        v = width - 1;
        if (width <= height) v = height - 1;
        bits = 1;
        while (v != 1) {
            v >>= 1;
            bits++;
        }
        int32_t potMax = v << bits;
        self->texture = 0;
        self->scaleU = static_cast<float>(potMax) / static_cast<float>(potW);
        self->scaleV = static_cast<float>(potMax) / static_cast<float>(potH);
        if (GP4_D3D_DEVICE->CreateTexture(potW, potH, 1, 0, GP4_GLOBAL(uint32_t, 0x00b2e594), 1,
                                          &self->texture) != 0) {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)("Set Image Texture Failed!\n");
        }
        if (self->texture != 0) {
            GP4_ARRAY(uint8_t, 0x00b3d32c)[id] = 1;
            D3DLOCKED_RECT lr;
            self->texture->LockRect(0, &lr, 0, 0);
            uint8_t* row = static_cast<uint8_t*>(lr.pBits);
            if (GP4_GLOBAL(uint32_t, 0x00b2e594) == 0x1a) {
                for (int32_t y = 0; y < height; y++) {
                    uint8_t* dst = row;
                    for (int32_t x = 0; x < width; x++) {
                        uint8_t low;
                        uint8_t high;
                        gp4::cdecl_<0x005c2890, int>(&low, 1, 1, stream);
                        low >>= 4;
                        gp4::cdecl_<0x005c2890, int>(&high, 1, 1, stream);
                        low = static_cast<uint8_t>(low + (high & 0xf0));
                        *dst = low;
                        dst++;
                        gp4::cdecl_<0x005c2890, int>(&low, 1, 1, stream);
                        low >>= 4;
                        gp4::cdecl_<0x005c2890, int>(&high, 1, 1, stream);
                        low = static_cast<uint8_t>(low + (high & 0xf0));
                        *dst = low;
                        dst++;
                    }
                    if (y != height - 1) row += lr.Pitch;
                }
            } else {
                for (int32_t y = 0; y < height; y++) {
                    gp4::cdecl_<0x005c2890, int>(row, 1, width * 4, stream);
                    if (y != height - 1) row += lr.Pitch;
                }
            }
            self->texture->UnlockRect(0);
            self->loaded = 1;
            gp4::cdecl_<0x005c2940, int32_t>(stream);
        } else {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)("Texture Is NULL\n");
            gp4::cdecl_<0x005c2940, int32_t>(stream);
        }
    } else {
        OutputDebugStringA_t debugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
        debugString("Cannot Open Texture File!\n");
        debugString(path);
        debugString(GP4_ARRAY(const char, 0x0063e31c));
    }
}
GP4_IMPL(0x005cbea0, FUN_005cbea0,
         "thiscall(ptr[0x120]:bytes, i32[0..63], i32[2..20], i32[2..20]) -> void; globals=layout=d3ddev_00b2e808; gfields={0x00b2e594:u32{=0x1a,0x15}}; comfail=off:IDirect3DTexture8::LockRect; emu=skip:win32 ReadFile+GetTimeZoneInformation")

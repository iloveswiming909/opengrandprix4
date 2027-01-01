#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004526a0 {
    uint8_t Unknown00[0x298];
    int32_t Value298;
    int32_t Value29c;
    uint8_t Unknown2a0[0x88];
    uint8_t Value328;
};
#pragma pack(pop)

// Derives the ".col" file name from a track file name and loads the collision mesh when it
// differs from the one already loaded.
// FUNCTION: GP4 0x004526a0
uint8_t __fastcall FUN_004526a0(Unknown_004526a0* self, void* /*edx*/, const char* name) {
    char path[0x200];
    self->Value298 = -1;
    self->Value29c = -1;
    char* out = path;
    char c;
    do {
        c = *name++;
        *out++ = c;
    } while (c != 0);
    gp4::cdecl_<0x0046f430, void>(path);
    char* ext = gp4::cdecl_<0x005db400, char*>(path, reinterpret_cast<const char*>(0x0063ee08));
    if (ext != 0) {
        const char* src = GP4_ARRAY(const char, 0x0063ee00);
        do {
            c = *src++;
            *ext++ = c;
        } while (c != 0);
    }
    if (gp4::cdecl_<0x005dc930, int>(GP4_ARRAY(char, 0x009fb0d0), path) == 0) {
        self->Value328 = 0;
        return 0;
    }
    gp4::cdecl_<0x004521d0, void>();
    if (gp4::cdecl_<0x00451d40, uint8_t>(path) == 0) {
        GP4_GLOBAL(uint8_t, 0x009fb0d0) = 0;
        return 0;
    }
    self->Value328 = 0;
    return 1;
}
GP4_IMPL(0x004526a0, FUN_004526a0, "thiscall(ptr[0x330]:bytes, ptr[0x40]:{0:u8{=0x61,0x41}, 1:u8{=0x2e}, 2:u8{=0x67}, 3:u8{=0x70}, 4:u8{=0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x34,0x35}, 5:u8{=0}}) -> u8; gfields={0x009fb0d0:u8{=0x61}, 0x009fb0d1:u8{=0x2e}, 0x009fb0d2:u8{=0x63}, 0x009fb0d3:u8{=0x6f}, 0x009fb0d4:u8{=0x6c}, 0x009fb0d5:u8{=0}}; model=0x4521d0+0x451d40")

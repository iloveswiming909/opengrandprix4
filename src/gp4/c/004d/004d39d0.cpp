#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d39d0 {
    uint8_t Unknown00[4];
    uint8_t Count04;
    uint8_t Unknown05[3];
    uint32_t Values08[0x15];
    int16_t First5c[0x15];
    int16_t Second86[0x15];
    char NamesB0[0x15][0x20];
};
#pragma pack(pop)

// Loads the optional reverb data file for a track: "REVO", a capped count, then per-entry name and value fields.
// FUNCTION: GP4 0x004d39d0
int __fastcall FUN_004d39d0(Unknown_004d39d0* self, void* /*edx*/, int trackIndex) {
    char path[0x40];
    const char* trackName = GP4_ARRAY(const char, 0x00645720) + (static_cast<uint32_t>(trackIndex) & 0xff) * 0x18;
    gp4::cdecl_<0x005db088, int>(path, GP4_ARRAY(const char, 0x00660484), trackName);
    int file = gp4::cdecl_<0x004d4690, int>(path, 0);
    self->Count04 = 0;
    if (file == 0) {
        return 0;
    }

    uint32_t magic = 0;
    gp4::cdecl_<0x004d4790, uint32_t>(file, &magic, 4);
    if (magic == GP4_GLOBAL(uint32_t, 0x0066047c)) {
        uint32_t count = gp4::cdecl_<0x005ac5d0, uint32_t>(file);
        if (count > 0x15) {
            count = 0x15;
        }
        for (int32_t i = 0; i < static_cast<int32_t>(count); i++) {
            gp4::cdecl_<0x004d4790, uint32_t>(file, self->NamesB0[i], 0x20);
            self->Values08[i] = gp4::cdecl_<0x005ac5d0, uint32_t>(file);
            self->First5c[i] = static_cast<int16_t>(gp4::cdecl_<0x005ac5d0, uint32_t>(file));
            self->Second86[i] = static_cast<int16_t>(gp4::cdecl_<0x005ac5d0, uint32_t>(file));
            if (self->First5c[i] == -1) {
                break;
            }
            self->Count04++;
        }
    }
    return gp4::cdecl_<0x004d4710, int>(file);
}
GP4_IMPL(0x004d39d0, FUN_004d39d0, "thiscall(ptr[0x360]:bytes, i32[0..16]) -> i32; model=0x4d4690+0x4d4790+0x5ac5d0+0x4d4710")

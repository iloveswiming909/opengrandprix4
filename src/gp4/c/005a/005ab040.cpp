#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005ab040 {
    uint8_t Unknown00[0x72];
    uint8_t Flag72;
};
#pragma pack(pop)

// When the byte argument differs from the byte at +0x72, stores it there, queries 0x005aaf70 and, if that
// returns 1, runs 0x005aa600. Returns 0.
// Callers can read edx after the call, so edx is passed along and returned with eax as the original leaves it.
// FUNCTION: GP4 0x005ab040
uint64_t __fastcall FUN_005ab040(Unknown_005ab040* self, uint32_t edx, int32_t value)  {
    uint8_t v = static_cast<uint8_t>(value);
    if (v != self->Flag72) {
        self->Flag72 = v;
        const uint64_t ready = reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005aaf70)(self, edx);
        edx = static_cast<uint32_t>(ready >> 32);
        if (static_cast<uint8_t>(ready) == 1) {
            edx = static_cast<uint32_t>(reinterpret_cast<uint64_t(__fastcall*)(void*, uint32_t)>(0x005aa600)(self, edx) >> 32);
        }
    }
    return static_cast<uint64_t>(edx) << 32;
}
GP4_IMPL(0x005ab040, FUN_005ab040, "thiscall(ptr[0x100]:layout=voice_005aaf70, i32[0..3]) -> i32")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005ab040 {
    uint8_t Unknown00[0x72];
    uint8_t Flag72;
};
#pragma pack(pop)

// When the byte argument differs from the byte at +0x72, stores it there, queries 0x005aaf70 and, if that
// returns 1, runs 0x005aa600. Returns 0.
// FUNCTION: GP4 0x005ab040
int32_t __fastcall FUN_005ab040(Unknown_005ab040* self, void* /*edx*/, int32_t value) {
    uint8_t v = static_cast<uint8_t>(value);
    if (v != self->Flag72) {
        self->Flag72 = v;
        uint8_t r = static_cast<uint8_t>(gp4::thiscall_<0x005aaf70, uint32_t>(self));
        if (r == 1) {
            gp4::thiscall_<0x005aa600, int32_t>(self);
        }
    }
    return 0;
}
GP4_IMPL(0x005ab040, FUN_005ab040, "thiscall(ptr[0x100]:layout=voice_005aaf70, i32[0..3]) -> i32")

#include <gp4/gp4.h>

// Returns 1 as soon as one of the four sub-objects at +0xd0 (non-null) answers true from 0x005d1f80, else 0.
// FUNCTION: GP4 0x005d8380
uint8_t __fastcall FUN_005d8380(uint8_t* self, void* /*edx*/) {
    void** slot = reinterpret_cast<void**>(self + 0xd0);
    for (int32_t i = 0; i < 4; i++) {
        if (slot[i] != nullptr) {
            if (gp4::thiscall_<0x005d1f80, uint8_t>(slot[i]) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
GP4_IMPL(0x005d8380, FUN_005d8380, "thiscall(ptr[0x100]:{0xd0*4/4:nptr[0x20]:{0xc:nptr[0x20]:{0x8:nptr[0x20]:{0x8:u32{=0}, 0x10:u32{0x9,0xa,0xb}}, 0x10:u32{0x9,0xa,0xb}}, 0x10:u32{0x9,0xa,0xb}}}) -> u8")

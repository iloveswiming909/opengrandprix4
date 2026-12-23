#include <gp4/gp4.h>

// Resets the text-capture index and row key, then, when a control map is current, looks up the control id
// for the item tag byte at +0xc of `item` and stores it in 0x00aa3574.
// FUNCTION: GP4 0x004fd700
void __stdcall FUN_004fd700(const uint8_t* item) {
    const uint32_t map = GP4_GLOBAL(uint32_t, 0x00aa2d38);
    GP4_GLOBAL(int, 0x00669ed8) = 0;
    GP4_GLOBAL(int, 0x00aa2d48) = 0;
    if (map != 0u) {
        GP4_GLOBAL(int, 0x00aa3574) = gp4::stdcall_<0x004fd5b0, int>(map, static_cast<uint32_t>(item[0xc]));
    }
}
GP4_IMPL(0x004fd700, FUN_004fd700, "stdcall(ptr[0x20]:{0xc:u8{0,1,2,3}}) -> void; gfields={0x00aa2d38:nptr[0x100]:u32{0,1,2,3}}")

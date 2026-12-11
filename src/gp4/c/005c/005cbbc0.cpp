#include <gp4/gp4.h>

// Reads a record from stream `handle`: header fields at +0x1c, +0x20, +0x24, the entry count at +0x18,
// then count 32-bit entries into a freshly allocated table stored at +0x28; newer file versions
// (global 0x00b2ec24) add the dword at +0x2c and the byte at +0x0c.
// FUNCTION: GP4 0x005cbbc0
void __fastcall FUN_005cbbc0(uint8_t* self, void* /*edx*/, int32_t handle) {
    gp4::thiscall_<0x005cadd0, void>(self, handle);
    gp4::cdecl_<0x005c2890, int32_t>(self + 0x1c, 4, 1, handle);
    gp4::cdecl_<0x005c2890, int32_t>(self + 0x20, 4, 1, handle);
    gp4::cdecl_<0x005c2890, int32_t>(self + 0x24, 4, 1, handle);
    int32_t* count = reinterpret_cast<int32_t*>(self + 0x18);
    gp4::cdecl_<0x005c2890, int32_t>(count, 4, 1, handle);
    void* table = gp4::cdecl_<0x00446a40, void*>(static_cast<uint32_t>(*count) << 2);
    *reinterpret_cast<void**>(self + 0x28) = table;
    gp4::cdecl_<0x005c2890, int32_t>(table, 4, *count, handle);
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x401) {
        gp4::cdecl_<0x005c2890, int32_t>(self + 0x2c, 4, 1, handle);
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x403) {
        gp4::cdecl_<0x005c2890, int32_t>(self + 0x0c, 1, 1, handle);
    }
}
GP4_IMPL(0x005cbbc0, FUN_005cbbc0, "thiscall(ptr[0x100]:bytes, i32[0..3]) -> void; gfields={0x00b2ec24:i32{=0x400,0x401,0x403}, 0x00b4771b*4/1:u8{=0}, 0x00b476b0*4/4:i32[0x400..0x800], 0x00b476d0*4/4:i32{=0}, 0x00b47670*4/4:ptr[0x1000]:u32[1..0x40]}")

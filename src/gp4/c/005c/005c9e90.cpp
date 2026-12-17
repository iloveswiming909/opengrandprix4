#include <gp4/gp4.h>

// Releases the array of 0x28-byte elements at +0x3d8 (count at +0x3c4): calls 0x005c8ff0 on each
// element, runs the array-destructor helper 0x005dbbb0 with the element destructor 0x005ae990,
// frees the block (which starts 4 bytes before the array) and clears the pointer.
// FUNCTION: GP4 0x005c9e90
void __fastcall FUN_005c9e90(void* self, void* /*edx*/) {
    uint8_t* b = reinterpret_cast<uint8_t*>(self);
    if (GP4_FIELD(uint32_t, self, 0x3d8) != 0) {
        for (int32_t i = 0; i < GP4_FIELD(int32_t, self, 0x3c4); i++) {
            uint8_t* arr = reinterpret_cast<uint8_t*>(GP4_FIELD(uint32_t, self, 0x3d8));
            gp4::thiscall_<0x005c8ff0, void>(arr + i * 0x28);
        }
        uint32_t* arr = reinterpret_cast<uint32_t*>(GP4_FIELD(uint32_t, self, 0x3d8));
        if (arr != nullptr) {
            gp4::stdcall_<0x005dbbb0, int32_t>(arr, 0x28, arr[-1], 0x005ae990);
            gp4::cdecl_<0x00446a60, int32_t>(arr - 1);
        }
        GP4_FIELD(uint32_t, self, 0x3d8) = 0;
    }
    (void)b;
}
GP4_IMPL(0x005c9e90, FUN_005c9e90, "thiscall(ptr[0x400]:{0x3c4:i32[0..3], 0x3d8:nptr[0x100]+4:{0:u32[0..3]}}) -> void")

#include <gp4/gp4.h>

// When byte +0x8d is 0 returns 1. Otherwise stores the six arguments as words at +0x90..+0x9a and,
// unless the voice index word at +0x54 is -1 (returns 0), calls slot +0xc0 of the object at +0x1c
// with that index and the six arguments, returning its result.
// FUNCTION: GP4 0x005ab420
int32_t __fastcall FUN_005ab420(void* self, void* /*edx*/, int32_t a1, int32_t a2, int32_t a3,
                                int32_t a4, int32_t a5, int32_t a6)
{
    if (GP4_FIELD(uint8_t, self, 0x8d) == 0) {
        return 1;
    }
    GP4_FIELD(int16_t, self, 0x96) = static_cast<int16_t>(a4);
    GP4_FIELD(int16_t, self, 0x90) = static_cast<int16_t>(a1);
    GP4_FIELD(int16_t, self, 0x98) = static_cast<int16_t>(a5);
    const int16_t index = GP4_FIELD(int16_t, self, 0x54);
    GP4_FIELD(int16_t, self, 0x92) = static_cast<int16_t>(a2);
    GP4_FIELD(int16_t, self, 0x94) = static_cast<int16_t>(a3);
    GP4_FIELD(int16_t, self, 0x9a) = static_cast<int16_t>(a6);
    if (index == -1) {
        return 0;
    }
    typedef int32_t(__fastcall* Slot_t)(void*, void*, int16_t, int32_t, int32_t, int32_t, int32_t,
                                        int32_t, int32_t);
    void* sound = GP4_FIELD(void*, self, 0x1c);
    const Slot_t slot = *reinterpret_cast<Slot_t*>(*reinterpret_cast<uint8_t**>(sound) + 0xc0);
    return slot(sound, nullptr, index, a1, a2, a3, a4, a5, a6);
}
GP4_IMPL(0x005ab420, FUN_005ab420, "thiscall(ptr[0x100]:{*bytes, 0x1c:ptr[0x290]:layout=sound_005f9eb8, 0x54:u16{=0xffff,0,1,7}, 0x8d:u8{=0,1,1}}, i32, i32, i32, i32, i32, i32) -> i32")

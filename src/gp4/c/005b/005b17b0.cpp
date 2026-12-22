#include <gp4/gp4.h>
#include <gp4/types/SampleBank.h>
#include <gp4/types/Class_005f9c08.h>

typedef void(__fastcall* DestructorFn)(void* self, void* edx, int32_t flags);

// Moves `count` voices from bank `a` starting at `src` to bank `b` at `dst`: for each index, when
// the source entry exists its destination entry is deleted through its vtable slot 0, the voice is
// inserted into `b` (0x005b1b90) and the source slot is cleared. Returns 0 on success, 1 when a
// bank is null or the ranges exceed its count.
// FUNCTION: GP4 0x005b17b0
int32_t __stdcall FUN_005b17b0(SampleBank* a, SampleBank* b, uint32_t src, uint32_t count, uint32_t dst) {
    if (a == nullptr) {
        return 1;
    }
    if (b == nullptr) {
        return 1;
    }
    if (static_cast<uint16_t>(src) > a->count_004) {
        return 1;
    }
    if (static_cast<uint32_t>(static_cast<uint16_t>(src)) + static_cast<uint16_t>(count) >
        static_cast<uint32_t>(a->count_004)) {
        return 1;
    }
    if (static_cast<uint16_t>(dst) > b->count_004) {
        return 1;
    }
    if (static_cast<uint32_t>(static_cast<uint16_t>(dst)) + static_cast<uint16_t>(count) >
        static_cast<uint32_t>(b->count_004)) {
        return 1;
    }
    if (static_cast<uint16_t>(count) == 0) {
        return 0;
    }
    const uint32_t delta = dst - src;
    uint32_t remaining = static_cast<uint16_t>(count);
    uint32_t index = src;
    do {
        Class_005f9c08* voice = reinterpret_cast<Class_005f9c08*>(
            gp4::thiscall_<0x005b1b70, int32_t>(a, static_cast<int32_t>(index)));
        if (voice != nullptr) {
            const uint32_t otherIndex = delta + index;
            Class_005f9c08* other = reinterpret_cast<Class_005f9c08*>(
                gp4::thiscall_<0x005b1b70, int32_t>(b, static_cast<int32_t>(otherIndex)));
            if (other != nullptr) {
                const void* vtable = other->vtable;
                reinterpret_cast<DestructorFn>(*reinterpret_cast<const uint32_t*>(vtable))(
                    other, const_cast<void*>(vtable), 1);
            }
            const int32_t voiceValue = static_cast<int32_t>(reinterpret_cast<uint32_t>(voice));
            gp4::thiscall_<0x005b1b90, int32_t>(b, static_cast<int32_t>(otherIndex), voiceValue);
            gp4::thiscall_<0x005b1b90, int32_t>(a, static_cast<int32_t>(index), 0);
        }
        index++;
        remaining--;
    } while (remaining != 0);
    return 0;
}
GP4_IMPL(0x005b17b0, FUN_005b17b0,
         "stdcall(nptr[0x20]:{0:u32{=0x005f9e88}, 4:u16[0..8], 8:ptr[0x18]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16{=16}, 8:ptr[0x40]:{0*16/4:nptr[0x100]:{0:ptr[0x40]:{0:u32{=0x005a82b0}}}}, 0xc:ptr[0x20]:bytes}, 0xc:nptr[0x20]:bytes}, "
         "nptr[0x20]:{0:u32{=0x005f9e88}, 4:u16[0..8], 8:ptr[0x18]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16{=16}, 8:ptr[0x40]:{0*16/4:nptr[0x100]:{0:ptr[0x40]:{0:u32{=0x005a82b0}}}}, 0xc:ptr[0x20]:bytes}, 0xc:nptr[0x20]:bytes}, "
         "i32[0..3], i32[0..3], i32[0..3]) -> i32")

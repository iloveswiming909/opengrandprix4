#include <gp4/gp4.h>

typedef int32_t(__fastcall* DeleteFn)(void* obj, void* edx, int flags);

static inline int32_t DeleteObject(uint32_t obj, int32_t prev) {
    if (obj != 0u) {
        uint32_t vtbl = *reinterpret_cast<uint32_t*>(obj);
        return reinterpret_cast<DeleteFn>(*reinterpret_cast<uint32_t*>(vtbl))(reinterpret_cast<void*>(obj), nullptr, 1);
    }
    return prev;
}

// Destructor body: stamps the vtable, calls the empty routine 0x005ae990, then deletes the owned
// child objects (+0x208, the slots at +0x20c (6 minus the count at +0x26c), +0x224, +0x228, +0x22c),
// releases the object at +0x204 through vtable slot 0x2c and clears +0x238. The result is whatever
// the last call left in eax (the destructor callers read it).
// FUNCTION: GP4 0x004d6620
int32_t __fastcall GPAudio_Destructor(uint8_t* self, void* /*edx*/) {
    *reinterpret_cast<uint32_t*>(self) = 0x005f0f4c;
    int32_t r = gp4::cdecl_<0x005ae990, int32_t>();
    r = DeleteObject(*reinterpret_cast<uint32_t*>(self + 0x208), r);
    for (int i = 0; i < 6 - static_cast<int>(self[0x26c]); i++) {
        r = DeleteObject(*reinterpret_cast<uint32_t*>(self + 0x20c + i * 4), r);
    }
    r = DeleteObject(*reinterpret_cast<uint32_t*>(self + 0x224), r);
    r = DeleteObject(*reinterpret_cast<uint32_t*>(self + 0x228), r);
    r = DeleteObject(*reinterpret_cast<uint32_t*>(self + 0x22c), r);
    uint32_t owner = *reinterpret_cast<uint32_t*>(self + 0x204);
    if (owner != 0u) {
        uint32_t vtbl = *reinterpret_cast<uint32_t*>(owner);
        r = reinterpret_cast<DeleteFn>(*reinterpret_cast<uint32_t*>(vtbl + 0x2c))(reinterpret_cast<void*>(owner), nullptr, 1);
    }
    *reinterpret_cast<uint32_t*>(self + 0x238) = 0;
    return r;
}
GP4_IMPL(0x004d6620, GPAudio_Destructor, "thiscall(ptr[0x280]:{0x26c:u8[0..8], 0x204:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}, 0x2c:u32{=0x0046b3c0}}}, 0x208:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 0x20c*6/4:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 0x224:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 0x228:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}, 0x22c:nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}}) -> i32")

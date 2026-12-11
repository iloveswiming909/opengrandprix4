#include <gp4/gp4.h>

// Initialiser: resolves the owner chain +0x58 -> +0x74 and caches its +0x258 block (+0x14) and +0x238 value
// in this. Returns 1 when either link is null, otherwise calls 0x005a8950(6) and 0x004d39d0 on the
// embedded object at +0x78 with the byte at +0x3c of the block, clears +0x3cd and returns 0.
// FUNCTION: GP4 0x004cd6f0
int32_t __fastcall FUN_004cd6f0(uint8_t* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    uint8_t* owner = *reinterpret_cast<uint8_t**>(self + 0x58);
    *reinterpret_cast<uint8_t**>(self + 0x68) = owner;
    if (owner == nullptr) {
        return 1;
    }
    uint8_t* inner = *reinterpret_cast<uint8_t**>(owner + 0x74);
    *reinterpret_cast<uint8_t**>(self + 0x6c) = inner;
    if (inner == nullptr) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(self + 0x70) = *reinterpret_cast<uint32_t*>(inner + 0x258) + 0x14;
    uint32_t held = *reinterpret_cast<uint32_t*>(inner + 0x238);
    *reinterpret_cast<uint32_t*>(self + 0x74) = held;
    // 0x005a8950 is entered with ecx still holding that value; it uses it as `this`.
    gp4::Regs c = {};
    c.ecx = held;
    const uint32_t args[1] = {6};
    gp4::call_regs_stdcall(0x005a8950, c, args);
    uint8_t flag = *reinterpret_cast<uint8_t*>(*reinterpret_cast<uint32_t*>(self + 0x70) + 0x3c);
    gp4::thiscall_<0x004d39d0, int32_t>(self + 0x78, static_cast<int32_t>(flag));
    self[0x3cd] = 0;
    return 0;
}
GP4_IMPL(0x004cd6f0, FUN_004cd6f0, "thiscall(ptr[0x400]:{0x58:nptr[0x80]:{0x74:nptr[0x260]:{0x258:ptr[0x60]:{0x50:u8{=0,1,2,3}}, 0x238:ptr[0x100]:{0:ptr[0xe0]:{0xd8:u32{=0x005ae990}}}}}}) -> i32")

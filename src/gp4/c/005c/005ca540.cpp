#include <gp4/gp4.h>

// Grows the table at +0x3d4 to at least index+1 entries (0x005ca440), then stores `value` at table[index].
// eax is index+1 on entry to the grow routine and stays that unless it changes it; the only caller
// ignores eax, edx and the flags and reloads ecx.
// FUNCTION: GP4 0x005ca540
uint32_t __fastcall FUN_005ca540(uint8_t* self, void* /*edx*/, int32_t index, int32_t value) {
    gp4::Regs c = {};
    c.ecx = (uint32_t)self;
    c.eax = (uint32_t)(index + 1);
    const uint32_t args[1] = {(uint32_t)(index + 1)};
    gp4::call_regs_stdcall(0x005ca440, c, args);
    int32_t* table = *(int32_t**)(self + 0x3d4);
    table[index] = value;
    return c.eax;
}
GP4_IMPL(0x005ca540, FUN_005ca540, "thiscall(ptr[0x400]:{0x164:i32[0..6], 0x3d4:ptr[0x40]:bytes}, i32[0..3], i32) -> u32")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005be1d0 {
    uint8_t Unknown00[0x28];
    uint32_t Value28;
    uint8_t Unknown2c[0x5a8];
    uint32_t Value5d4;
    uint8_t Unknown5d8[0x28];
};
#pragma pack(pop)

// Looks up a record with 0x005bcd00 on the object at 0x00b471c4 (index +0x5d4), then calls 0x005b7bf0
// on the object at 0x00b2ea18 with the record's field +0x24 (stdcall, five arguments).
// FUNCTION: GP4 0x005be1d0
uint32_t __fastcall FUN_005be1d0(Unknown_005be1d0* self, void* /*edx*/) {
    uint32_t rec = gp4::thiscall_<0x005bcd00, uint32_t>(GP4_GLOBAL(void*, 0x00b471c4), self->Value5d4);
    gp4::Regs c = {};
    c.ecx = 0x00b2ea18;
    const uint32_t args[5] = {9, self->Value5d4, rec + 0x24, self->Value28, 3};
    gp4::call_regs_stdcall(0x005b7bf0, c, args);
    return c.eax;
}
GP4_IMPL(0x005be1d0, FUN_005be1d0, "thiscall(ptr[0x600]:{0x5d4:i32[0..0x38]}) -> u32; globals=fuzz:i32; gfields={0x00b471c4:ptr[0x400]:bytes}")

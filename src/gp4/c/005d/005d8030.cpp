#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa9d4.h>

// Passes the values at +0x724/+0x72c to the member at +0xe0, updates the member at +0x120 through its vtable slots
// +0x38 and +0x3c (the latter with +0x70c scaled by the float at 0x005fa130, truncated), then 0x005ced00.
// The spec pins +0x724/+0x72c to the member's current values, so only the callees' early-return paths run.
// FUNCTION: GP4 0x005d8030
void __fastcall FUN_005d8030(Class_005fa9d4* self, void* /*edx*/) {
    gp4::thiscall_<0x005cd650, int>(&self->member_0e0, self->field_724);
    gp4::thiscall_<0x005cd6f0, int>(&self->member_0e0, self->field_72c);
    typedef void(__fastcall* Slot_t)(void*, void*, int32_t, int32_t);
    void* member = &self->member_120;
    const uint32_t* vt = *reinterpret_cast<const uint32_t* const*>(member);
    reinterpret_cast<Slot_t>(vt[0x38 / 4])(member, nullptr, self->field_71c, 0);
    gp4::x87::Ext scaled = gp4::x87::ext_f32(self->field_70c) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa130));
    vt = *reinterpret_cast<const uint32_t* const*>(member);
    gp4::Regs regs{};
    regs.st_in = 1;
    gp4::x87::set_in_st(regs, 0, scaled);
    gp4::call_regs(0x005daabc, regs);
    reinterpret_cast<Slot_t>(vt[0x3c / 4])(member, nullptr, (int32_t)regs.eax, 0);
    gp4::thiscall_<0x005ced00, void>(self);
}
#define V_ "u32{=0x005a8350}"
GP4_IMPL(0x005d8030, FUN_005d8030, "thiscall(ptr[0x740]:{*bytes, 0:ptr[0x40]:{4:" V_ ", 0xc:" V_ ", 0x20:" V_ "}, 0xf0:u32{=1}, 0xf4:u32{=3}, 0x724:u32{=3}, 0x72c:u32{=1}, 0x120:ptr[0x40]:{0x38:u32{=0x005a82a0}, 0x3c:u32{=0x005a82a0}}, 0x70c:f32[-1000..1000]}) -> void; comfail=off")

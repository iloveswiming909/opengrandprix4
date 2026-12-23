#include <gp4/gp4.h>
#include <gp4/types/Class_005fa2f8.h>

// Stores `value` for slot 0..2 at +0x364/+0x374/+0x384 (only when the low byte of `keep` is set) and at
// +0x36c/+0x37c/+0x38c. Slot 0 passes it to 0x005cd6f0 on the member at +0xe0; slots 1 and 2 call
// virtual slot +0x28 of the embedded object at +0x180 with (0 or 1, value, keep).
// FUNCTION: GP4 0x005ca340
int32_t __stdcall FUN_005ca340_impl(int32_t slot, uint32_t value, uint32_t keep);
int32_t __fastcall FUN_005ca340(Class_005fa2f8* self, void* /*edx*/, int32_t slot, uint32_t value, uint32_t keep) {
    typedef int32_t(__fastcall * Slot28)(void*, void*, int32_t, uint32_t, uint32_t);
    if (static_cast<uint8_t>(keep) != 0) {
        switch (slot) {
        case 0:
            GP4_FIELD(uint32_t, self, 0x364) = value;
            break;
        case 1:
            GP4_FIELD(uint32_t, self, 0x374) = value;
            break;
        case 2:
            GP4_FIELD(uint32_t, self, 0x384) = value;
            break;
        }
    }
    void* sub = &self->member_180;
    switch (slot) {
    case 0:
        GP4_FIELD(uint32_t, self, 0x36c) = value;
        {
            gp4::Regs regs{};
            regs.eax = value;
            regs.ecx = reinterpret_cast<uint32_t>(&self->member_0e0);
            gp4::call_regs_stdcall(0x005cd6f0, regs, {value});
            return regs.eax;
        }
    case 1: {
        const uint32_t* vptr = *reinterpret_cast<const uint32_t**>(sub);
        GP4_FIELD(uint32_t, self, 0x37c) = value;
        return reinterpret_cast<Slot28>(vptr[0x28 / 4])(sub, 0, 0, value, keep);
    }
    case 2: {
        const uint32_t* vptr = *reinterpret_cast<const uint32_t**>(sub);
        GP4_FIELD(uint32_t, self, 0x38c) = value;
        return reinterpret_cast<Slot28>(vptr[0x28 / 4])(sub, 0, 1, value, keep);
    }
    }
    return value;
}
GP4_IMPL(0x005ca340, FUN_005ca340, "thiscall(ptr[0x400]:{*bytes, 0xe0:u32{=0}, 0xf0:u32{=0,5}, 0xf4:u32{=0}, 0xfc:u32{=0}, 0x108:u32{=0}, 0x180:u32{=0x005fa8cc}, 0x194:u32{=0}, 0x19c:u32{=0}, 0x1a8:u32{=0}, 0x260:u32{=0}, 0x274:u32{=0}, 0x27c:u32{=0}, 0x288:u32{=0}, 0x2a0:u32{=0}, 0x2b4:u32{=0}, 0x2bc:u32{=0}, 0x2c8:u32{=0}}, i32[0..3], u32{=0,5}, u32{0,1,0x100,0x101}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")

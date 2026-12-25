#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005c0370 {
    uint8_t Unknown00[0x44];
    float Value44;
    float Value48;
    uint8_t Flag4c;
};
#pragma pack(pop)

static int32_t ftol(const gp4::x87::Ext& value) {
    gp4::Regs regs{};
    regs.st_in = 1;
    gp4::x87::set_in_st(regs, 0, value);
    gp4::call_regs(0x005daabc, regs);
    return static_cast<int32_t>(regs.eax);
}

// FUNCTION: GP4 0x005c0370
int __fastcall FUN_005c0370(Unknown_005c0370* self, void* /*edx*/) {
    using namespace gp4::x87;
    const Ext g0 = ext_f32(GP4_GLOBAL(float, 0x005fa0d0));
    const Ext g1 = ext_f32(GP4_GLOBAL(float, 0x005fa0c4));
    const Ext g110 = ext_f32(GP4_GLOBAL(float, 0x005fa110));
    const Ext g130 = ext_f32(GP4_GLOBAL(float, 0x005fa130));

    const Ext x = (ext(gp4::cdecl_<0x005c0260, double>()) - ext_f32(self->Value48)) / ext_f32(self->Value44);
    const float y = narrow_f32(x);

    if ((fcom(x, g0) & 0x4100u) == 0) {
        return static_cast<int32_t>(static_cast<uint32_t>(gp4::thiscall_<0x005cd4d0, int>(self)) & 0xffffff00u);
    }
    if ((fcom(ext_f32(y), g1) & 0x0100u) == 0) {
        if ((fcom(ext_f32(y), g0) & 0x0100u) == 0) {
            return static_cast<int32_t>(static_cast<uint32_t>(gp4::thiscall_<0x005cd4d0, int>(self)) & 0xffffff00u);
        }
    }

    float local = 0.0f;
    if (self->Flag4c != 0) {
        local = narrow_f32(g0 - ext_f32(local));
    }
    const int32_t level = ftol((g0 - ext_f32(local)) * g130);
    gp4::Regs regs{};
    regs.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GP4_ARRAY(uint8_t, 0x00b30498)));
    const uint32_t args[3] = {static_cast<uint32_t>(level), 1u, 0u};
    gp4::call_regs_stdcall(0x005bc080, regs, args);

    const int32_t shifted = static_cast<int32_t>(static_cast<uint32_t>(ftol(ext_f32(local) * g110)) << 24);
    gp4::thiscall_<0x005ce020, int>(self, shifted);
    return static_cast<int32_t>(static_cast<uint32_t>(gp4::thiscall_<0x005cd4d0, int>(self)) & 0xffffff00u) | 1;
}
GP4_IMPL(0x005c0370, FUN_005c0370, "thiscall(ptr[0x100]:{0x30:i32{=1}, 0x44:f32{=-2.0,-1.0,0.5,1.0,2.0,1e30}, 0x48:f32[-100..100], 0x4c:u8{=0,1}}) -> i32; globals=layout=d3ddev_00b2e808")

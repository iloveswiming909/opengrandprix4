#include <gp4/gp4.h>
#include <gp4/flags.h>

// Yaw/pitch bytes of the object-space sun and half vectors and their differences from the sun and half
// angles; clears the flag at 0x009beb68. pushal/popal sandbox, so only the flags of the last sub leave
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0050b1b9
void __cdecl Light_Dead_CalcObjSpaceLightAngles(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.edx = 0x009e1648u;
    gp4::call_regs(0x0050aa00, c);
    const uint8_t sunYaw = static_cast<uint8_t>(c.eax);
    const uint8_t sunPitch = static_cast<uint8_t>(c.eax >> 8);
    GP4_GLOBAL(uint8_t, 0x009e169c) = sunYaw;
    GP4_GLOBAL(uint8_t, 0x009e169d) = sunPitch;
    GP4_GLOBAL(uint8_t, 0x009e16a8) = static_cast<uint8_t>(sunYaw - GP4_GLOBAL(uint8_t, 0x009e16a0));
    GP4_GLOBAL(uint8_t, 0x009e16a9) = static_cast<uint8_t>(sunPitch - GP4_GLOBAL(uint8_t, 0x009e16a1));
    gp4::cdecl_<0x0050b0c8, void>();
    c.edx = 0x009e164cu;
    gp4::call_regs(0x0050aa00, c);
    const uint8_t yaw = static_cast<uint8_t>(c.eax);
    const uint8_t pitch = static_cast<uint8_t>(c.eax >> 8);
    GP4_GLOBAL(uint8_t, 0x009e1698) = yaw;
    GP4_GLOBAL(uint8_t, 0x009e1699) = pitch;
    GP4_GLOBAL(uint8_t, 0x009e16b8) = static_cast<uint8_t>(
        yaw - (GP4_GLOBAL(uint16_t, 0x009beb6c) >> 8) - GP4_GLOBAL(uint8_t, 0x009e16a8));
    const uint8_t first = static_cast<uint8_t>(pitch - (GP4_GLOBAL(uint16_t, 0x009beb6e) >> 8));
    const uint8_t second = GP4_GLOBAL(uint8_t, 0x009e16a9);
    GP4_GLOBAL(uint8_t, 0x009e16b9) = static_cast<uint8_t>(first - second);
    GP4_GLOBAL(uint8_t, 0x009beb68) = 0;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(first, second));
}
GP4_IMPL(0x0050b1b9, Light_Dead_CalcObjSpaceLightAngles, "regs() -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x009e1648:u32, 0x009e164c:u32}")

#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nAero_DragForceGround_X, g_nAero_DragForceX, g_nAero_DragForceY, g_nAero_DragForceZ, g_nAero_FrontAxleForce, g_nAero_FrontAxleForceGround_X, g_nAero_RearAxleForce, g_nAero_RearAxleForceGround_X, g_nRotVec_Body_X, g_nRotVec_Ground_X.
// FUNCTION: GP4 0x004174e7
// Runs the 3x3 transform 0x00401adc (input vector g_nRotVec_Body_X/1c/20, result
// g_nRotVec_Ground_X/28/2c) on three vectors and stores the results:
//   (g_nAero_DragForceX, g_nAero_DragForceY, g_nAero_DragForceZ) -> g_nAero_DragForceGround_X/a8/ac
//   (0, g_nAero_RearAxleForce, 0)                       -> g_nAero_RearAxleForceGround_X/b4/b8
//   (0, g_nAero_FrontAxleForce, 0)                       -> g_nAero_FrontAxleForceGround_X/c0/c4
// eax, edx, ebp and the flags are left as the last 0x00401adc call leaves them (eax is
// the last result dword).
void __cdecl Aero_RotateForcesToGroundFrame(gp4::Regs* r) {
    gp4::Regs call = *r;
    call.st_in = 0;
    call.st_out = 0;

    GP4_GLOBAL(uint32_t, 0x00623e18) = GP4_GLOBAL(uint32_t, 0x00638d04);
    GP4_GLOBAL(uint32_t, 0x00623e1c) = GP4_GLOBAL(uint32_t, 0x00638d08);
    GP4_GLOBAL(uint32_t, 0x00623e20) = GP4_GLOBAL(uint32_t, 0x00638d0c);
    gp4::call_regs(0x00401adc, call);
    GP4_GLOBAL(uint32_t, 0x00637fa4) = GP4_GLOBAL(uint32_t, 0x00623e24);
    GP4_GLOBAL(uint32_t, 0x00637fa8) = GP4_GLOBAL(uint32_t, 0x00623e28);
    GP4_GLOBAL(uint32_t, 0x00637fac) = GP4_GLOBAL(uint32_t, 0x00623e2c);

    GP4_GLOBAL(uint32_t, 0x00623e18) = 0u;
    GP4_GLOBAL(uint32_t, 0x00623e1c) = GP4_GLOBAL(uint32_t, 0x00637f40);
    GP4_GLOBAL(uint32_t, 0x00623e20) = 0u;
    gp4::call_regs(0x00401adc, call);
    GP4_GLOBAL(uint32_t, 0x00637fb0) = GP4_GLOBAL(uint32_t, 0x00623e24);
    GP4_GLOBAL(uint32_t, 0x00637fb4) = GP4_GLOBAL(uint32_t, 0x00623e28);
    GP4_GLOBAL(uint32_t, 0x00637fb8) = GP4_GLOBAL(uint32_t, 0x00623e2c);

    GP4_GLOBAL(uint32_t, 0x00623e18) = 0u;
    GP4_GLOBAL(uint32_t, 0x00623e1c) = GP4_GLOBAL(uint32_t, 0x00637f44);
    GP4_GLOBAL(uint32_t, 0x00623e20) = 0u;
    gp4::call_regs(0x00401adc, call);
    GP4_GLOBAL(uint32_t, 0x00637fbc) = GP4_GLOBAL(uint32_t, 0x00623e24);
    GP4_GLOBAL(uint32_t, 0x00637fc0) = GP4_GLOBAL(uint32_t, 0x00623e28);
    const uint32_t last = GP4_GLOBAL(uint32_t, 0x00623e2c);
    GP4_GLOBAL(uint32_t, 0x00637fc4) = last;

    r->eax = last;
    r->edx = call.edx;
    r->ebp = call.ebp;
    r->eflags = (r->eflags & ~0x8d5u) | (call.eflags & 0x8d5u);
}
GP4_IMPL(0x004174e7, Aero_RotateForcesToGroundFrame, "regs() -> (eax, edx, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32")

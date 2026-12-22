#include <gp4/gp4.h>

// Emits one (count < 2), two (count == 2) or three (count > 2) points through the
// rotate-and-offset routine 0x00422935: the angle in eax is g_nWheelRim_DownAngle, then plus and minus
// g_nWheelRim_PairSpread, and for the third point g_nWheelRim_DownAngle + 0x80000000. esi counts the points and
// edi advances by 0x14 each.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nWheelRim_DownAngle, g_nWheelRim_PairSpread.
// FUNCTION: GP4 0x004229f5
void __cdecl RigidBody_WheelRim_AddPoints_Tilted(gp4::Regs* r) {
    if (GP4_GLOBAL(int32_t, 0x006082b8) < 2) {
        r->eax = GP4_GLOBAL(uint32_t, 0x006082dc);
        gp4::call_regs(0x00422935, *r);
    } else if (GP4_GLOBAL(int32_t, 0x006082b8) == 2) {
        r->eax = GP4_GLOBAL(uint32_t, 0x006082dc) + GP4_GLOBAL(uint32_t, 0x00608300);
        gp4::call_regs(0x00422935, *r);
        r->eax = GP4_GLOBAL(uint32_t, 0x006082dc) - GP4_GLOBAL(uint32_t, 0x00608300);
        gp4::call_regs(0x00422935, *r);
    } else {
        r->eax = GP4_GLOBAL(uint32_t, 0x006082dc) + GP4_GLOBAL(uint32_t, 0x00608300);
        gp4::call_regs(0x00422935, *r);
        r->eax = GP4_GLOBAL(uint32_t, 0x006082dc) - GP4_GLOBAL(uint32_t, 0x00608300);
        gp4::call_regs(0x00422935, *r);
        r->eax = GP4_GLOBAL(uint32_t, 0x006082dc) + 0x80000000u;
        gp4::call_regs(0x00422935, *r);
    }
}
GP4_IMPL(0x004229f5, RigidBody_WheelRim_AddPoints_Tilted, "regs(ebx:ptr[0x40]:bytes, edi:ptr[0x60]:bytes, esi:u32) -> (eax, esi, edi, cf, pf, af, zf, sf, of); globals=fuzz:i32")

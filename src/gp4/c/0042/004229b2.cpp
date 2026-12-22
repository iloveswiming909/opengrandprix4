#include <gp4/gp4.h>

// Emits the points of a ring (count in g_nWheelRim_Detail) around the source point at ebx: for a count
// up to 2 one point at angle g_nWheelRim_DownAngle through 0x0042286d; above 2 two points at angles
// g_nWheelRim_DownAngle + g_nWheelRim_PairSpread (0x0042286d) and g_nWheelRim_DownAngle - g_nWheelRim_PairSpread (0x004228df). eax, esi,
// edi and the flags are whatever the last callee leaves.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nWheelRim_Detail, g_nWheelRim_DownAngle, g_nWheelRim_PairSpread.
// FUNCTION: GP4 0x004229b2
void __cdecl RigidBody_WheelRim_AddPoints_Upright(gp4::Regs* r) {
    if (GP4_GLOBAL(int32_t, 0x006082b8) < 2) {
        r->eax = GP4_GLOBAL(uint32_t, 0x006082dc);
        gp4::call_regs(0x0042286d, *r);
    } else if (GP4_GLOBAL(int32_t, 0x006082b8) == 2) {
        r->eax = GP4_GLOBAL(uint32_t, 0x006082dc);
        gp4::call_regs(0x0042286d, *r);
    } else {
        r->eax = GP4_GLOBAL(uint32_t, 0x006082dc) + GP4_GLOBAL(uint32_t, 0x00608300);
        gp4::call_regs(0x0042286d, *r);
        r->eax = GP4_GLOBAL(uint32_t, 0x006082dc) - GP4_GLOBAL(uint32_t, 0x00608300);
        gp4::call_regs(0x004228df, *r);
    }
}
GP4_IMPL(0x004229b2, RigidBody_WheelRim_AddPoints_Upright, "regs(ebx:ptr[0x40]:bytes, edi:ptr[0x50]:bytes, esi:u32) -> (eax, esi, edi, cf, pf, af, zf, sf, of); globals=fuzz:i32")

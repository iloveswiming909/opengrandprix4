#include <gp4/gp4.h>
#include <gp4/flags.h>

#define DAT_00866478 GP4_GLOBAL(int32_t, 0x00866478)
#define g_dwGfxDetail_CarParticleFxBit10 GP4_GLOBAL(uint32_t, 0x00866e14)

// Runs the effect handlers selected by the flag byte at esi + 0x86 of an fx owner record; ebx is the current
// time compared with the burst limit 0x00866478. Each handler is a regs routine: the register block is
// threaded through them so ecx/edx come back as the last one left them.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwGfxDetail_CarParticleFxBit10.
// FUNCTION: GP4 0x0055379f
void __cdecl Particles_SpawnCarEffectsFromFlags86_ESI(gp4::Regs* r) {
    uint8_t* owner = (uint8_t*)r->esi;
    const int32_t now = (int32_t)r->ebx;
    const uint32_t bits = owner[0x86];
    gp4::Regs c = *r;
    if ((bits & 0x10) && now <= DAT_00866478) {
        c.eax = 2;
        gp4::call_regs(0x0055278a, c);
    }
    if ((bits & 0x80) && (*(uint32_t*)(owner + 0x40) & 0x1000) == 0) {
        gp4::call_regs(0x00553783, c);
    }
    if ((bits & 0x40) && (g_dwGfxDetail_CarParticleFxBit10 & 0x10)) {
        gp4::call_regs(0x00552d1e, c);
    }
    if (bits & 0x20) {
        gp4::call_regs(0x00552f7f, c);
    }
    if ((bits & 8) && (g_dwGfxDetail_CarParticleFxBit10 & 0x10)) {
        gp4::call_regs(0x00552e4f, c);
    }
    if ((bits & 4) && (g_dwGfxDetail_CarParticleFxBit10 & 0x10)) {
        gp4::call_regs(0x00553065, c);
    }
    if (bits & 2) {
        c.eax = 8;
        gp4::call_regs(0x0055278a, c);
    }
    if (bits & 1) {
        c.eax = 9;
        gp4::call_regs(0x0055278a, c);
    }
    *r = c;
}
GP4_IMPL(0x0055379f, Particles_SpawnCarEffectsFromFlags86_ESI, "regs(eax:u32, ebx:i32, esi:ptr[0x260]:layout=fxowner_0055278a) -> (eax, ecx, edx); globals=layout=tbl_00854460+trackgeo_008943a0+tbl_00868598+state_0040705f+state_00407af6+state_0040759e+trackfar_008943a0+state_00406b0a+ring_00406ac7+bounds_00406a57+ring_00405a12+links_00405a12+pit_00406dbb+segflag_004381ab+w6_008943a0+fx_00866248; gfields={0x00866e14:u32{=0,0x10}}; wall=3600")

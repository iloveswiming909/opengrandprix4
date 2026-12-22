#include <gp4/gp4.h>

#define g_dwTyreMarks_NewWindowCentrePtr GP4_GLOBAL(uint32_t, 0x0073d1d0)
#define g_nTyreMarks_Val100_NoReader GP4_GLOBAL(uint32_t, 0x0073d234)
#define currentView GP4_GLOBAL(int32_t, 0x00645950)

// Runs one register-passing sweep over the renderer table; the loop leaves ebx advanced.
static uint32_t Sweep(uint32_t target, uint32_t base, uint32_t eax, uint32_t count, uint32_t* ebxOut) {
    gp4::Regs r = {};
    r.ebx = base;
    r.eax = eax;
    r.ecx = count;
    do {
        gp4::call_regs(target, r);
        r.eax = r.eax + 1;
        r.ebx = r.ebx + 0x160;
        r.ecx = r.ecx - 1;
    } while (r.ecx != 0);
    *ebxOut = r.ebx;
    return r.eax;
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwTyreMarks_NewWindowCentrePtr, g_nTyreMarks_Val100_NoReader.
// FUNCTION: GP4 0x0050f8a1
void __cdecl TyreMarks_Pit_InitialFillSlotWindows(gp4::Regs* out) {
    g_nTyreMarks_Val100_NoReader = 0x100;
    uint32_t ebx;
    uint32_t eax = Sweep(0x0050f827, g_dwTyreMarks_NewWindowCentrePtr - 0x16000, 0xffffff00, 0x200, &ebx);
    eax = Sweep(0x0050f83d, g_dwTyreMarks_NewWindowCentrePtr - 0x1600, 0xfffffff0, 0x20, &ebx);
    if (currentView <= 1) {
        eax = Sweep(0x0050f853, g_dwTyreMarks_NewWindowCentrePtr - 0x580, 0xfffffffc, 8, &ebx);
    }
    out->eax = eax;
    out->ebx = ebx;
}
GP4_IMPL(0x0050f8a1, TyreMarks_Pit_InitialFillSlotWindows, "regs() -> (eax, ebx)")

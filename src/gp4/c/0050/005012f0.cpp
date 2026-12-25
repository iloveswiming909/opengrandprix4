#include <gp4/gp4.h>
#include <string.h>

#define g_pGfxDetail_Active GP4_GLOBAL(uint8_t*, 0x00642bf0)
#define g_dwGfxDetail_UsingModeProfile GP4_GLOBAL(uint32_t, 0x00a4a2d4)

static void SetControlEnabled(gp4::Regs& c, uint32_t id, uint32_t enabled) {
    const uint32_t args[2] = {id, enabled};
    gp4::call_regs_cdecl(0x005b4da0, c, args);
}

static void SetLowByte(uint32_t& reg, uint8_t v) {
    reg = (reg & 0xffffff00u) | v;
}

// Loads the active graphics detail profile into the detail menu: selects the profile (copying the
// automatic one over it on first use when the mode profile is in use), repoints the menu variable
// table at its fields, and enables or disables the menu controls accordingly. Callers read the
// leftover eax and ecx, so the registers are threaded through the calls.
// FUNCTION: GP4 0x005012f0
void __cdecl FUN_005012f0(gp4::Regs* r) {
    gp4::Regs c = *r;
    GP4_GLOBAL(uint8_t, 0x00abc0ec) = 1;
    gp4::call_regs(0x005317fb, c);
    c.eax = GP4_GLOBAL(uint32_t, 0x00a66380);
    uint8_t* active = g_pGfxDetail_Active;
    c.ecx = reinterpret_cast<uint32_t>(active);
    GP4_GLOBAL(uint32_t, 0x007ad818) = c.eax;
    *reinterpret_cast<uint32_t*>(active + 0x20) = c.eax;
    c.eax = g_dwGfxDetail_UsingModeProfile;
    if (c.eax == 0) {
        const uint32_t args[2] = {0x5c, 0};
        gp4::call_regs_cdecl(0x005b4b30, c, args);
        gp4::call_regs(0x00477d70, c);
    } else {
        const uint32_t args[2] = {0x5c, 1};
        gp4::call_regs_cdecl(0x005b4b30, c, args);
        SetLowByte(c.eax, g_pGfxDetail_Active[0x28]);
        if ((c.eax & 0xff) == 0) {
            memcpy(g_pGfxDetail_Active, GP4_ARRAY(uint8_t, 0x007ad638), 0x38);
            c.ecx = 0;
            c.edx = reinterpret_cast<uint32_t>(g_pGfxDetail_Active);
            reinterpret_cast<uint8_t*>(c.edx)[0x29] = 1;
            c.eax = reinterpret_cast<uint32_t>(g_pGfxDetail_Active);
            reinterpret_cast<uint8_t*>(c.eax)[0x28] = 1;
        }
    }
    uint8_t* profile = g_pGfxDetail_Active;
    if (profile != GP4_GLOBAL(uint8_t*, 0x00abc0f4)) {
        GP4_GLOBAL(uint8_t*, 0x00abc0f4) = profile;
        uint8_t* field = profile + 0x2c;
        uint8_t** slot = &GP4_GLOBAL(uint8_t*, 0x0066b49c);
        do {
            *slot = field;
            slot += 3;
            field++;
        } while (reinterpret_cast<int>(slot) < 0x0066b520);
        GP4_GLOBAL(uint8_t*, 0x0066b520) = profile + 0x18;
        GP4_GLOBAL(uint8_t*, 0x0066b52c) = profile + 0x20;
        c.eax = 0x0066b520;
        c.ecx = reinterpret_cast<uint32_t>(profile + 0x18);
    }
    const uint32_t table[1] = {reinterpret_cast<uint32_t>(GP4_ARRAY(uint8_t, 0x0066b498))};
    gp4::call_regs_stdcall(0x00503b70, c, table);
    c.eax = g_dwGfxDetail_UsingModeProfile;
    if (c.eax == 0) {
        SetControlEnabled(c, 0x15b2, 0);
        SetControlEnabled(c, 0x15b3, 0);
        SetControlEnabled(c, 0x15b4, 0);
        SetControlEnabled(c, 0x15b5, 0);
        SetControlEnabled(c, 0x14c3, 0);
        SetControlEnabled(c, 0x14c4, 0);
        SetControlEnabled(c, 0x1493, 0);
        SetControlEnabled(c, 0x1495, 0);
        SetControlEnabled(c, 0x1497, 0);
        SetControlEnabled(c, 0x1499, 0);
        SetControlEnabled(c, 0x149b, 0);
        SetControlEnabled(c, 0x503, 0);
        SetControlEnabled(c, 0xaae, 0);
        SetControlEnabled(c, 0xaaf, 0);
        SetControlEnabled(c, 0x1023c, 1);
        SetControlEnabled(c, 0x2023c, 0);
    } else {
        SetControlEnabled(c, 0x15b2, 1);
        SetControlEnabled(c, 0x15b3, 1);
        SetControlEnabled(c, 0x15b4, 1);
        SetControlEnabled(c, 0x15b5, 1);
        SetControlEnabled(c, 0x14c3, 1);
        SetLowByte(c.eax, GP4_GLOBAL(uint8_t, 0x007ad838));
        SetControlEnabled(c, 0x14c4, (c.eax & 0xff) != 0 ? 1 : 0);
        SetControlEnabled(c, 0x1493, 1);
        c.edx = reinterpret_cast<uint32_t>(g_pGfxDetail_Active);
        SetLowByte(c.eax, reinterpret_cast<uint8_t*>(c.edx)[0x32]);
        SetControlEnabled(c, 0x1495, (c.eax & 0xff) != 0 ? 1 : 0);
        c.eax = GP4_GLOBAL(uint32_t, 0x009fa9e4);
        SetControlEnabled(c, 0x1497, c.eax != 0 ? 1 : 0);
        SetControlEnabled(c, 0x1497, 1);
        SetControlEnabled(c, 0x1499, 1);
        SetControlEnabled(c, 0x149b, 1);
        SetControlEnabled(c, 0x503, 1);
        SetControlEnabled(c, 0xaae, 1);
        SetControlEnabled(c, 0xaaf, 1);
        SetControlEnabled(c, 0x1023c, 0);
        SetControlEnabled(c, 0x2023c, 1);
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
}
GP4_IMPL(0x005012f0, FUN_005012f0, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx); globals=layout=sel_00531859; gfields={0x00a662b8:u32{=1}, 0x00a4a2d4:u32{=0,1}, 0x00642bf0:u32{=0x007ad670,0x007ad6a8}, 0x00abc0f4:u32{=0x007ad670,0x007ad6a8}, 0x007ad638*0xe0:u8{=0,1}, 0x009fa9e4:u32{=0,1}, 0x007ad838:u8{=0,1}, 0x00a66380:u32[0..3]}")

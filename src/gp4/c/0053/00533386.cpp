#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kNumEntries = 22;
static const uint32_t kEntryList = 0x007c2a48;  // g_abEntry_CarIdWithFlags: car id, bits 6-7 = kind of driver
static const uint32_t kItemLeaveSession = 5;

// Qualifying menu. Leaving the session (item 5) needs a confirmation while human drivers take part, unless the link
// was lost; without it the menu runs again. Returns the chosen item in eax.
// FUNCTION: GP4 0x00533386
void __cdecl Menu_Op61_RunQualifyingMenu(gp4::Regs* r)
{
    gp4::call_regs(0x00548b68, *r);  // Results_SortEntriesByQualiBestLap
    gp4::call_regs(0x00548e9a, *r);  // Results_SetNumQualiRows
    for (;;) {
        r->eax = 0x312;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        r->esi = 0x0084d2aa;
        gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
        if (r->eax != kItemLeaveSession) {
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->eax, kItemLeaveSession));
            return;
        }
        const uint8_t linkLost = GP4_GLOBAL(uint8_t, 0x007aafd8);  // g_bNetLink_LinkLostFlag
        if (linkLost != 0) {
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(linkLost, 0u));
            return;
        }

        r->eax = 0x2f9;
        gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
        uint8_t humanCount = 0;
        uint8_t lastHuman = static_cast<uint8_t>(r->eax >> 8);
        uint8_t kind = 0;
        for (uint32_t i = 0; i < kNumEntries; ++i) {
            const uint8_t entry = GP4_GLOBAL(uint8_t, kEntryList + i);
            kind = entry & 0xc0;
            if (kind == 0x80) {
                lastHuman = entry;
                ++humanCount;
            }
        }
        r->eax = (r->eax & 0xffff0000u) | (static_cast<uint32_t>(lastHuman) << 8) | kind;
        r->edx = (r->edx & 0xffff0000u) | (static_cast<uint32_t>(humanCount) << 8) | 0x80u;
        r->ebx = kEntryList + kNumEntries;
        r->ecx = 0;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(humanCount));
        if (humanCount != 0) {
            r->esi = 0x00827e8d;
            gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->eax));
            if (r->eax == 0) {
                continue;
            }
        }
        r->eax = kItemLeaveSession;
        return;
    }
}
GP4_IMPL(0x00533386, Menu_Op61_RunQualifyingMenu, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+neg22_00520023+sort_00548b68+drv_005117d3+tabs_0043ced2+scan_00548e9a; model=0x53c8af+0x53c8c8; gfields={0x007aafd8:u8{=0,0,0,0xff}, 0x007c2a48*22/1:u8{=0x81,0xc2,0x3,0x4,0x45,0xc6,0x7,0x8,0x49,0xca,0xb,0xc,0x4d,0xce,0xf,0x10,0x51,0xd2,0x13,0x14,0x55,0xd6,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09}}")

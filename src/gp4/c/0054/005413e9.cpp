#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bNet_SessionState GP4_GLOBAL(uint8_t, 0x007ab020)
#define g_bCarSetupTrk_SetupType GP4_GLOBAL(uint8_t, 0x0081d1d4)
#define g_bCarSetupTrk_AutoStrategy GP4_GLOBAL(uint8_t, 0x0081d1d5)
#define g_bCarSetupTrk_UseQualSetupForRace GP4_GLOBAL(uint8_t, 0x0081d1d6)
#define g_bCarSetup_OpenedFromMenuFlag GP4_GLOBAL(uint8_t, 0x0081d1e9)
#define g_bCarSetupEdit_NumStops GP4_GLOBAL(uint8_t, 0x0081d1fa)
#define g_bCarSetupEdit_Stop1Percent GP4_GLOBAL(uint8_t, 0x0081d1fc)
#define g_bCarSetupAuto_NumStops GP4_GLOBAL(uint8_t, 0x0081d223)
#define g_bCarSetupAuto_Stop1Percent GP4_GLOBAL(uint8_t, 0x0081d224)
#define g_nCarSetup_DriverListCount GP4_GLOBAL(uint32_t, 0x0081d318)
#define g_bMenu_RedrawAllItems GP4_GLOBAL(uint8_t, 0x0081e4fb)
#define DAT_0081e4fe GP4_GLOBAL(uint8_t, 0x0081e4fe)

#pragma pack(push, 1)
// One item of a menu definition: a singly linked list.
struct LmcMenuItem {
    LmcMenuItem* next;
    uint8_t Unknown04[0x0e - 0x04];
    uint8_t* variable;
    uint8_t Unknown12[0x1f - 0x12];
    uint8_t state;
    uint8_t Unknown20[0x26 - 0x20];
    uint32_t value;
    uint32_t selection;
};
#pragma pack(pop)

static LmcMenuItem* MenuItem(int index) {
    LmcMenuItem* item = reinterpret_cast<LmcMenuItem*>(0x0085158e);
    do {
        item = item->next;
    } while (--index != 0);
    return item;
}

// Network "Last Minute Changes" menu: refreshes the setup type, strategy and stop items, then the
// locked and mouse-skip item masks. popal restores every register, so only flags survive
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x005413e9
void __cdecl LastMinuteChanges_UpdateItemStates(gp4::Regs* r) {
    if (g_bNet_SessionState == 0) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(g_bNet_SessionState, 0));
        return;
    }
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    LmcMenuItem* item = MenuItem(0x2b);
    c.ecx = 0;
    c.ebx = reinterpret_cast<uint32_t>(item);
    if (g_bCarSetupTrk_UseQualSetupForRace != 0) {
        item->selection = 1;
        if (g_bCarSetupTrk_SetupType >= 2) {
            gp4::call_regs(0x0052a1a0, c);
            g_bCarSetupTrk_SetupType &= 1;
            gp4::call_regs(0x0052a12d, c);
            g_bMenu_RedrawAllItems = 0xff;
            DAT_0081e4fe = 0xff;
        }
    } else {
        item->selection = 3;
    }

    item = MenuItem(0x18);
    uint8_t* numStops;
    uint8_t* percent;
    if (g_bCarSetupTrk_AutoStrategy != 0) {
        numStops = &g_bCarSetupAuto_NumStops;
        percent = &g_bCarSetupAuto_Stop1Percent;
    } else {
        numStops = &g_bCarSetupEdit_NumStops;
        percent = &g_bCarSetupEdit_Stop1Percent;
    }
    int i = 4;
    do {
        item->variable = numStops;
        item->state &= 0x7f;
        if (*numStops == item->value) {
            item->state |= 0x80;
        }
        item->state |= 0x40;
        item = item->next;
    } while (--i != 0);
    i = 3;
    do {
        item->variable = percent;
        item->state |= 0x40;
        item = item->next;
        item->variable = percent;
        item->state |= 0x40;
        item = item->next;
        item->variable = percent;
        item->state |= 0x40;
        item = item->next;
        ++percent;
    } while (--i != 0);

    gp4::call_regs(0x005295e0, c);

    uint32_t locked = 0;
    uint32_t skipped = 0;
    uint32_t stops;
    if (g_bCarSetupTrk_AutoStrategy != 0) {
        locked |= 0x16df;
        if (g_bCarSetup_OpenedFromMenuFlag != 0) {
            skipped |= 0x920;
            stops = 3;
        } else {
            locked |= 0x920;
            stops = g_bCarSetupAuto_NumStops;
        }
    } else {
        stops = g_bCarSetupEdit_NumStops;
    }
    uint32_t skipBit = 0x800;
    uint32_t lockBits = 0x1400;
    while (stops < 3) {
        locked |= lockBits;
        skipped |= skipBit;
        skipBit >>= 3;
        lockBits >>= 3;
        ++stops;
    }
    uint32_t lockedHigh = locked >> 9;
    uint32_t lockedLow = locked << 23;
    uint32_t skippedHigh = skipped >> 9;
    uint32_t skippedLow = skipped << 23;
    if (g_nCarSetup_DriverListCount <= 6) {
        lockedLow |= 0x140000;
        skippedLow |= 0x80000;
    }

    c.eax = lockedLow;
    c.edx = lockedHigh;
    c.ecx = skippedHigh;
    c.ebx = skippedLow;
    gp4::call_regs(0x005415dc, c);
    c.eax |= c.ebx;
    c.esi = 0x0085158e;
    gp4::call_regs(0x0053e4e5, c);
    c.eax = skippedLow;
    c.edx = skippedHigh;
    c.esi = 0x0085158e;
    gp4::call_regs(0x0053e5e5, c);

    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x005413e9, LastMinuteChanges_UpdateItemStates, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (cf, pf, af, zf, sf, of); gfields={0x007ab020:u8{=0,1,1,1}, 0x0081d1d4:u8{=0,1,2,3}, 0x0081d1d5:u8{=0,1}, 0x0081d1d6:u8{=0,1}, 0x0081d1e9:u8{=0,1}, 0x0081d1fa:u8{=0,1,2,3}, 0x0081d223:u8{=0,1,2,3}, 0x0081d318:u32[0..12]}")

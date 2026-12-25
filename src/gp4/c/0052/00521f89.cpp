#include <gp4/gp4.h>

#define g_nPitLcd_ScreenIndex GP4_GLOBAL(int32_t, 0x0066d8d8)
#define g_nPitLcd_CursorCol GP4_GLOBAL(uint32_t, 0x0066d8dc)
#define g_nPitLcd_CursorRow GP4_GLOBAL(uint32_t, 0x0066d8e0)
#define g_bPitLcd_InputNewPress GP4_GLOBAL(uint8_t, 0x0066d8e4)
#define g_bPitLcd_SubScreenEntered GP4_GLOBAL(uint8_t, 0x0066d8e6)
#define g_abTyreSet_CurrentSetByDriver GP4_ARRAY(uint8_t, 0x0066d936)
#define g_abTyreSet_CounterByDriverAndSet GP4_ARRAY(uint8_t, 0x0066d962)
#define g_abTyreSet_CountByType GP4_ARRAY(uint8_t, 0x006f2c38)
#define g_abTyreSet_TypeBySetIndex GP4_ARRAY(uint8_t, 0x006f2c3e)
#define g_abTyreSet_FirstSetBySetIndex GP4_ARRAY(uint8_t, 0x006f2c6a)
#define g_anTyreSet_FirstSetByType GP4_ARRAY(uint32_t, 0x006f2cc4)
#define g_dwPitLcdDisp_TyreSetCounterPtr GP4_GLOBAL(uint8_t*, 0x00865fd0)
#define g_nPitLcdDisp_TyreCursorPos GP4_GLOBAL(uint32_t, 0x00866094)
#define g_nPitLcdDisp_TyreSetCount GP4_GLOBAL(uint32_t, 0x00866098)
#define g_nPitLcdDisp_TyreType GP4_GLOBAL(uint32_t, 0x0086609c)
#define g_nPitLcdDisp_ScreenIndex GP4_GLOBAL(int32_t, 0x008660a0)
#define g_nPitLcdDisp_CursorRow GP4_GLOBAL(uint32_t, 0x008660a4)
#define g_bPitLcd_CarSetupChanged GP4_GLOBAL(uint8_t, 0x008914e4)
#define g_anPitLcd_SubScreenB_ByScreen GP4_ARRAY(int32_t, 0x00893fc8)
#define g_abPitLcd_TyreGridColByPos GP4_ARRAY(uint8_t, 0x00894042)
#define g_abPitLcd_TyreGridRowByPos GP4_ARRAY(uint8_t, 0x0089404a)

// Driver slot from the car id byte: (id & 0x3f) - 1, capped at 21 (signed, so id 0 gives -1).
static __forceinline int DriverSlot(const uint8_t* car) {
    int slot = static_cast<int>(car[0x7c] & 0x3f) - 1;
    if (slot > 0x15) {
        slot = 0x15;
    }
    return slot;
}

// As DriverSlot, but the decrement is done on the byte before masking.
static __forceinline uint32_t DriverSlotWrapped(const uint8_t* car) {
    int slot = static_cast<uint8_t>(car[0x7c] - 1) & 0x3f;
    if (slot > 0x15) {
        slot = 0x15;
    }
    return static_cast<uint32_t>(slot);
}

// Sub-screen B (screens 2/5/8): pick a tyre set in a 4x2 grid and the tyre type in row 2
// (after gp4-decomp's note, deoka31). The car is in esi.
// FUNCTION: GP4 0x00521f89
void __cdecl PitLcd_SubScreenB_SelectTyreSet(gp4::Regs* r) {
    uint8_t* car = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));

    if (g_bPitLcd_SubScreenEntered != 0xff) {
        const int32_t screen = g_anPitLcd_SubScreenB_ByScreen[g_nPitLcd_ScreenIndex];
        g_nPitLcd_ScreenIndex = screen;
        g_nPitLcdDisp_ScreenIndex = screen;
        const uint32_t set = g_abTyreSet_CurrentSetByDriver[DriverSlot(car)];
        const uint32_t type = g_abTyreSet_TypeBySetIndex[set];
        g_nPitLcdDisp_TyreType = type;
        const uint32_t count = g_abTyreSet_CountByType[type];
        g_nPitLcdDisp_TyreSetCount = count;
        const int last = static_cast<int>(count) - 1;
        const int first = g_abTyreSet_FirstSetBySetIndex[set];
        {
            const uint32_t slot = DriverSlotWrapped(car);
            const uint32_t slotSet = g_abTyreSet_CurrentSetByDriver[slot];
            g_dwPitLcdDisp_TyreSetCounterPtr =
                &g_abTyreSet_CounterByDriverAndSet[g_abTyreSet_FirstSetBySetIndex[slotSet] + slot * 0x2c];
        }
        int pos = static_cast<int>(set) - first;
        g_nPitLcdDisp_TyreCursorPos = pos;
        if (pos < 0) {
            pos = 0;
        }
        if (pos > last) {
            pos = last;
        }
        g_nPitLcd_CursorCol = g_abPitLcd_TyreGridColByPos[pos];
        const uint32_t row = g_abPitLcd_TyreGridRowByPos[pos];
        g_nPitLcd_CursorRow = row;
        g_nPitLcdDisp_CursorRow = row;
        g_bPitLcd_SubScreenEntered = 0xff;
        car[0x88] |= 0x80;
        r->eax = row;
        r->ecx = static_cast<uint32_t>(last);
        r->edx = static_cast<uint32_t>(pos);
    }

    {
        const uint32_t type = g_abTyreSet_TypeBySetIndex[g_abTyreSet_CurrentSetByDriver[DriverSlot(car)]];
        g_nPitLcdDisp_TyreType = type;
        g_nPitLcdDisp_TyreSetCount = g_abTyreSet_CountByType[type];
        uint32_t pos = 0;
        if (g_nPitLcd_CursorRow != 2) {
            pos = (g_nPitLcd_CursorRow ^ 1) * 5 + g_nPitLcd_CursorCol;
        }
        g_nPitLcdDisp_TyreCursorPos = pos;
    }

    if (g_bPitLcd_InputNewPress != 0 && (car[0x6f] & 0x10) != 0) {
        if (g_nPitLcd_CursorRow == 2) {
            g_nPitLcd_CursorRow = 1;
            r->eax = g_nPitLcd_CursorRow;
            r->edx = g_nPitLcd_CursorCol;
            gp4::call_regs(0x00521b37, *r);
            g_nPitLcd_CursorRow = r->eax;
            g_nPitLcd_CursorCol = r->edx;
            car[0x8b] |= 0x40;
        } else {
            r->edx = (g_nPitLcd_CursorRow ^ 1) * 4 + g_nPitLcd_CursorCol;
            r->edx += g_anTyreSet_FirstSetByType[car[0x7f]];
            r->eax = DriverSlotWrapped(car);
            g_abTyreSet_CurrentSetByDriver[r->eax] = static_cast<uint8_t>(r->edx);
            g_bPitLcd_CarSetupChanged = 0xff;
            gp4::call_regs(0x00521d6f, *r);
        }
    } else if (g_bPitLcd_InputNewPress == 0xff && g_nPitLcd_CursorRow == 2 &&
               ((car[0x6f] & 4) != 0 || (car[0x6f] & 8) != 0)) {
        r->eax = (car[0x6f] & 4) != 0 ? 0xffffffffu : 1u;
        gp4::call_regs(0x00431d1f, *r);
        gp4::call_regs(0x00410b09, *r);
        g_bPitLcd_CarSetupChanged = 0xff;
        car[0x88] |= 0x80;
    }
}
GP4_IMPL(0x00521f89, PitLcd_SubScreenB_SelectTyreSet, "regs(eax:u32, ecx:u32, edx:u32, esi:ptr[0x100]:layout=lvl_00431d1f) -> (eax, ecx, edx); globals=fuzz:i32+layout=carbg_0066fef0+state_004059ef+player_0040f8d9+car_0052197e+links_00521d6f; gfields={0x0066d8d8:u32{=2,5,8}, 0x0066d8dc:u32[0..3], 0x0066d8e0:u32{=0,1,2}, 0x0066d8e4:u8{=0,1,255}, 0x0066d8e6:u8{=0,255}, 0x0066d935:u8[0..43], 0x0066d936*22/1:u8[0..43], 0x006f2c38*6/1:u8[0..8], 0x006f2c3e*44/1:u8[0..5], 0x006f2c6a*44/1:u8[0..43], 0x006f2cc4*6/4:u32[0..43], 0x00894042*8/1:u8[0..3], 0x0089404a*8/1:u8[0..2]}")

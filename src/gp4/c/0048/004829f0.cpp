#include <gp4/gp4.h>

#pragma pack(push, 1)
struct HudLapRow_4829f0 {
    uint32_t position;
    uint32_t carNumber;
    char name[0x40];
    uint32_t lapTime;
};
#pragma pack(pop)

#define g_bView_ModeForRenderer GP4_GLOBAL(uint8_t, 0x00a6e21c)
#define g_wSession_CarsRunningOutsidePits GP4_GLOBAL(uint8_t, 0x0066d86a)
#define g_wSession_TimeLeftMinBCD GP4_GLOBAL(uint8_t, 0x0066d8ca)
#define g_nField_RacingCarCount GP4_GLOBAL(int32_t, 0x0066fd6c)
#define g_wBestLapList_RowIndex GP4_GLOBAL(uint16_t, 0x00852d72)
#define g_wBestLapList_ViewCarOrderIndex GP4_GLOBAL(uint16_t, 0x00852d74)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(const char*, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(uint32_t, 0x00a69884)
#define DAT_00a4b938 GP4_ARRAY(char, 0x00a4b938)
#define DAT_00a4b978 GP4_ARRAY(char, 0x00a4b978)
#define DAT_00a4b9b8 GP4_GLOBAL(int32_t, 0x00a4b9b8)
#define DAT_00a4b9bc GP4_GLOBAL(uint32_t, 0x00a4b9bc)
#define DAT_00a4b9c0 GP4_GLOBAL(uint16_t, 0x00a4b9c0)
#define DAT_00a4b9c4 GP4_ARRAY(HudLapRow_4829f0, 0x00a4b9c4)

static inline void copyString(char* dst, const char* src) {
    char c;
    do {
        c = *src++;
        *dst++ = c;
    } while (c != '\0');
}

static __forceinline void addRow() {
    gp4::Regs r = {};
    gp4::call_regs(0x005168ce, r);
}

static __forceinline void storeRow() {
    DAT_00a4b9c4[DAT_00a4b9b8].position = g_wBestLapList_RowIndex + 1;
    DAT_00a4b9c4[DAT_00a4b9b8].carNumber = g_dwBridgeVar_87C;
    copyString(DAT_00a4b9c4[DAT_00a4b9b8].name, g_dwBridgeVar_880);
    DAT_00a4b9c4[DAT_00a4b9b8].lapTime = g_dwBridgeVar_884;
}

// Fills the timing list block at 0x00a4b938: track names, session counters and up to seven best-lap
// rows (the leader, then the rows around the viewed car).
// FUNCTION: GP4 0x004829f0
void __cdecl FUN_004829f0(gp4::Regs* out) {
    const uint8_t viewMode = g_bView_ModeForRenderer;
    if (viewMode != 0) {
        out->eax = (out->eax & 0xffffff00u) | viewMode;
        return;
    }

    gp4::Regs country = {};
    gp4::call_regs(0x0051689c, country);
    gp4::Regs circuit = {};
    gp4::call_regs(0x005168ac, circuit);
    copyString(DAT_00a4b938, reinterpret_cast<const char*>(country.eax));
    copyString(DAT_00a4b978, reinterpret_cast<const char*>(circuit.eax));

    const uint8_t minutesBcd = g_wSession_TimeLeftMinBCD;
    DAT_00a4b9bc = g_wSession_CarsRunningOutsidePits;
    DAT_00a4b9c0 = minutesBcd;
    DAT_00a4b9b8 = 0;
    DAT_00a4b9c0 = static_cast<uint16_t>((minutesBcd & 0xf) + ((minutesBcd >> 4) & 0xf) * 10);

    gp4::Regs view = {};
    gp4::call_regs(0x005168bc, view);
    g_wBestLapList_RowIndex = 0;
    addRow();
    storeRow();
    DAT_00a4b9b8 = DAT_00a4b9b8 + 1;

    uint16_t row = g_wBestLapList_ViewCarOrderIndex;
    if (row >= 2) row -= 2;
    g_wBestLapList_RowIndex = row;
    if (row == 0) {
        row = 1;
        g_wBestLapList_RowIndex = row;
    }
    int32_t end = row + 4;
    const int32_t cars = g_nField_RacingCarCount;
    if (end > cars) {
        row = static_cast<uint16_t>(cars - 4);
        g_wBestLapList_RowIndex = row;
        if (row < 1) {
            row = 1;
            g_wBestLapList_RowIndex = row;
        }
        end = cars;
    }
    // end == row cannot happen (end is row + 4, or the car count with row four below it).
    if (end == row) return;
    do {
        addRow();
        uint16_t current = g_wBestLapList_RowIndex;
        storeRow();
        const int32_t count = DAT_00a4b9b8 + 1;
        DAT_00a4b9b8 = count;
        out->eax = static_cast<uint32_t>(count);
        if (count == 7) return;
        row = static_cast<uint16_t>(current + 1);
        g_wBestLapList_RowIndex = row;
    } while (end != row);
}
GP4_IMPL(0x004829f0, FUN_004829f0,
         "regs(eax:u32) -> (eax); globals=fuzz:i32+layout=carbg_0066fef0+carno_0066ff6c+order_00675958+state_0044334d; "
         "gfields={0x00a6e21c:u8{=0,0,0,1}, 0x0066fd6c:i32[-6..26], 0x00852d74:u16[0..26], 0x00a4b9b8:i32{=0}, 0x007ad894:u32[0..16], 0x00838236*100/4:ptr[0x20]:{0:u32, 4:u32, 8:u16}}")

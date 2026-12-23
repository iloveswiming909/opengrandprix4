#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_wRaceDistancePercent GP4_GLOBAL(uint16_t, 0x007ad8a2)
#define g_nQualiSessionsCompleted GP4_GLOBAL(int8_t, 0x007c2e7f)
#define g_wSession_BestQualiDriverIdx GP4_GLOBAL(uint16_t, 0x007c2f1c)
#define g_wSession_FastestRaceLapDriverIdx GP4_GLOBAL(uint16_t, 0x007c2f1e)
#define g_dwSession_BestQualiLapMs GP4_GLOBAL(uint32_t, 0x007c2f20)
#define g_dwSession_FastestRaceLapMs GP4_GLOBAL(uint32_t, 0x007c2f24)
#define g_dwMenuDraw_TrackRecordPtr GP4_GLOBAL(uint32_t, 0x008236a4)
#define g_nResultsDraw_RectX1 GP4_GLOBAL(uint32_t, 0x00831a83)
#define g_nResultsDraw_RectY1 GP4_GLOBAL(uint32_t, 0x00831a87)

static const uint32_t kTextBuf = 0x00823100u;

static uint8_t* bytePtr(uint32_t a) {
    return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(a));
}

static uint32_t recordDword(uint32_t offset) {
    return *reinterpret_cast<const uint32_t*>(bytePtr(g_dwMenuDraw_TrackRecordPtr + offset));
}

static uint16_t recordWord(uint32_t offset) {
    return *reinterpret_cast<const uint16_t*>(bytePtr(g_dwMenuDraw_TrackRecordPtr + offset));
}

static void printBuffer(gp4::Regs& c) {
    c.esi = kTextBuf;
    gp4::call_regs(0x0054d211, c);
}

static void printEmpty(gp4::Regs& c) {
    c.esi = kTextBuf;
    *bytePtr(kTextBuf) = 0;
    gp4::call_regs(0x0054d211, c);
}

static void setCursor(gp4::Regs& c, uint32_t dx, uint32_t dy) {
    c.ebx = g_nResultsDraw_RectX1;
    c.eax = g_nResultsDraw_RectY1;
    c.ebx += dx;
    c.eax += dy;
    gp4::call_regs(0x0054cb7e, c);
}

static void setColumn(gp4::Regs& c) {
    c.ebx = g_nResultsDraw_RectX1 + 0xb2u;
    gp4::call_regs(0x0054cbca, c);
}

static void printTime(gp4::Regs& c, uint32_t ms) {
    c.eax = ms;
    gp4::call_regs(0x0052ad47, c);
    printBuffer(c);
}

static void printTextId(gp4::Regs& c, uint32_t id) {
    c.esi = id;
    gp4::call_regs(0x0054d1a2, c);
}

static __declspec(noinline) void appendTextId(gp4::Regs& c, uint32_t id) {
    c.esi = id;
    gp4::call_regs(0x0054d798, c);
}

// One stored record block: holder name (or "New Circuit"), time, "(team)" (or "(None)") and date.
static void drawStoredRecord(gp4::Regs& c, uint32_t dy, uint32_t timeOffset, uint32_t nameOffset,
                             uint32_t teamOffset, uint32_t dateOffset) {
    setCursor(c, 0, dy);
    c.esi = g_dwMenuDraw_TrackRecordPtr;
    if (recordDword(timeOffset) != 0u) {
        c.esi += nameOffset;
    } else {
        c.edi = kTextBuf;
        appendTextId(c, 0xb8bu);
        c.esi = kTextBuf;
    }
    gp4::call_regs(0x0054d211, c);
    setColumn(c);
    c.esi = g_dwMenuDraw_TrackRecordPtr;
    printTime(c, recordDword(timeOffset));

    c.edi = kTextBuf;
    c.eax = (c.eax & 0xffffff00u) | 0x28u;
    *bytePtr(c.edi) = 0x28;
    c.edi += 1;
    c.esi = g_dwMenuDraw_TrackRecordPtr;
    if (recordDword(timeOffset) != 0u) {
        c.esi += teamOffset;
        gp4::call_regs(0x0054d7c0, c);
    } else {
        appendTextId(c, 0x290u);
    }
    bytePtr(c.edi)[0] = 0x29;
    bytePtr(c.edi)[1] = 0;
    setCursor(c, 0, dy + 0x1au);
    printBuffer(c);
    setColumn(c);
    c.esi = g_dwMenuDraw_TrackRecordPtr;
    c.eax = recordWord(dateOffset);
    gp4::call_regs(0x0052ae3a, c);
}

// Draws the circuit records screen into the rectangle at esi (four words): this weekend's best qualifying lap
// and fastest race lap (marked "(Record)" when they beat the stored ones), then the stored records.
// pushal/popal keeps every register; the flags are those the last callee leaves.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00547292
void __cdecl ResultsScreen_DrawCircuitRecords(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);

    const uint16_t* rect = reinterpret_cast<const uint16_t*>(bytePtr(c.esi));
    c.ebx = rect[2];
    c.eax = rect[3];
    c.ebp = rect[4];
    c.ecx = rect[5];
    g_nResultsDraw_RectX1 = c.ebx;
    g_nResultsDraw_RectY1 = c.eax;
    gp4::call_regs(0x00549db9, c);

    c.eax = GP4_GLOBAL(uint32_t, 0x007ad894) * 0xe8u;
    c.eax += 0x007ab760u;
    g_dwMenuDraw_TrackRecordPtr = c.eax;

    if (g_nQualiSessionsCompleted < 1) {
        printEmpty(c);
        printBuffer(c);
        printBuffer(c);
        printBuffer(c);
    } else if (g_dwSession_BestQualiLapMs < 0x3e80000u) {
        setCursor(c, 0, 0);
        printTextId(c, g_wSession_BestQualiDriverIdx + 0xb90u);
        setColumn(c);
        printTime(c, g_dwSession_BestQualiLapMs);
        setCursor(c, 0, 0x1a);
        c.eax = g_wSession_BestQualiDriverIdx;
        c.edi = kTextBuf;
        gp4::call_regs(0x00548995, c);
        printBuffer(c);
        c.eax = g_dwSession_BestQualiLapMs;
        c.esi = g_dwMenuDraw_TrackRecordPtr;
        if (c.eax < recordDword(0x28)) {
            gp4::call_regs(0x0052ceef, c);
            if (c.eax <= 1u) {
                if (c.edx > 1u) {
                    printEmpty(c);
                } else {
                    setCursor(c, 0xb2, 0x1a);
                    printTextId(c, 0x2a5);
                }
            }
        }
    }

    bool marked = false;
    if (g_dwSession_FastestRaceLapMs < 0x3e80000u) {
        setCursor(c, 0, 0x34);
        c.edi = kTextBuf;
        c.eax = g_wSession_FastestRaceLapDriverIdx & 0x3fu;
        gp4::call_regs(0x00548987, c);
        printBuffer(c);
        setColumn(c);
        printTime(c, g_dwSession_FastestRaceLapMs);
        setCursor(c, 0, 0x4e);
        c.eax = g_wSession_FastestRaceLapDriverIdx & 0x3fu;
        c.edi = kTextBuf;
        gp4::call_regs(0x00548995, c);
        printBuffer(c);
        if (g_wRaceDistancePercent >= 0x64u) {
            c.eax = g_dwSession_FastestRaceLapMs;
            c.esi = g_dwMenuDraw_TrackRecordPtr;
            if (c.eax < recordDword(0x54)) {
                gp4::call_regs(0x0052ceef, c);
                if (c.eax <= 1u && c.edx <= 1u) {
                    setCursor(c, 0xb2, 0x4e);
                    printTextId(c, 0x2a5);
                    marked = true;
                }
            }
        }
    } else {
        printEmpty(c);
        printBuffer(c);
    }
    if (!marked) {
        printEmpty(c);
    }

    drawStoredRecord(c, 0x9c, 0x28, 0, 0x18, 0x2c);
    drawStoredRecord(c, 0xd0, 0x54, 0x2e, 0x46, 0x58);

    r->eflags = c.eflags;
}
GP4_IMPL(0x00547292, ResultsScreen_DrawCircuitRecords,
         "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:ptr[0x10]:bytes, edi:u32, ebp:u32) -> (cf, pf, af, zf, sf, of); "
         "globals=fuzz:i32+layout=trk_007ad894+script_0054d798+script_all_00835846+script_0052ad37+list_00549db9+pool_00549db9+textout_0054d211+drv22_0052d402; "
         "gfields={0x007c2e7f:u8{=0,1,2,0xff}, 0x007c2f20:u32{=0,1,60000,90000,0x3e7ffff,0x3e80000,0xffffffff}, "
         "0x007c2f24:u32{=0,1,60000,90000,0x3e7ffff,0x3e80000,0xffffffff}, 0x007c2f1c:u16{=0,1,2,3,5,7}, "
         "0x007c2f1e:u16{=0,1,2,3,5,7,0x41}, 0x007ad8a2:u16{=0,99,100,150}, "
         "0x007c2a48*22/1:u8{=0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0x80,0xc0}, "
         "0x007ab788*17/0xe8:u32{=0,1,60000,90000,0x3e7ffff,0xffffffff}, 0x007ab7b4*17/0xe8:u32{=0,1,60000,90000,0x3e7ffff,0xffffffff}, "
         "0x007ab78c*17/0xe8:u16{=0xffff,0,100,5000}, 0x007ab7b8*17/0xe8:u16{=0xffff,0,100,5000}, "
         "0x007ab760*17/0xe8:u32{=0x00434241,0x00004241,0x20412042,0}, 0x007ab764*17/0xe8:u32{=0x00434241,0}, "
         "0x007ab778*17/0xe8:u32{=0x00434241,0x00004241,0x20412042,0}, 0x007ab77c*17/0xe8:u32{=0x00434241,0}, "
         "0x007ab78e*17/0xe8:u32{=0x00434241,0x00004241,0x20412042,0}, 0x007ab792*17/0xe8:u32{=0x00434241,0}, "
         "0x007ab7a6*17/0xe8:u32{=0x00434241,0x00004241,0x20412042,0}, 0x007ab7aa*17/0xe8:u32{=0x00434241,0}}")

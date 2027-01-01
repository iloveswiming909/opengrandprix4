#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kColumn = 0x00822290;         // g_nResultPrint_RaceColumn
static const uint32_t kRow = 0x00822280;            // g_nResults_RowIndex
static const uint32_t kDriver = 0x00822278;         // g_nResults_CurDriverIdx
static const uint32_t kNumEntries = 0x00831a7f;     // g_nResults_NumEntries
static const uint32_t kDisplayMode = 0x008222ef;    // g_bSeasonResults_DisplayMode
enum { kMaxRaces = 16, kSeasonRaces = 17, kFirstRow = 0x12, kFirstRaceColumn = 0x1a, kPointsColumn = 0x4a };
enum { kModeAllPositions = 0, kModePoints = 2, kLastScoringPosition = 6 };
static const uint32_t kText = 0x00823100;  // g_szMenuDraw_NumberTextBuf

static __declspec(noinline) void Call1(gp4::Regs* r, uint32_t function, uint32_t argument)
{
    const uint32_t args[1] = {argument};
    gp4::call_regs_stdcall(function, *r, args);
}

static __declspec(noinline) void SetCursor(gp4::Regs* r, uint32_t column, uint32_t row)
{
    const uint32_t args[2] = {column, row};
    gp4::call_regs_stdcall(0x00546293, *r, args);  // Print_SetCursorColRow_Stack
}

// Writes value as a decimal number to the text buffer; format holds the fill and flag bytes (bx), digits the width (cl).
static __declspec(noinline) void WriteNumber(gp4::Regs* r, uint32_t value, uint32_t format, uint32_t digits)
{
    r->eax = value;
    r->ebx = (r->ebx & 0xffff0000u) | format;
    r->ecx = (r->ecx & 0xffffff00u) | digits;
    r->edi = kText;
    gp4::call_regs(0x0054642c, *r);  // Text_WriteDecimal_EAX_ToEDI
    r->esi = kText;
}

static __declspec(noinline) void DrawLine(gp4::Regs* r, uint32_t function, uint32_t column, uint32_t length)
{
    r->ebx = column;
    r->eax = kFirstRow - 1;
    r->ecx = length;
    gp4::call_regs(function, *r);
}

// The races across the top, printed vertically.
static void PrintRaceHeadings(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, kColumn) = 0;
    do {
        const bool toFile = GP4_GLOBAL(uint8_t, 0x007ab53c) != 0;  // g_bPrint_ToTextFile
        SetCursor(r, GP4_GLOBAL(uint32_t, kColumn) * 3 + (toFile ? kFirstRaceColumn : kFirstRaceColumn + 1), 0x10);
        Call1(r, 0x00546636, GP4_GLOBAL(uint32_t, 0x00b1bf88));  // Print_SelectFont_Stack, g_dwPrint_FontVertical
        r->esi = GP4_GLOBAL(uint32_t, kColumn) + 0xad1;
        gp4::call_regs(0x0054617e, *r);  // Print_TextByIdVertical_ESI
        Call1(r, 0x00546636, GP4_GLOBAL(uint32_t, 0x00b1bf24));  // Print_SelectFont_Stack, g_dwPrint_FontNormal
    } while (++GP4_GLOBAL(uint32_t, kColumn) < kMaxRaces);
}

// The position (or the points) of a result, or 0 when the page leaves the cell empty.
static uint32_t CellValue(int32_t position)
{
    if (position <= 0) return 0;
    const uint8_t mode = GP4_GLOBAL(uint8_t, kDisplayMode);
    if (mode != kModeAllPositions && position > kLastScoringPosition) return 0;
    if (mode == kModePoints) return GP4_ARRAY(const uint8_t, 0x007c3bb1)[position];
    return position;
}

// Prints the table of the season: one row per driver with the result of every race and the points.
// FUNCTION: GP4 0x005458f7
void __cdecl ResultPrint_SeasonResultsTable(gp4::Regs* r)
{
    gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
    if (!(r->eflags & gp4::flags::CF)) return;
    Call1(r, 0x00544911, 1);  // PrintJob_Begin_StackOrientation_CF
    if (r->eflags & gp4::flags::CF) return;
    r->esi = 0x367;
    gp4::call_regs(0x00545efe, *r);  // Print_TextById_ESI
    SetCursor(r, 0x28, 4);
    gp4::call_regs(0x00545e3f, *r);  // Print_SeasonRoundLine
    DrawLine(r, 0x005466ce, 0x19, GP4_GLOBAL(uint32_t, kNumEntries) + 1);  // Print_DrawVLineInGrid
    DrawLine(r, 0x00546702, 0, 0x50);                                      // Print_DrawHLineInGrid
    DrawLine(r, 0x005466ce, 0x49, GP4_GLOBAL(uint32_t, kNumEntries) + 1);
    PrintRaceHeadings(r);

    GP4_GLOBAL(uint32_t, kRow) = 0;
    do {
        SetCursor(r, 0, GP4_GLOBAL(uint32_t, kRow) + kFirstRow);
        // g_abResults_EntryOrder_22
        const uint32_t driver = (GP4_ARRAY(const uint8_t, 0x00831a69)[GP4_GLOBAL(uint32_t, kRow)] & 0x3f) - 1u;
        GP4_GLOBAL(uint32_t, kDriver) = driver;
        r->eax = driver;
        gp4::call_regs(0x00545ea5, *r);  // Print_DriverName_EAX
        // g_abSeason_FinishPosByDriverAndRace
        uint32_t result = 0x007c2f2d + GP4_GLOBAL(uint32_t, kDriver) * kSeasonRaces;
        GP4_GLOBAL(uint32_t, kColumn) = 0;
        do {
            SetCursor(r, GP4_GLOBAL(uint32_t, kColumn) * 3 + kFirstRaceColumn, GP4_GLOBAL(uint32_t, kRow) + kFirstRow);
            const uint32_t value = CellValue(GP4_GLOBAL(int8_t, result));
            ++result;
            if (value != 0) {
                WriteNumber(r, value, 0x4020, 2);
                gp4::call_regs(0x005461b9, *r);  // Print_SegmentCentred_ESI
            }
        } while (++GP4_GLOBAL(uint32_t, kColumn) < GP4_GLOBAL(uint32_t, 0x007c2e84));  // g_nSeason_NumRaces
        SetCursor(r, kPointsColumn, GP4_GLOBAL(uint32_t, kRow) + kFirstRow);
        // g_awChamp_DriverPoints
        WriteNumber(r, GP4_ARRAY(const uint16_t, 0x007a93fa)[GP4_GLOBAL(uint32_t, kDriver)], 0x4020, 3);
        gp4::call_regs(0x00546189, *r);  // Print_SegmentLeft_ESI
    } while (++GP4_GLOBAL(uint32_t, kRow) < GP4_GLOBAL(uint32_t, kNumEntries));
    r->ecx = GP4_GLOBAL(uint32_t, kNumEntries) + kFirstRow + 1;
    gp4::call_regs(0x00544993, *r);  // PrintJob_End_ECXlines
    gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
}
GP4_IMPL(0x005458f7, ResultPrint_SeasonResultsTable, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54acd3+0x54ad3c+0x544911+0x544993+0x546293+0x545efe+0x545e3f+0x5466ce+0x546702+0x546636+0x54617e+0x545ea5+0x5461b9+0x546189; gfields={0x00831a7f:u32{=1,2,3,5}, 0x00831a69*22/1:u8[1..22], 0x007c2f2d*374/1:u8{=0,1,2,6,7,22,0xff}, 0x007c2e84:u32{=1,2,3,5}, 0x008222ef:u8{=0,1,2,2}, 0x007c3bb1*23/1:u8{=0,1,3,10}, 0x007a93fa*22/2:u16{=0,1,9,45,120,0x8005}, 0x007ab53c:u8{=0,1}, 0x00b1bf88:u32, 0x00b1bf24:u32}")

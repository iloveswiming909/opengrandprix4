#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kFound = 0x00627938;      // g_dwPitAdj_LastFoundMainSegPtr
static const uint32_t kLowest = 0x00627900;     // g_nPitAdj_MinRelPitSegIdx
static const uint32_t kHighest = 0x00627904;    // g_nPitAdj_MaxRelPitSegIdx
static const uint32_t kPitEntry = 0x00866f00;   // g_pTrackSeg_PitEntryJoin
static const uint32_t kPitExit = 0x00866f04;    // g_pTrackSeg_PitExitJoin
static const uint32_t kPitFirst = 0x00891500;   // g_dwTrackSeg_PitFirstSegPtr
static const uint32_t kPitLast = 0x00866ef8;    // g_dwTrackSeg_PitLastSegPtr
static const uint32_t kMainLast = 0x00866ecc;   // g_dwTrackSeg_MainLastSegPtr
static const uint32_t kMainBytes = 0x00866ec4;  // g_dwTrackSeg_MainLastSegOffsetFromBase
enum { kSegment = 0x160, kNone = 10000, kSegLowest = 0x7c, kSegHighest = 0x7d };

static __declspec(noinline) uint32_t Address(uint32_t variable) { return GP4_GLOBAL(uint32_t, variable); }

static __declspec(noinline) void Scan(gp4::Regs* r, uint32_t from, uint32_t to)
{
    r->esi = from;
    r->ebx = to;
    gp4::call_regs(0x0040d106, *r);  // PitAdj_ScanPitSegRangeForOverlap_ESI_EBX
}

// Finds the pit lane segments beside the main segment edi.
static void FindPitSegments(gp4::Regs* r)
{
    GP4_GLOBAL(int32_t, kLowest) = kNone;
    GP4_GLOBAL(int32_t, kHighest) = -kNone;
    Scan(r, Address(kPitFirst) + 2 * kSegment, Address(0x00866ed0) + kSegment);  // g_pPitSeg_ZoneStart
    Scan(r, Address(0x00866ed4) - kSegment, Address(kPitLast) - 2 * kSegment);   // g_pPitSeg_ZoneEnd
    int32_t lowest = GP4_GLOBAL(int32_t, kLowest);
    int32_t highest;
    if (lowest == kNone) {
        lowest = 1;
        highest = -1;
    } else {
        // The original tests both against 16 here and does nothing with the result.
        highest = GP4_GLOBAL(int32_t, kHighest);
    }
    GP4_FIELD(int8_t, r->edi, kSegLowest) = static_cast<int8_t>(lowest);
    GP4_FIELD(int8_t, r->edi, kSegHighest) = static_cast<int8_t>(highest);
}

enum Place { kAtJoin, kNextToJoin, kBetween };

// The first two segments at each join have no pit lane beside them; the third keeps what was found.
static Place PlaceOf(uint32_t segment)
{
    const uint32_t entry = Address(kPitEntry);
    if (segment == entry || segment == entry + kSegment) return kAtJoin;
    if (segment == entry + 2 * kSegment) return kNextToJoin;
    const uint32_t exit = Address(kPitExit);
    if (segment == exit - kSegment || segment == exit - 2 * kSegment) return kAtJoin;
    if (segment == exit - 3 * kSegment) return kNextToJoin;
    return kBetween;
}

static uint32_t NextSegment(uint32_t segment)
{
    segment += kSegment;
    if (segment < Address(kMainLast)) return segment;
    if (segment < Address(kPitFirst)) return segment - Address(kMainBytes);
    if (segment < Address(kPitLast)) return segment;
    return Address(kPitLast) - kSegment;
}

// Notes for every main segment between the pit entry and the pit exit which pit lane segments lie beside it.
// FUNCTION: GP4 0x0040d4c4
void __cdecl PitLane_BuildAdjacentPitSegRangePerMainSeg(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    GP4_GLOBAL(uint8_t, 0x00627948) = 0xff;  // g_bTrackPos_RescanDirForward
    regs.edi = Address(kPitEntry);
    GP4_GLOBAL(uint32_t, kFound) = regs.edi;
    do {
        FindPitSegments(&regs);
        const Place place = PlaceOf(regs.edi);
        if (place == kAtJoin) {
            GP4_FIELD(int8_t, regs.edi, kSegLowest) = 1;
            GP4_FIELD(int8_t, regs.edi, kSegHighest) = -1;
        } else if (place == kBetween) {
            gp4::call_regs(0x0040d389, regs);  // PitAdj_CalcRunoffPitEdgeHeights_EDI
        }
        regs.edi = NextSegment(regs.edi);
    } while (regs.edi != Address(kPitExit));
    gp4::call_regs(0x0040d644, regs);  // PitLane_BuildPitSegToMainTrackPosTable
    r->eflags = regs.eflags;
}
GP4_IMPL(0x0040d4c4, PitLane_BuildAdjacentPitSegRangePerMainSeg, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x40d106+0x40d389+0x40d644; gfields={0x00866f00:u32{=0x896ce0,0x897520,0x897940}, 0x00866f04:u32{=0x894be0,0x895160}, 0x00891500:u32{=0x897c00}, 0x00866ef8:u32{=0x899620}, 0x00866ecc:u32{=0x897aa0}, 0x00866ec4:u32{=0x3700}, 0x00866ed0:u32{=0x898180}, 0x00866ed4:u32{=0x898de0}}")

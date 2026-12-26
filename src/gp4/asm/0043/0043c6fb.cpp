#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>


static inline uint32_t parityFlag(uint32_t value) {
    value &= 0xffu;
    value ^= value >> 4;
    value ^= value >> 2;
    value ^= value >> 1;
    return (value & 1u) == 0u ? 4u : 0u;
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0043c6fb
// Remaining slots = max(0, 3 * min(UnknownFD, 10) - (record count past the boundary 0x891500)),
// result = remaining * (0xfa000 / 0x1280 = 216). edx = high dword of the product, ebp = 0x1280,
// edi = the (clamped) offset from the boundary, or the record address itself below it; ebx is
// preserved. The flags are those of the final one-operand "imul edx" (pinned oracle model:
// CF = OF = product does not fit 32 bits, AF = 0, PF/ZF/SF from the low dword).
void __cdecl PitTime_EstimateFirstBoxToOwnBox_ESI_RetEAX(gp4::Regs* r) {
    const CarDynamicData* rec = reinterpret_cast<const CarDynamicData*>(static_cast<uintptr_t>(r->esi));

    uint32_t offset = (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&rec->pSeg))));
    uint32_t pastBoundary = 0;
    if (offset >= GP4_GLOBAL(uint32_t, 0x00891500)) {
        offset -= GP4_GLOBAL(uint32_t, 0x00866f08);
        if (static_cast<int32_t>(offset) < 0) {
            offset = 0;
        }
        pastBoundary = offset;
    }
    const uint32_t records = pastBoundary / 0x160u;

    uint32_t level = rec->teamIndex_0x0FD;
    if (level > 10u) {
        level = 10u;
    }
    int32_t remaining = static_cast<int32_t>(level * 3u - records);
    if (remaining < 0) {
        remaining = 0;
    }

    const int64_t product = static_cast<int64_t>(0xfa000 / 0x1280) * remaining;
    const uint32_t low = static_cast<uint32_t>(product);
    const uint32_t overflow = (static_cast<int64_t>(static_cast<int32_t>(low)) != product) ? 0x801u : 0u;
    const uint32_t flags = overflow
        | parityFlag(low)
        | (low == 0u ? 0x40u : 0u)
        | ((low >> 24) & 0x80u);

    r->eax = low;
    r->edx = static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32);
    r->ebp = 0x1280u;
    r->edi = offset;
    r->eflags = (r->eflags & ~0x8d5u) | flags;
}
GP4_IMPL(0x0043c6fb, PitTime_EstimateFirstBoxToOwnBox_ESI_RetEAX, "regs(esi:ptr[0x105]:bytes) -> (eax, edx, ebp, edi, cf, pf, af, zf, sf, of); globals=fuzz:i32")

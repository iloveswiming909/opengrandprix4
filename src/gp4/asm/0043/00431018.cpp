#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>

static inline uint32_t parityFlag(uint32_t value) {
    uint32_t parity = value & 0xffu;
    parity ^= parity >> 4;
    parity ^= parity >> 2;
    parity ^= parity >> 1;
    return (parity & 1u) == 0u ? 4u : 0u;
}

// Arithmetic flags (CF PF AF ZF SF OF) of `left - right` at the given width (8 or 16 bits).
static inline uint32_t subFlags(uint32_t left, uint32_t right, uint32_t bits) {
    const uint32_t mask = (1u << bits) - 1u;
    const uint32_t sign = 1u << (bits - 1u);
    left &= mask;
    right &= mask;
    const uint32_t result = (left - right) & mask;
    return (left < right ? 1u : 0u)
        | parityFlag(result)
        | (((left ^ right ^ result) & 0x10u) != 0u ? 0x10u : 0u)
        | (result == 0u ? 0x40u : 0u)
        | ((result & sign) != 0u ? 0x80u : 0u)
        | ((((left ^ right) & (left ^ result) & sign) != 0u) ? 0x800u : 0u);
}

// Flags of a logic result (test / or) at the given width: CF = OF = AF = 0.
static inline uint32_t logicFlags(uint32_t result, uint32_t bits) {
    const uint32_t mask = (1u << bits) - 1u;
    const uint32_t sign = 1u << (bits - 1u);
    result &= mask;
    return parityFlag(result) | (result == 0u ? 0x40u : 0u) | ((result & sign) != 0u ? 0x80u : 0u);
}

// Car record fields touched here (two records: esi and ebx).

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00431018
// Compares two car records (esi, ebx): the signed 16-bit difference of their positions (+0x90, or
// +0x186 when exactly one record has +0x8d bit 1 and that record has +0x9c bit 4) is rejected when it
// is within the first limit [0x603b22] but the lateral difference (+0xe2, or the 0x0040dc8a result when
// either +0x9c has bit 1) exceeds [0x603b24]. Otherwise the smaller absolute gap is recorded in each
// record's +0x138 (behind) / +0x13a (ahead) with the other record in +0x12c / +0x130 and flag
// bits 7 / 6 in +0x134. Outputs: edx (low word as the original leaves it) and the flags.
void __cdecl CarPair_RecordNearestSideCars_ESI_EBX(gp4::Regs* r) {
    CarDynamicData* esi = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->esi));
    CarDynamicData* ebx = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->ebx));
    uint32_t edx = r->edx;
    uint32_t flags = 0;

    const bool esiBit = (esi->pitFlags & 2u) != 0u;
    const bool ebxBit = (ebx->pitFlags & 2u) != 0u;
    uint16_t diff;
    if (esiBit == ebxBit) {
        diff = static_cast<uint16_t>(static_cast<int16_t>(ebx->segPosX) - static_cast<int16_t>(esi->segPosX));
    } else {
        const uint8_t gate = esiBit ? (*reinterpret_cast<uint8_t*>(const_cast<void*>(static_cast<const void*>(&esi->pitLaneState)))) : (*reinterpret_cast<uint8_t*>(const_cast<void*>(static_cast<const void*>(&ebx->pitLaneState))));
        if ((gate & 0x10u) == 0u) {
            r->eflags = (r->eflags & ~0x8d5u) | logicFlags(gate & 0x10u, 8u);
            return;
        }
        diff = static_cast<uint16_t>(static_cast<int16_t>(ebx->unk_186) - static_cast<int16_t>(esi->unk_186));
    }

    const uint32_t pushed = (edx & 0xffff0000u) | diff;

    uint16_t dx = diff;
    if (static_cast<int16_t>(dx) < 0) {
        dx = static_cast<uint16_t>(0u - dx);
    }
    const int16_t nearLimit = GP4_GLOBAL(int16_t, 0x00603b22);
    if (static_cast<int16_t>(dx) < nearLimit) {
        uint16_t lateral;
        if ((((*reinterpret_cast<uint8_t*>(const_cast<void*>(static_cast<const void*>(&esi->pitLaneState)))) | (*reinterpret_cast<uint8_t*>(const_cast<void*>(static_cast<const void*>(&ebx->pitLaneState))))) & 2u) == 0u) {
            lateral = static_cast<uint16_t>(static_cast<int16_t>(ebx->numFeetIntoLap) - static_cast<int16_t>(esi->numFeetIntoLap));
            flags = subFlags(static_cast<uint16_t>(static_cast<int16_t>(ebx->numFeetIntoLap)), static_cast<uint16_t>(static_cast<int16_t>(esi->numFeetIntoLap)), 16u);
        } else {
            gp4::Regs call = *r;
            call.st_in = 0;
            call.st_out = 0;
            gp4::call_regs(0x0040dc8a, call);
            lateral = static_cast<uint16_t>(call.eax);
            flags = call.eflags & 0x8d5u;
        }
        if ((flags & 0x80u) != 0u) {
            lateral = static_cast<uint16_t>(0u - lateral);
        }
        const int16_t lateralLimit = GP4_GLOBAL(int16_t, 0x00603b24);
        flags = subFlags(lateral, static_cast<uint16_t>(lateralLimit), 16u);
        if (static_cast<int16_t>(lateral) > lateralLimit) {
            r->edx = pushed;
            r->eflags = (r->eflags & ~0x8d5u) | flags;
            return;
        }
    }

    uint16_t gap = diff;
    if (static_cast<int16_t>(gap) < 0) {
        gap = static_cast<uint16_t>(0u - gap);
        if ((esi->flags_0x134 & 0x80u) == 0u || gap <= esi->unk_138) {
            esi->unk_138 = gap;
            esi->pCar_0x12C = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ebx));
            esi->flags_0x134 = static_cast<uint8_t>(esi->flags_0x134 | 0x80u);
        }
        if ((ebx->flags_0x134 & 0x40u) == 0u || gap <= ebx->unk_13a) {
            ebx->unk_13a = gap;
            ebx->pCar_0x130 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(esi));
            ebx->flags_0x134 = static_cast<uint8_t>(ebx->flags_0x134 | 0x40u);
            flags = logicFlags(ebx->flags_0x134, 8u);
        } else {
            flags = subFlags(gap, ebx->unk_13a, 16u);
        }
    } else {
        if ((esi->flags_0x134 & 0x40u) == 0u || gap <= esi->unk_13a) {
            esi->unk_13a = gap;
            esi->pCar_0x130 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ebx));
            esi->flags_0x134 = static_cast<uint8_t>(esi->flags_0x134 | 0x40u);
        }
        if ((ebx->flags_0x134 & 0x80u) == 0u || gap <= ebx->unk_138) {
            ebx->unk_138 = gap;
            ebx->pCar_0x12C = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(esi));
            ebx->flags_0x134 = static_cast<uint8_t>(ebx->flags_0x134 | 0x80u);
            flags = logicFlags(ebx->flags_0x134, 8u);
        } else {
            flags = subFlags(gap, ebx->unk_138, 16u);
        }
    }

    r->edx = (pushed & 0xffff0000u) | gap;
    r->eflags = (r->eflags & ~0x8d5u) | flags;
}
GP4_IMPL(0x00431018, CarPair_RecordNearestSideCars_ESI_EBX, "regs(edx:u32, ebx:ptr[0x225]:bytes, esi:ptr[0x225]:bytes) -> (edx, cf, pf, af, zf, sf, of); globals=fuzz:i32")

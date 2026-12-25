#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>

// Car record fields read or written by 0x004161fb (offsets in the names).

static inline uint32_t parityFlag(uint32_t value) {
    value &= 0xffu;
    value ^= value >> 4;
    value ^= value >> 2;
    value ^= value >> 1;
    return (value & 1u) == 0u ? 4u : 0u;
}

// Flags of TEST / AND / OR on a value of the given width (mask 0xff, 0xffff, 0xffffffff).
static inline uint32_t logicFlags(uint32_t result, uint32_t mask) {
    const uint32_t sign = (mask >> 1) + 1u;
    result &= mask;
    return parityFlag(result) | (result == 0u ? 0x40u : 0u) | ((result & sign) != 0u ? 0x80u : 0u);
}

// Flags of "cmp left, right" / "sub left, right" at the given width.
static inline uint32_t subFlags(uint32_t left, uint32_t right, uint32_t mask) {
    const uint32_t sign = (mask >> 1) + 1u;
    left &= mask;
    right &= mask;
    const uint32_t result = (left - right) & mask;
    return (left < right ? 1u : 0u)
        | parityFlag(result)
        | (((left ^ right ^ result) & 0x10u) != 0u ? 0x10u : 0u)
        | (result == 0u ? 0x40u : 0u)
        | ((result & sign) != 0u ? 0x80u : 0u)
        | (((left ^ right) & (left ^ result) & sign) != 0u ? 0x800u : 0u);
}

// Flags of "add left, right" at the given width.
static inline uint32_t addFlags(uint32_t left, uint32_t right, uint32_t mask) {
    const uint32_t sign = (mask >> 1) + 1u;
    left &= mask;
    right &= mask;
    const uint32_t result = (left + right) & mask;
    return (result < left ? 1u : 0u)
        | parityFlag(result)
        | (((left ^ right ^ result) & 0x10u) != 0u ? 0x10u : 0u)
        | (result == 0u ? 0x40u : 0u)
        | ((result & sign) != 0u ? 0x80u : 0u)
        | ((~(left ^ right) & (left ^ result) & sign) != 0u ? 0x800u : 0u);
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004161fb
// Pit-stop / stint step of the car record in esi: depending on the flag bytes +0xe5 (bit 2: in the
// pits, bit 4, bit 2 = "done"), +0xe4 (state 3..7 jumps straight to the "done" mark), the globals
// 0x00638dc4 / 0x00638ce0 / 0x00638dbc / 0x00638dc8 and the thresholds 0x006013e4 / 0x006013ea it
// raises or lowers the step counter byte +0x72 (bounded by the table limit +0x1cd and the value of
// 0x0041adbd) and finally sets bit 2 of +0xe5. Only al, dx (edx after the 0x41adbd call) and the
// flags of the last flag-writing instruction leave the routine.
void __cdecl Gearbox_ExecuteShiftRequest(gp4::Regs* r) {
    CarDynamicData* const rec = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->esi));
    uint32_t eax = r->eax;
    uint32_t edx = r->edx;
    uint32_t fl;
    uint32_t limit;
    uint16_t word;

    fl = logicFlags(rec->flags_0x0E5 & 4u, 0xffu);
    if ((rec->flags_0x0E5 & 4u) != 0u) {
        fl = logicFlags(rec->flags_0x0E5 & 0x10u, 0xffu);
        if ((rec->flags_0x0E5 & 0x10u) != 0u) goto done;
    }
    fl = logicFlags(rec->pitFlags & 0x10u, 0xffu);
    if ((rec->pitFlags & 0x10u) != 0u) {
        fl = subFlags(rec->failureType, 7u, 0xffu);
        if (rec->failureType == 7u) goto done;
    }
    fl = logicFlags(rec->flags_0x0E5 & 2u, 0xffu);
    if ((rec->flags_0x0E5 & 2u) != 0u) goto done;
    fl = subFlags(static_cast<uint32_t>(static_cast<int8_t>(rec->pitSeq)), 3u, 0xffu);
    if (static_cast<int8_t>(rec->pitSeq) >= 3) {
        fl = subFlags(static_cast<uint32_t>(static_cast<int8_t>(rec->pitSeq)), 7u, 0xffu);
        if (static_cast<int8_t>(rec->pitSeq) <= 7) goto mark;
    }
    fl = logicFlags(GP4_GLOBAL(uint8_t, 0x00638dc4), 0xffu);
    if ((GP4_GLOBAL(uint8_t, 0x00638dc4) & 0x80u) != 0u) goto step_back;
    if (GP4_GLOBAL(uint8_t, 0x00638dc4) != 0u) goto advance;
    fl = logicFlags(rec->flags_0x0E5 & 4u, 0xffu);
    if ((rec->flags_0x0E5 & 4u) != 0u) goto check_6f_bit0;
    fl = logicFlags(rec->ctrlFlags_0x0CF & 0x20u, 0xffu);
    if ((rec->ctrlFlags_0x0CF & 0x20u) == 0u) goto check_6f_bit0;
    fl = logicFlags(rec->digitalControl & 0x80u, 0xffu);
    if ((rec->digitalControl & 0x80u) != 0u) goto lookup;
    goto advance;

check_6f_bit0:
    fl = logicFlags(rec->digitalControl & 1u, 0xffu);
    if ((rec->digitalControl & 1u) == 0u) goto lookup;

advance:
    eax = (eax & 0xffffff00u) | static_cast<uint8_t>(static_cast<int8_t>(rec->currentGear));
    fl = subFlags(eax, 1u, 0xffu);
    if (static_cast<int8_t>(eax) >= 1) {
        rec->flags_0x0FF |= 4u;
        fl = logicFlags(rec->flags_0x0FF, 0xffu);
        goto advance_tail;
    }
    word = static_cast<uint16_t>(rec->unk_09a);
    edx = (edx & 0xffff0000u) | word;
    fl = subFlags(static_cast<uint32_t>(static_cast<int8_t>(rec->currentGear)), 0u, 0xffu);
    if (static_cast<int8_t>(rec->currentGear) == 0) {
        fl = logicFlags(GP4_GLOBAL(uint32_t, 0x00638ce0), 0xffffffffu);
        if ((GP4_GLOBAL(uint32_t, 0x00638ce0) & 0x80000000u) == 0u) {
            fl = subFlags(word, GP4_GLOBAL(uint16_t, 0x006013ea), 0xffffu);
            if (static_cast<int16_t>(word) >= GP4_GLOBAL(int16_t, 0x006013ea)) goto done;
            goto advance_tail;
        }
    }
    fl = subFlags(word, GP4_GLOBAL(uint16_t, 0x006013e4), 0xffffu);
    if (static_cast<int16_t>(word) >= GP4_GLOBAL(int16_t, 0x006013e4)) goto done;

advance_tail:
    fl = subFlags(eax, 1u, 0xffu);
    if (static_cast<int8_t>(eax) >= 1) {
        fl = subFlags(GP4_GLOBAL(uint32_t, 0x00638dc8), 0x2328u, 0xffffffffu);
        if (GP4_GLOBAL(int32_t, 0x00638dc8) < 0x2328) {
            rec->flags_0x0FF &= 0xfbu;
            fl = logicFlags(rec->flags_0x0FF, 0xffu);
            goto done;
        }
        fl = subFlags(eax, rec->numGears, 0xffu);
        if (static_cast<uint8_t>(eax) == rec->numGears) goto done;
    }
    limit = (eax & 0xffu) + 1u;
    fl = addFlags(eax, 1u, 0xffu);
    eax = (eax & 0xffffff00u) | (limit & 0xffu);
    goto store_step;

lookup:
    eax = (eax & 0xffffff00u) | static_cast<uint8_t>(static_cast<int8_t>(rec->currentGear));
    fl = subFlags(eax, 2u, 0xffu);
    if (static_cast<int8_t>(eax) >= 2) {
        rec->flags_0x0FF |= 4u;
        fl = logicFlags(rec->flags_0x0FF, 0xffu);
    }
    {
        gp4::Regs call = *r;
        call.st_in = 0;
        call.st_out = 0;
        call.eax = eax;
        call.edx = edx;
        gp4::call_regs(0x0041adbd, call);
        edx = call.eax;
    }
    fl = subFlags(rec->engineRPM, edx, 0xffffu);
    if (rec->engineRPM > static_cast<uint16_t>(edx)) goto done;
    fl = subFlags(static_cast<uint32_t>(static_cast<int8_t>(rec->currentGear)), 1u, 0xffu);
    if (static_cast<int8_t>(rec->currentGear) <= 1) {
        word = static_cast<uint16_t>(rec->unk_09a);
        edx = (edx & 0xffff0000u) | word;
        fl = subFlags(word, GP4_GLOBAL(uint16_t, 0x006013e4), 0xffffu);
        if (static_cast<int16_t>(word) >= GP4_GLOBAL(int16_t, 0x006013e4)) goto done;
    }
    fl = logicFlags(rec->flags_0x0E5 & 4u, 0xffu);
    if ((rec->flags_0x0E5 & 4u) != 0u) goto step_back;
    fl = logicFlags(rec->drivingAids & 1u, 0xffu);
    if ((rec->drivingAids & 1u) == 0u) goto step_back;
    fl = logicFlags(GP4_GLOBAL(uint16_t, 0x00638dbc), 0xffffu);
    if ((GP4_GLOBAL(uint16_t, 0x00638dbc) & 0x8000u) != 0u) goto advance;

step_back:
    eax = (eax & 0xffffff00u) | static_cast<uint8_t>(static_cast<int8_t>(rec->currentGear));
    fl = subFlags(eax, 2u, 0xffu);
    if (static_cast<int8_t>(eax) < 2) {
        fl = logicFlags(rec->flags_0x0E5 & 4u, 0xffu);
        if ((rec->flags_0x0E5 & 4u) != 0u) goto done;
    }
    fl = logicFlags(eax, 0xffu);
    if ((eax & 0xffu) == 0u) {
        fl = logicFlags(rec->flags_0x0E5 & 4u, 0xffu);
        if ((rec->flags_0x0E5 & 4u) == 0u) {
            fl = logicFlags(rec->unk_21d & 0x80u, 0xffu);
            if ((rec->unk_21d & 0x80u) == 0u) goto advance;
        }
    }
    fl = logicFlags(eax, 0xffu);
    if ((eax & 0x80u) == 0u) {
        limit = ((eax & 0xffu) - 1u) & 0xffu;
        fl = subFlags(eax, 1u, 0xffu);
        eax = (eax & 0xffffff00u) | limit;
        (*reinterpret_cast<uint8_t*>(const_cast<void*>(static_cast<const void*>(&rec->pitLaneState)))) |= 4u;
        fl = logicFlags((*reinterpret_cast<uint8_t*>(const_cast<void*>(static_cast<const void*>(&rec->pitLaneState)))), 0xffu);
    }

store_step:
    rec->currentGear = static_cast<int8_t>(eax);
mark:
    rec->flags_0x0E5 |= 2u;
    fl = logicFlags(rec->flags_0x0E5, 0xffu);

done:
    r->eax = eax;
    r->edx = edx;
    r->eflags = (r->eflags & ~0x8d5u) | fl;
}
GP4_IMPL(0x004161fb, Gearbox_ExecuteShiftRequest, "regs(eax:u32, edx:u32, esi:ptr[0x225]:layout=car_004161fb+gears_0041034e) -> (eax, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=thr_007c28bc+state_004161fb+setup_004112e3")

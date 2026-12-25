#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>

// Advances a pointer into the 0x160-byte track-segment ring at 0x8943a0 by one record, wrapping at the
// lap end [0x866ecc] / pit start [0x891500] / pit end [0x866ef8] exactly as the original does.
static inline uint32_t advanceRing(uint32_t p) {
    p += 0x160u;
    if (p >= GP4_GLOBAL(uint32_t, 0x00866ecc)) {
        if (p < GP4_GLOBAL(uint32_t, 0x00891500)) {
            p -= GP4_GLOBAL(uint32_t, 0x00866ec4);
        } else if (p >= GP4_GLOBAL(uint32_t, 0x00866ef8)) {
            p = GP4_GLOBAL(uint32_t, 0x00866ef8) - 0x160u;
        }
    }
    return p;
}

// Car record fields used here.

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00429c7f
// Looks ahead along the segment ring: the blend factor +0x66 is advanced by
// (+0x9a * [0x603854] >> 2) / max(+0x146, 16) and every 0x4000 carried over moves the segment
// pointers +0x1b8 and +0x1c on by one record (at most four). With the clamped factor and the moved
// pointers stored it runs 0x00427760, then puts +0x66, +0x1b8 and +0x1c back. Leaves ebx = the moved
// +0x1b8, ebp = 4 - steps, eax = (eax high : old +0x66), and ecx/edx/flags from the callee.
void __cdecl Car_UpdateRefHeadingOneTickAhead_ESI_EDI(gp4::Regs* r) {
    CarDynamicData* rec = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->esi));

    const uint16_t oldBlend = static_cast<uint16_t>(static_cast<int16_t>(rec->segNrDist_0x066));
    const uint32_t savedEax = (r->eax & 0xffff0000u) | oldBlend;
    const uint32_t oldBack = rec->pSeg_0x1B8;
    const uint32_t oldFront = (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&rec->pSeg))));

    uint32_t ebx = oldBack;
    uint32_t edi = oldFront;

    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(rec->unk_09a)) * GP4_GLOBAL(int32_t, 0x00603854);
    int32_t divisor = static_cast<int16_t>(rec->unk_146);
    if (divisor < 0x10) {
        divisor = 0x10;
    }
    int32_t remainder;
    int32_t amount = gp4::idiv64(product >> 2, divisor, &remainder);
    amount += static_cast<int32_t>(static_cast<int16_t>(rec->segNrDist_0x066));

    uint32_t ebp = 4u;
    while (amount >= 0x4000) {
        ebx = advanceRing(ebx);
        edi = advanceRing(edi);
        amount -= 0x4000;
        if (--ebp == 0u) {
            break;
        }
    }
    if (amount < 0) {
        amount = 0;
    }
    if (amount > 0x4000) {
        amount = 0x4000;
    }

    rec->segNrDist_0x066 = static_cast<int16_t>(amount);
    rec->pSeg_0x1B8 = ebx;
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&rec->pSeg)))) = edi;

    gp4::Regs call = *r;
    call.eax = static_cast<uint32_t>(amount);
    call.ebx = ebx;
    call.edx = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(oldBlend)));
    call.edi = edi;
    call.ebp = ebp;
    call.st_in = 0;
    call.st_out = 0;
    gp4::call_regs(0x00427760, call);

    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&rec->pSeg)))) = oldFront;
    rec->pSeg_0x1B8 = oldBack;
    rec->segNrDist_0x066 = static_cast<int16_t>(oldBlend);

    r->eax = savedEax;
    r->ebx = call.ebx;
    r->ecx = call.ecx;
    r->edx = call.edx;
    r->ebp = ebp;
    r->eflags = (r->eflags & ~0x8d5u) | (call.eflags & 0x8d5u);
}
GP4_IMPL(0x00429c7f, Car_UpdateRefHeadingOneTickAhead_ESI_EDI, "regs(eax:u32, esi:ptr[0x41e]:layout=rec_004275d1+car_0043c677+car_00429c7f) -> (eax, ebx, ecx, edx, ebp, cf, pf, af, zf, sf, of); globals=layout=ring_008943a0+state_00427880+ringw_00429c7f")

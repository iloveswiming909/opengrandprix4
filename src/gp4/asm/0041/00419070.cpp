#include <gp4/gp4.h>
#include <gp4/types/CarDynamicData.h>


// For each of the three pending slots (+0x2b8) of the record at esi whose deadline (+0x2ac) is
// non-zero and not after raceClock (sign of limit - deadline clear): sets bit
// min(pending - 1, 31) in dword +0xa4 of the 0xa8-byte entry returned by 0x418901 and clears the
// slot. eax is the last entry address (unchanged when no slot fired), ecx the last bit number,
// ebx = 3; the flags are those of the final "cmp ebx, 3" (ZF and PF).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00419070
void __cdecl Radio_DeliverDueMessagesToSoundRecord_ESI(gp4::Regs* r) {
    CarDynamicData* record = reinterpret_cast<CarDynamicData*>(static_cast<uintptr_t>(r->esi));
    uint32_t entryAddress = r->eax;
    uint32_t bitNumber = r->ecx;

    for (uint32_t i = 0; i < 3u; ++i) {
        if (record->unk_2b8[i] == 0u || record->arTimer_0x2AC[i] == 0u) {
            continue;
        }
        const uint32_t remaining = GP4_GLOBAL(uint32_t, 0x0066d814) - record->arTimer_0x2AC[i];
        if ((remaining & 0x80000000u) != 0u) {
            continue;
        }
        int32_t bit = static_cast<int32_t>(record->unk_2b8[i]) - 1;
        if (bit < 0) {
            bit = 0;
        }
        if (bit > 0x1f) {
            bit = 0x1f;
        }
        gp4::Regs callee = *r;
        gp4::call_regs(0x00418901, callee);
        entryAddress = callee.eax;
        bitNumber = static_cast<uint32_t>(bit);
        GP4_FIELD(uint32_t, reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(entryAddress)), 0xa4) |= 1u << bit;
        record->unk_2b8[i] = 0u;
    }

    r->eax = entryAddress;
    r->ebx = 3u;
    r->ecx = bitNumber;
    r->eflags = (r->eflags & ~0x8d5u) | 0x44u;
}
GP4_IMPL(0x00419070, Radio_DeliverDueMessagesToSoundRecord_ESI, "regs(eax:u32, ecx:u32, esi:ptr[0x2c2]:bytes) -> (eax, ebx, ecx, cf, pf, af, zf, sf, of); globals=fuzz:i32")

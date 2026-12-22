#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00408323
void __cdecl Car_GetDistPerTick_RetEAX(gp4::Regs* r) {
    uint8_t* record = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    r->eax = static_cast<uint32_t>(static_cast<int32_t>(GP4_FIELD(int16_t, record, 0xde)));
}
GP4_IMPL(0x00408323, Car_GetDistPerTick_RetEAX, "regs(esi:ptr[0xe6]:bytes) -> (eax)")

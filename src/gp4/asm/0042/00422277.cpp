#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_anCar_StaticSuspLength_4.
// FUNCTION: GP4 0x00422277
// For i in 0..3: g_anCar_StaticSuspLength_4[i] = dword [esi+0x32c+4i] + dword [esi+0x33c+4i]. eax = &g_anCar_StaticSuspLength_4;
// ecx is preserved (push/pop) and the flags are those of the last "cmp ecx, 4" (equal).
void __cdecl Car_CalcStaticSuspLengths4_RetEAX(gp4::Regs* r) {
    uint8_t* record = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    uint32_t* sums = GP4_ARRAY(uint32_t, 0x00602bf8);

    for (uint32_t i = 0; i != 4u; ++i) {
        sums[i] = GP4_FIELD(uint32_t, record, 0x32c + i * 4u) + GP4_FIELD(uint32_t, record, 0x33c + i * 4u);
    }

    r->eax = 0x00602bf8u;
    r->eflags = (r->eflags & ~0x8d5u) | 0x44u;
}
GP4_IMPL(0x00422277, Car_CalcStaticSuspLengths4_RetEAX, "regs(esi:ptr[0x344]:bytes) -> (eax, cf, pf, af, zf, sf, of); globals=fuzz:i32")

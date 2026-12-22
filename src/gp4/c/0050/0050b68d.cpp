#include <gp4/gp4.h>

// Clamped, sqrt-shaped response curve selected by the table index in ecx; eax is the base value.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050b68d
void __cdecl Light_AddHorizonGlowTerm_EAX_ECXset(gp4::Regs* r) {
    const uint32_t k = r->ecx;
    const int32_t base = static_cast<int32_t>(r->eax);
    int16_t d = static_cast<int16_t>(GP4_GLOBAL(int16_t, 0x00891210) - 0x4000);
    if (d < 0) d = static_cast<int16_t>(-d);
    d = static_cast<int16_t>(0x4000 - d);
    const int32_t e = static_cast<int32_t>(d) - GP4_ARRAY(int32_t, 0x009866ec)[k];
    if (e < 0) {
        r->eax = 0;
        return;
    }
    const int64_t p = static_cast<int64_t>(e) * GP4_ARRAY(int32_t, 0x009866fc)[k];
    const int32_t limit = static_cast<int32_t>(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 14));
    int32_t v = GP4_GLOBAL(int32_t, 0x00986760);
    int32_t add;
    int32_t n = GP4_ARRAY(int32_t, 0x0098671c)[k];
    bool broke = false;
    while (n != 0) {
        v += 0x4000;
        if (v < 0) { broke = true; break; }
        gp4::Regs rr = *r;
        rr.eax = static_cast<uint32_t>(v) << 13;
        gp4::call_regs(0x004010f3, rr);
        v = static_cast<int32_t>(rr.eax);
        --n;
    }
    if (broke) {
        add = 0;
    } else {
        if (v < 0) v = 0;
        int64_t q = static_cast<int64_t>(v) * GP4_ARRAY(int32_t, 0x0098672c)[k];
        int32_t a = static_cast<int32_t>(static_cast<uint32_t>(static_cast<uint64_t>(q) >> 14));
        q = static_cast<int64_t>(a) * GP4_ARRAY(int32_t, 0x0098670c)[k];
        a = static_cast<int32_t>(static_cast<uint32_t>(static_cast<uint64_t>(q) >> 14));
        if (a > GP4_ARRAY(int32_t, 0x0098670c)[k]) a = GP4_ARRAY(int32_t, 0x0098670c)[k];
        if (a > limit) a = limit;
        add = a;
    }
    int32_t res = base + add;
    if (res > 0x4000) res = 0x4000;
    r->eax = static_cast<uint32_t>(res);
}
GP4_IMPL(0x0050b68d, Light_AddHorizonGlowTerm_EAX_ECXset, "regs(eax:u32{=0,0x1000,0x2000,0x3000,0x4000}, ecx:u32[0..3]) -> (eax, ecx); globals=fuzz:i32; gfields={0x009866ec*4/4:i32[0..0x4000], 0x009866fc*4/4:i32[0..0x8000], 0x0098671c*4/4:u32[0..3], 0x0098672c*4/4:i32[0..0x8000], 0x0098670c*4/4:i32[0..0x4000]}")

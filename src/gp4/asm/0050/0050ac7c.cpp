#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nVec_WorkX GP4_GLOBAL(int32_t, 0x009630a8)
#define g_nVec_WorkY GP4_GLOBAL(int32_t, 0x009630ac)
#define g_nVec_WorkZ GP4_GLOBAL(int32_t, 0x009630b0)

// byte * 2048 / 15, magnitude limited to 4000h; `flags` receives those of the last cmp/neg.
static inline int32_t unpackComponent(uint8_t packed, uint32_t* flags) {
    int32_t value = (static_cast<int32_t>(static_cast<int8_t>(packed)) * 0x800) / 15;
    if (value < 0) {
        uint32_t magnitude = 0u - static_cast<uint32_t>(value);
        if (magnitude >= 0x4000u) magnitude = 0x4000u;
        *flags = gp4::flags::neg32(magnitude);
        return static_cast<int32_t>(0u - magnitude);
    }
    *flags = gp4::flags::sub32(static_cast<uint32_t>(value), 0x4000u);
    if (static_cast<uint32_t>(value) >= 0x4000u) value = 0x4000;
    return value;
}

// Inverse of the byte-120 packing: three signed bytes at edx into the work vector. All registers are
// preserved (pushal/popal); the flags are those of the last component's limit test.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050ac7c
void __cdecl Vec_Dead_UnpackByte120ToWorkVec_EDX(gp4::Regs* r) {
    const uint8_t* packed = reinterpret_cast<const uint8_t*>(r->edx);
    uint32_t flags;
    g_nVec_WorkX = unpackComponent(packed[0], &flags);
    g_nVec_WorkY = unpackComponent(packed[1], &flags);
    g_nVec_WorkZ = unpackComponent(packed[2], &flags);
    r->eflags = gp4::flags::merge(r->eflags, flags);
}
GP4_IMPL(0x0050ac7c, Vec_Dead_UnpackByte120ToWorkVec_EDX, "regs(edx:ptr[0x100]:bytes) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of)")

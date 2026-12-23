#include <gp4/gp4.h>

// Three-way compare of two records: the first (+0x28 >> 8 & 0xf) dwords, then the dwords at
// +0x20, +0x34, +0x38 and +0x3c, all unsigned. Returns -1, 0 or 1.
static __declspec(noinline) int Compare_004679f0(const uint32_t* a, const uint32_t* b) {
    const uint32_t count = (a[10] >> 8) & 0xfu;
    for (uint32_t i = 0; i < count; ++i) {
        if (a[i] < b[i]) return -1;
        if (a[i] > b[i]) return 1;
    }
    if (a[8] < b[8]) return -1;
    if (a[8] > b[8]) return 1;
    if (a[13] < b[13]) return -1;
    if (a[13] > b[13]) return 1;
    if (a[14] < b[14]) return -1;
    if (a[14] > b[14]) return 1;
    if (a[15] < b[15]) return -1;
    return b[15] < a[15];
}

// FUNCTION: GP4 0x004679f0
void __cdecl FUN_004679f0(gp4::Regs* r, const uint32_t* a, const uint32_t* b) {
    r->eax = static_cast<uint32_t>(Compare_004679f0(a, b));
}
GP4_IMPL(0x004679f0, FUN_004679f0, "regs(arg0:ptr[0x40]:{0*16/4:u32{=1,1,1,1,1,1,0,2}, 0x28:u32{=0,0x100,0x200,0x300,0xf00}}, arg1:ptr[0x40]:{0*16/4:u32{=1,1,1,1,1,1,0,2}, 0x28:u32{=0,0x100,0x200,0x300,0xf00}}) -> (eax)")

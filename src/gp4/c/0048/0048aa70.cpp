#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
// 0x2a0-byte record; the object holds 25 of them from +0x174 (the u32 table at +0x194 shares the stride).
struct Slot_0048aa70 {
    uint8_t Busy00;
    uint8_t Unknown01[7];
    uint32_t Owner08;
    uint8_t Unknown0c[0x294];
};
struct Pool_0048aa70 {
    uint8_t Unknown00[0x174];
    Slot_0048aa70 Slots174[25];
};
#pragma pack(pop)

// ftol(floor(v)): the CRT floor 0x005db88c takes a double and leaves the result on the x87 stack;
// the CRT float-to-int routine 0x005daabc truncates it to eax.
static int FloorToInt_0048aa70(double v) {
    const double f = gp4::cdecl_<0x005db88c, double>(v);
    gp4::Regs r = {};
    r.st_in = 1;
    gp4::x87::set_in_st(r, 0, gp4::x87::ext(f));
    gp4::call_regs(0x005daabc, r);
    return (int)r.eax;
}

// Looks up the amount stored in the pool's table for (index, level step) and, for index 0, hands it out slot by
// slot: each free slot (no owner, not busy) takes min(remaining, its table entry). Returns what is left.
// FUNCTION: GP4 0x0048aa70
uint32_t __fastcall ScenePool_LookupAmount(Pool_0048aa70* self, void* /*edx*/, uint32_t index, float t) {
    using namespace gp4::x87;
    const uint32_t group = GP4_ARRAY(uint8_t, 0x006444d0)[index * 4];
    const uint32_t n = GP4_ARRAY(uint32_t, 0x00644294)[group];
    uint32_t level;
    float val;
    if (n <= 1) {
        level = 0;
        val = t;
    } else {
        uint32_t c = n - 1;
        const float* p = &GP4_ARRAY(float, 0x00a4d5ec)[c + group * 5];
        while (c != 0 && *p <= t) {
            c--;
            p--;
        }
        level = c & 0xff;
        val = GP4_GLOBAL(float, 0x005f0428);
    }
    const double scaled = narrow(ext_f32(val) * ext_f32(GP4_GLOBAL(float, 0x005f0958)) + ext_f32(GP4_GLOBAL(float, 0x005f0424)));
    const int step = FloorToInt_0048aa70(scaled);
    const uint32_t* table = reinterpret_cast<const uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x194);
    const uint32_t base = level * 0x10 + (0xf - step);
    uint32_t left = table[base + index * 0xa8];
    if (index == 0 && left != 0) {
        const uint32_t* entry = table + base;
        for (int i = 0; i < 0x19; i++) {
            if (self->Slots174[i].Owner08 == 0 && self->Slots174[i].Busy00 == 0) {
                uint32_t take = entry[i * 0xa8];
                if (left < take) {
                    take = left;
                }
                left -= take;
            }
            if (left == 0) {
                break;
            }
        }
    }
    return left;
}
GP4_IMPL(0x0048aa70, ScenePool_LookupAmount, "thiscall(ptr[0x4800]:{0x174*25/0x2a0:u8{=0,1}, 0x17c*25/0x2a0:u32{=0,0,1}, 0x194*0x400/4:u32[0..3], 0x1194*0x400/4:u32[0..3], 0x2194*0x400/4:u32[0..3], 0x3194*0x2d0/4:u32[0..3]}, u32[0..3], f32[-0.5..1.5]) -> i32; gfields={0x006444d0*4/4:u32[0..3], 0x00644294*4/4:u32[0..4], 0x00a4d5e8*24/4:f32[-0.5..1.5]}")

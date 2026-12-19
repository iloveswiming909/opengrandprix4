#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00458640 {
    uint8_t Unknown00[0x1dc];
    uint32_t Count1dc;
    uint8_t* Records1e0;  // 0x54-byte records
};
#pragma pack(pop)

// FUNCTION: GP4 0x00458640
int32_t __fastcall FUN_00458640(Unknown_00458640* self, void* /*edx*/, uint32_t* out, const uint32_t* in) {
    uint32_t lo = in[0];
    uint32_t hi = in[1];
    if (lo == 0 && hi == 0) {
        out[1] = 0xffffffff;
        out[0] = 0xffffffff;
        return (int32_t)(uintptr_t)out;
    }
    uint32_t a = 0;
    uint32_t b = 0;
    if (self->Count1dc != 0) {
        const uint32_t* r = (const uint32_t*)(self->Records1e0 + 0xc);
        for (uint32_t n = self->Count1dc; n != 0; --n, r += 0x15) {
            if ((r[0] == 0 && r[1] == 0) || ((r[1] & hi) | (r[0] & lo)) != 0) {
                uint32_t id = r[-1];
                if (id > 0x20) {
                    b |= 1u << ((0x40 - id) & 31);
                } else {
                    a |= 1u << ((0x20 - id) & 31);
                }
            }
        }
    }
    out[1] = b;
    out[0] = a;
    return (int32_t)(uintptr_t)out;
}
GP4_IMPL(0x00458640, FUN_00458640, "thiscall(ptr[0x1f0]:{0x1dc:u32[0..4], 0x1e0:ptr[0x1b0]:{0x8*5/0x54:u32[0..0x44], 0xc*5/0x54:u32{=0,1,2}, 0x10*5/0x54:u32{=0,1,2}}}, ptr[8]:bytes, ptr[8]:u32{=0,1,2}) -> i32")

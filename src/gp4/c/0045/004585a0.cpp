#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004585a0 {
    uint8_t Unknown00[0x1dc];
    uint32_t Count1dc;
    uint8_t* Records1e0;  // array of 0x54-byte records, id dword at +8
};
#pragma pack(pop)

// Builds a 64-bit mask (two dwords) from the records accepted by FUN_0045c180: id <= 0x20 sets bit
// (0x20 - id) of the low dword, larger ids set bit (0x40 - id) of the high dword.
// FUNCTION: GP4 0x004585a0
int32_t __fastcall FUN_004585a0(Unknown_004585a0* self, void* /*edx*/, uint32_t* out, int32_t arg) {
    uint32_t lo = 0;
    uint32_t hi = 0;
    uint32_t off = 0;
    for (uint32_t i = 0; i < self->Count1dc; i++) {
        if (gp4::thiscall_<0x0045c180, uint8_t>(self->Records1e0 + off, arg)) {
            uint32_t id = *reinterpret_cast<uint32_t*>(self->Records1e0 + off + 8);
            if (id > 0x20) {
                hi |= 1u << ((0x40 - id) & 31);
            } else {
                lo |= 1u << ((0x20 - id) & 31);
            }
        }
        off += 0x54;
    }
    out[0] = lo;
    out[1] = hi;
    return (int32_t)(uintptr_t)out;
}
GP4_IMPL(0x004585a0, FUN_004585a0, "thiscall(ptr[0x1f0]:{0x1dc:u32[0..4], 0x1e0:ptr[0x1b0]:{0x8*5/0x54:u32[0..0x44], 0x14*5/0x54:f32{=0.0,0.5,2.0,1e30}, 0x18*5/0x54:f32{=0.0,0.5,2.0}, 0x1c*5/0x54:f32{=0.0,0.5,2.0}}}, ptr[8]:bytes, ptr[0x40]:f32) -> i32")

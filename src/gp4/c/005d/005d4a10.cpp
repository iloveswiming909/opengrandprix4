#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005d4a10 { uint8_t Unknown00[0x170]; int32_t Mode170; };
#pragma pack(pop)

// Scales the integer argument by the float at 0x005fa2a8 (negated unless the dword at +0x170 is 1) and passes
// the float to 0x005d4c80. Returns 1 in al.
// Float fields in the spec are i32 fills holding bit patterns (0, 1065353216 = 1.0f, 1073741824 = 2.0f).
// FUNCTION: GP4 0x005d4a10
uint8_t __fastcall FUN_005d4a10(Unknown_005d4a10* self, void* /*edx*/, int32_t amount, int32_t unused) {
    gp4::x87::Ext v = gp4::x87::ext_i32(amount) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa2a8));
    if (self->Mode170 != 1) {
        v = gp4::x87::fchs(v);
    }
    float f = gp4::x87::narrow_f32(v);
    gp4::thiscall_<0x005d4c80, int32_t>(self, *(uint32_t*)&f);
    return 1;
}
GP4_IMPL(0x005d4a10, FUN_005d4a10, "thiscall(ptr[0x200]:{0x1d9:u8{=0,1}, 0x160:nptr[0x120]:{0x11c:u32{=0,1}}, 0x164:nptr[0x120]:{0x11c:u32{=0,1}}, 0x170:i32{=0,1,2}, 0x174:i32{=0,1065353216,1073741824}, 0x1b4:i32{=0,1065353216}, 0x1b8:i32{=0,1065353216,1073741824}, 0x1bc:i32{=0,1065353216,1073741824}, 0x198:i32{=0,1}, 0x19c:i32{=0,1}}, i32[-100..100], i32) -> u8")

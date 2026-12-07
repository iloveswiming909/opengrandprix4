#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bdda0 {
    uint8_t Unknown00[0x178];
    int32_t Index178;
};
#pragma pack(pop)

// Collects the non-null results of 0x005bae90 for keys 1..count (count from 0x005bae70, both on the table
// object 0x00b308d8 and the index at +0x178) into the output array, then hands the end pointer to 0x005ce2f0
// on the object (`ret 4`). Returns what 0x005ce2f0 returns.
// FUNCTION: GP4 0x005bdda0
uint32_t __fastcall FUN_005bdda0(Unknown_005bdda0* self, void* /*edx*/, int32_t* out) {
    void* table = (void*)0x00b308d8;
    int32_t count = gp4::thiscall_<0x005bae70, int32_t>(table, self->Index178);
    for (int32_t key = 1; key <= count; key++) {
        int32_t value = gp4::thiscall_<0x005bae90, int32_t>(table, self->Index178, key);
        if (value != 0) {
            *out = value;
            out++;
        }
    }
    return gp4::thiscall_<0x005ce2f0, uint32_t>(self, (uint32_t*)out);
}
GP4_IMPL(0x005bdda0, FUN_005bdda0, "thiscall(ptr[0x200]:{0x178:i32[0..3], 0xd0*4/4:nptr[0x20]:{0xc:nptr[0x80]:{0x8:nptr[0x80]:{0x8:u32{=0}, 0x10:u32{0xe,0xf,0x10,0x13,0x14,0x1d,0x1e}, 0x18:u32{=0,0x1234}, 0x50:u32{=0,0x2345}, 0x64:u32{=0,0x3456}, 0x74:u32{=0,0x4567}}, 0x10:u32{0xe,0xf,0x10,0x13,0x14,0x1d,0x1e}, 0x18:u32{=0,0x1234}, 0x50:u32{=0,0x2345}, 0x64:u32{=0,0x3456}, 0x74:u32{=0,0x4567}}}}, ptr[0x200]:bytes) -> u32; gfields={0x00b308e0*4/4:nptr[0x20]:{0xc:i32[0..3], 0x10:nptr[0x20]:{0:nptr[0x20]:{0:u32{=0}, 8:i32, 0x10:u32{=0,1,2,3}}, 8:i32, 0x10:u32{=0,1,2,3}}}}")

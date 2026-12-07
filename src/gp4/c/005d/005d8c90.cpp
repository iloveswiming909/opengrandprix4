#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d8c90 {
    uint8_t Unknown00[0xfc];
    uint32_t Index0fc;
    uint8_t Unknown100[0x100];
};
#pragma pack(pop)

// Looks the object at slot [+0xfc] of the table at 0x00b35afc up; when set, lets 0x005c2360 write its
// links to the output array first. The resulting pointer is threaded through 0x005ce2f0. `ret 4`.
// FUNCTION: GP4 0x005d8c90
uint32_t* __fastcall FUN_005d8c90(Unknown_005d8c90* self, void* /*edx*/, uint32_t* out) {
    void* holder = GP4_ARRAY(void*, 0x00b35afc)[self->Index0fc];
    if (holder != nullptr) {
        out = gp4::thiscall_<0x005c2360, uint32_t*>(holder, out);
    }
    return gp4::thiscall_<0x005ce2f0, uint32_t*>(self, out);
}
GP4_IMPL(0x005d8c90, FUN_005d8c90, "thiscall(ptr[0x200]:{0xd0*4/4:u32{=0}, 0xfc:i32[0..3]}, ptr[0x200]:bytes) -> u32; gfields={0x00b35afc*4/4:nptr[0x40]:{0xc:nptr[0x20]:{0xc:nptr[0x80]:{0x8:u32{=0}, 0x10:u32{0xe,0xf,0x10,0x13,0x14,0x1d,0x1e}, 0x18:u32{=0,0x1234}, 0x50:u32{=0,0x2345}, 0x64:u32{=0,0x3456}, 0x74:u32{=0,0x4567}}}, 0x18:u32{=0}}}")

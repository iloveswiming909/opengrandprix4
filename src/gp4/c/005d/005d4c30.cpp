#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d4c30 {
    const uint32_t* Vptr00;
};
#pragma pack(pop)

typedef void(__thiscall* Slot_64)(void* self);

// Calls virtual method +0x64 unless the flag byte at 0x00b4764a is set, then runs 0x005cd4d0 on the
// sub-objects at +0xe0 and +0x120 and returns what the second leaves in eax.
// FUNCTION: GP4 0x005d4c30
int32_t __fastcall FUN_005d4c30(Unknown_005d4c30* self, void* /*edx*/) {
    if (GP4_GLOBAL(uint8_t, 0x00b4764a) == 0) {
        ((Slot_64)self->Vptr00[0x64 / 4])(self);
    }
    gp4::thiscall_<0x005cd4d0, int32_t>(reinterpret_cast<uint8_t*>(self) + 0xe0);
    return gp4::thiscall_<0x005cd4d0, int32_t>(reinterpret_cast<uint8_t*>(self) + 0x120);
}
GP4_IMPL(0x005d4c30, FUN_005d4c30, "thiscall(ptr[0x200]:{0:ptr[0x80]:{0x64:u32{=0x005cb680}}, 0x110:u32{=1}, 0x150:u32{=1}}) -> i32; gfields={0x00b4764a:u8{=0,1}}; globals=layout=d3ddev_00b2e808; comfail=off")

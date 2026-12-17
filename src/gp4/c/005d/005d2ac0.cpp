#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d2ac0 { uint8_t Unknown00[0x7c4]; uint32_t Index7c4; };
#pragma pack(pop)

// Calls 0x005d2af0 on the object when the flag byte at 0x00b304d4[index] is set, then always
// runs 0x005cebf0 on it. Index is the object's field at +0x7c4.
// FUNCTION: GP4 0x005d2ac0
int32_t __fastcall FUN_005d2ac0(Unknown_005d2ac0* self, void* /*edx*/) {
    if (GP4_ARRAY(uint8_t, 0x00b304d4)[self->Index7c4] != 0) {
        gp4::thiscall_<0x005d2af0, int32_t>(self);
    }
    return gp4::thiscall_<0x005cebf0, int32_t>(self);
}
GP4_IMPL(0x005d2ac0, FUN_005d2ac0, "thiscall(ptr[0x820]:{0x7c4:u32[0..3], 0x814:i32{=1,2}, 0x1a8:u32{=0x5fa138}}) -> i32; gfields={0x00b304d4:u8{=0,1}}; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off")

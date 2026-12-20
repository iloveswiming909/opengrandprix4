#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b6d50_Object { uint8_t Unknown00[0x30]; int32_t State30; };
#pragma pack(pop)

// When the object with the given index in the table at 0x00b3d52c is in state 0xf, runs 0x005ca540 on the
// stack arguments and then 0x005c9f00 on the object again.
// FUNCTION: GP4 0x005b6d50
void __stdcall FUN_005b6d50(int32_t index, int32_t a, int32_t b) {
    if (GP4_ARRAY(Unknown_005b6d50_Object*, 0x00b3d52c)[index]->State30 == 0xf) {
        gp4::thiscall_<0x005ca540, uint32_t>(GP4_ARRAY(void*, 0x00b3d52c)[index], a, b);
        gp4::thiscall_<0x005c9f00, int>(GP4_ARRAY(void*, 0x00b3d52c)[index]);
    }
}
GP4_IMPL(0x005b6d50, FUN_005b6d50, "stdcall(i32{=0,1,2,3}, i32[0..3], i32) -> void; gfields={0x00b3d52c*4/4:ptr[0x400]:{0x30:i32{=0xf,0,1}, 0x164:i32[0..6], 0x3d4:ptr[0x40]:bytes}}")

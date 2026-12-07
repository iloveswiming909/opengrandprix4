#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b6520 { uint8_t Unknown00[0x30]; int32_t Value30; };
#pragma pack(pop)

// If the object in slot `index` of the pointer table at 0x00b3d52c exists and its +0x30 is 0xb, returns
// the result of 0x005c7850 on it, else 0.
// FUNCTION: GP4 0x005b6520
int32_t __stdcall FUN_005b6520(int32_t index) {
    Unknown_005b6520* obj = GP4_ARRAY(Unknown_005b6520*, 0x00b3d52c)[index];
    if (obj != nullptr && obj->Value30 == 0xb) {
        return gp4::thiscall_<0x005c7850, int32_t>(obj);
    }
    return 0;
}
GP4_IMPL(0x005b6520, FUN_005b6520, "stdcall(i32[0..15]) -> i32; gfields={0x00b3d52c*16/4:nptr[0x40]:{0x30:i32{=0xb,0,1}}}")

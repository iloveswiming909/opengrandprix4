#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_005b7b80 { uint8_t Unknown00[0x30]; int32_t State30; };
#pragma pack(pop)

// NO MATCH v1: 2 cases timed out in 0x005c69b0's loop (its count is the second argument); the spec bounds it.
// Looks up the object in slot `index` of the pointer table at 0x00b3d52c; when it exists and its state at +0x30
// is 0xb, runs 0x005c5ca0 on it with (first, second). Returns the callee's result, else the index (eax is
// loaded with it first).
// FUNCTION: GP4 0x005b7b80
int32_t __stdcall FUN_005b7b80(int32_t index, int32_t first, int32_t second) {
    Object_005b7b80* obj = GP4_ARRAY(Object_005b7b80*, 0x00b3d52c)[index];
    if (obj != nullptr && obj->State30 == 0xb) {
        return gp4::thiscall_<0x005c5ca0, int32_t>(obj, first, second);
    }
    return index;
}
GP4_IMPL(0x005b7b80, FUN_005b7b80, "stdcall(i32[0..3], i32{=0,1,2}, i32[0..3]) -> i32; gfields={0x00b3d52c*4/4:nptr[0x400]:{0x30:i32{=0xb,0,1}}}")

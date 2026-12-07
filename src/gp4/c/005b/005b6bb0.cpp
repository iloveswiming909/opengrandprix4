#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b6bb0 {
    uint8_t Unknown00[0x30];
    int32_t Kind30;
};
#pragma pack(pop)

// Looks up the object at index `index` of the table at 0x00b3d52c; when it is set and its kind (+0x30) is 0xf,
// runs 0x005ca770 on it and returns that result. Otherwise eax still holds the index.
// FUNCTION: GP4 0x005b6bb0
int32_t __stdcall FUN_005b6bb0(int32_t index) {
    Unknown_005b6bb0* object = GP4_ARRAY(Unknown_005b6bb0*, 0x00b3d52c)[index];
    if (object != nullptr && object->Kind30 == 0xf) {
        return gp4::thiscall_<0x005ca770, int32_t>(object);
    }
    return index;
}
GP4_IMPL(0x005b6bb0, FUN_005b6bb0, "stdcall(i32[0..3]) -> i32; gfields={0x00b3d52c*4/4:nptr[0x400]:{0x30:i32{=0xf,0,1}, 0x35c:u8{=0}}}")

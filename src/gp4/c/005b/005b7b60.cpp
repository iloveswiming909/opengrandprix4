#include <gp4/gp4.h>

struct Object_005b7b60;
typedef int32_t(__fastcall* Slot_20)(Object_005b7b60* self, void* /*edx*/, int32_t first, int32_t second, int32_t zero);

#pragma pack(push, 1)
struct Object_005b7b60 { const uint32_t* Vptr00; };
#pragma pack(pop)

// Calls virtual slot 0x20 of the object in slot `index` of the pointer table at 0x00b3d52c with (first, second, 0).
// FUNCTION: GP4 0x005b7b60
int32_t __stdcall FUN_005b7b60(int32_t index, int32_t first, int32_t second) {
    Object_005b7b60* obj = GP4_ARRAY(Object_005b7b60*, 0x00b3d52c)[index];
    Slot_20 fn = (Slot_20)obj->Vptr00[8];
    return fn(obj, nullptr, first, second, 0);
}
GP4_IMPL(0x005b7b60, FUN_005b7b60, "stdcall(i32[0..15], i32, i32) -> i32; gfields={0x00b3d52c*16/4:ptr[0x40]:{0:ptr[0x50]:{0x20:u32{=0x005a8350}}}}")

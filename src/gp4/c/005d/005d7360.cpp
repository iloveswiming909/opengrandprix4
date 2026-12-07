#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d7360 { uint8_t Unknown00[0x720]; int32_t Value720; int32_t Value724; };
#pragma pack(pop)

// Stores the value (second stack argument) at +0x724, and also at +0x720 when the flag byte (third argument)
// is nonzero, then runs 0x005cd650 on the sub-object at +0xe0 with it. The first stack argument is unused.
// FUNCTION: GP4 0x005d7360
int32_t __fastcall FUN_005d7360(Unknown_005d7360* self, void* /*edx*/, int32_t /*unused*/, int32_t value, int32_t flag) {
    if (static_cast<uint8_t>(flag) != 0) {
        self->Value720 = value;
    }
    self->Value724 = value;
    return gp4::thiscall_<0x005cd650, int32_t>(reinterpret_cast<uint8_t*>(self) + 0xe0, value);
}
GP4_IMPL(0x005d7360, FUN_005d7360, "thiscall(ptr[0x740]:{0xf4:i32{=0}}, i32, i32{=0}, i32) -> i32")

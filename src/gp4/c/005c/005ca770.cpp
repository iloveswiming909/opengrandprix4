#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005ca770 {
    uint8_t Unknown00[0x35c];
    uint8_t Flag35c;
};
#pragma pack(pop)

// Sets the flag byte at +0x35c, then runs 0x005d4f50 on the sub-object at +0x180 with the single argument 1.0f
// (bit pattern 0x3f800000, pushed as an immediate); returns what it leaves in eax.
// Float fields are i32 fills with bit patterns (0, 1065353216 = 1.0f, 1073741824 = 2.0f).
// FUNCTION: GP4 0x005ca770
int32_t __fastcall FUN_005ca770(Unknown_005ca770* self, void* /*edx*/) {
    self->Flag35c = 1;
    return gp4::thiscall_<0x005d4f50, int32_t>(reinterpret_cast<uint8_t*>(self) + 0x180, 0x3f800000);
}
GP4_IMPL(0x005ca770, FUN_005ca770, "thiscall(ptr[0x400]:{0x300:i32{=0,1}, 0x328:i32{=0,1065353216,1073741824}, 0x32c:i32{=0,1065353216,1073741824}, 0x20c:i32{=0,1065353216}, 0x210:i32{=0,1065353216}}) -> i32")

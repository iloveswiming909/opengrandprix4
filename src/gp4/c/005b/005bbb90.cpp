#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bbb90 {
    uint8_t Unknown00[4];
    int32_t Handle04;
};
#pragma pack(pop)

// When the handle at +4 is set, passes it to 0x005c2940 (cdecl) and clears the field.
// FUNCTION: GP4 0x005bbb90
void __fastcall FUN_005bbb90(Unknown_005bbb90* self, void* /*edx*/) {
    if (self->Handle04 != 0) {
        gp4::cdecl_<0x005c2940, int>(self->Handle04);
        self->Handle04 = 0;
    }
}
GP4_IMPL(0x005bbb90, FUN_005bbb90, "thiscall(ptr[0x20]:{4:u32{=0,1,2,3,4}}) -> void; gfields={0x00b47670*8/4:u32{=0,1}}")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d43a0 {
    uint8_t Unknown00[0x6c];
    int32_t Value6c;
    int32_t Value70;
    uint8_t Unknown74[0x18];
    int32_t Value8c;
    int32_t Value90;
    uint8_t Unknown94[0x4c];
    uint8_t Member0e0[1];
};
#pragma pack(pop)

// Stores the pair (first, second) at +0x8c/+0x90 and, when the byte flag is set, also at +0x6c/+0x70; then
// forwards the pair to the sub-object at +0xe0 (0x005da5e0) and returns its result.
// FUNCTION: GP4 0x005d43a0
int32_t __fastcall FUN_005d43a0(Unknown_005d43a0* self, void* /*edx*/, int32_t first, int32_t second, uint8_t both) {
    if (both != 0) {
        self->Value6c = first;
        self->Value70 = second;
    }
    self->Value8c = first;
    self->Value90 = second;
    return gp4::thiscall_<0x005da5e0, int32_t>(self->Member0e0, first, second);
}
GP4_IMPL(0x005d43a0, FUN_005d43a0, "thiscall(ptr[0x200]:{0xe4:u32{=0}}, i32, i32, u32{0,1,0x100,2}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")

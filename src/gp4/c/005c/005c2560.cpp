#include <gp4/gp4.h>

#define DAT_00b3d318 GP4_GLOBAL(int, 0x00b3d318)
#define DAT_00b47170 GP4_GLOBAL(int, 0x00b47170)

#pragma pack(push, 1)
struct Unknown_005c2560 {
    uint8_t Unknown00[0x4c];
    int Field4c;
    int Field50;
};
#pragma pack(pop)

// Spec pins the callee short path (0xb47170 == 0); strengthen: the object-backed branch is untested.
// Forwards two object fields plus constants (0.0111f, 0.0399f as raw floats) and two globals to 0x005cd2c0.
// FUNCTION: GP4 0x005c2560
int __fastcall FUN_005c2560(Unknown_005c2560* self, void* /*edx*/) {
    return gp4::thiscall_<0x005cd2c0, int>(self, 0, self->Field4c, self->Field50, 0x3cf5c28f, 0x3d23d70a, -1,
                                          DAT_00b47170, DAT_00b3d318, 1, 1);
}
GP4_IMPL(0x005c2560, FUN_005c2560, "thiscall(ptr[0x100]:{0x4c:i32[0..3], 0x50:i32[0..3]}) -> i32; globals=layout=d3ddev_00b2e808; gfields={0x00b47170:u32{=0}, 0x00b3d318:u32{=0,1}}; comfail=off")

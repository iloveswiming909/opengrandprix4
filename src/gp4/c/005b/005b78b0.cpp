#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b78b0_Object { uint8_t Unknown00[0x30]; int32_t State30; };
#pragma pack(pop)

// Looks up the object with the given index in the pointer table at 0x00b3d52c; when it exists and its state
// (+0x30) is 0xb, runs 0x005c6400 on it. Returns the index unless the callee leaves another eax.
// FUNCTION: GP4 0x005b78b0
int32_t __stdcall FUN_005b78b0(int32_t index) {
    const Unknown_005b78b0_Object* object = GP4_ARRAY(Unknown_005b78b0_Object*, 0x00b3d52c)[index];
    if (object != nullptr && object->State30 == 0xb) {
        gp4::Regs c = {};
        c.eax = (uint32_t)index;
        c.ecx = (uint32_t)(uintptr_t)object;
        gp4::call_regs(0x005c6400, c);
        return (int32_t)c.eax;
    }
    return index;
}
GP4_IMPL(0x005b78b0, FUN_005b78b0, "stdcall(i32[0..3]) -> i32; gfields={0x00b3d52c*4/4:nptr[0x40]:{0x30:i32{=0xb,0,1}}}")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b7870_Object { uint8_t Unknown00[0x30]; int32_t State30; };
#pragma pack(pop)

// When the control with the given id exists and its state (+0x30) is 0xb, forwards the other four arguments to
// 0x005c6ea0 (first argument 1) and returns al = 1, else al = 0; the upper bits of eax are whatever was there.
// FUNCTION: GP4 0x005b7870
void __cdecl FUN_005b7870(gp4::Regs* r, int32_t index, int32_t a, int32_t b, int32_t c, int32_t d) {
    Unknown_005b7870_Object* object = GP4_ARRAY(Unknown_005b7870_Object*, 0x00b3d52c)[index];
    if (object != nullptr && object->State30 == 0xb) {
        uint32_t result = (uint32_t)gp4::thiscall_<0x005c6ea0, int>(object, 1, a, b, c, d);
        r->eax = (result & 0xffffff00u) | 1u;
        return;
    }
    r->eax &= 0xffffff00u;
}
GP4_IMPL(0x005b7870, FUN_005b7870, "regs(eax:u32, arg0:i32[0..3], arg1:i32, arg2:i32, arg3:i32, arg4:nptr[0x20]:{0:u32{=0x41414141,0,0x4100}, 4:u32{=0x42,0x424242}}) -> (eax); pop=20; gfields={0x00b3d52c*4/4:nptr[0x300]:{*bytes, 0x30:i32{=0xb,0,1}, 0x120:ptr[0x40]:bytes}}")

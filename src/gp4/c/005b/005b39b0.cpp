#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_005b39b0 { const uint32_t* Vptr00; };
struct Unknown_005b39b0 { uint8_t Unknown00[0x25c]; Object_005b39b0** Objects25c; };
#pragma pack(pop)

typedef int32_t(__stdcall* Method20)(Object_005b39b0* self, int32_t* value);
typedef int32_t(__stdcall* Method44)(Object_005b39b0* self, int32_t value);

// Looks up the object in slot (index & 0xffff) of the pointer table at +0x25c. No object: returns 0xbbf. Otherwise
// asks it (vtable +0x20) for its current value (an out parameter starting at the index argument); when that equals the
// target returns 0, else sets the target through vtable +0x44 and returns 1 when that returned nonzero.
// FUNCTION: GP4 0x005b39b0
int32_t __fastcall FUN_005b39b0(Unknown_005b39b0* self, void* /*edx*/, int32_t index, int32_t target) {
    Object_005b39b0* object = self->Objects25c[(uint32_t)index & 0xffff];
    if (object == nullptr) {
        return 0xbbf;
    }
    int32_t current = index;
    reinterpret_cast<Method20>(object->Vptr00[0x20 / 4])(object, &current);
    if (current == target) {
        return 0;
    }
    object = self->Objects25c[(uint32_t)index & 0xffff];
    return reinterpret_cast<Method44>(object->Vptr00[0x44 / 4])(object, target) != 0;
}
GP4_IMPL(0x005b39b0, FUN_005b39b0, "thiscall(ptr[0x280]:{0x25c:ptr[0x20]:{0*4/4:nptr[0x80]:{0:ptr[0x60]:{0x20:u32{=0x005a82a0}, 0x44:u32{=0x005a82a0}}}}}, i32{=0,1,2,3,0x10000,0x10001,0x20003}, i32{=0,1,2,3,0x10000,0x10001,0x20003}) -> i32")

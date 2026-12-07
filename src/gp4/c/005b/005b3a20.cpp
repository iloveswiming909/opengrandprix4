#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_005b3a20 { const uint32_t* Vptr00; };
struct Unknown_005b3a20 { uint8_t Unknown00[0x1cc]; Object_005b3a20* Object1cc; };
#pragma pack(pop)

typedef int32_t(__stdcall* Method3c)(Object_005b3a20* self, int32_t arg);

// No object at +0x1cc: returns 0xbbf. Otherwise calls its stdcall virtual method at vtable +0x3c with
// (object, -(arg & 0xffff)) and returns 1 when it returned nonzero, else 0.
// FUNCTION: GP4 0x005b3a20
int32_t __fastcall FUN_005b3a20(Unknown_005b3a20* self, void* /*edx*/, uint32_t arg) {
    Object_005b3a20* object = self->Object1cc;
    if (object == nullptr) {
        return 0xbbf;
    }
    Method3c method = reinterpret_cast<Method3c>(object->Vptr00[0x3c / 4]);
    return method(object, -static_cast<int32_t>(arg & 0xffff)) != 0;
}
GP4_IMPL(0x005b3a20, FUN_005b3a20, "thiscall(ptr[0x1e0]:{0x1cc:nptr[0x20]:{0:ptr[0x60]:{0x3c:u32{=0x005a82a0}}}}, u32{=0,1,2,0x10000,0x10001,0x20003}) -> i32")

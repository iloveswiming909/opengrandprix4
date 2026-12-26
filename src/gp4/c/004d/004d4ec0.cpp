#include <gp4/gp4.h>
#include <gp4/types/Class_005f0f48.h>

struct Engine_004d4ec0;
typedef int(__thiscall* EngineClose_004d4ec0)(Engine_004d4ec0*);
typedef void*(__thiscall* EngineDelete_004d4ec0)(Engine_004d4ec0*, int);

#pragma pack(push, 1)
// The audio engine object held at +0x14c: only its vtable is used here.
struct Engine_004d4ec0 { uint32_t* Vtable00; };
#pragma pack(pop)

// Scalar deleting destructor: stores the vtable pointer 0x005f0f48 at +0. When the object at +0x14c is
// set it gets its byte (0x005a9d70) set from +0xe; if the flag byte at +0x131 is 1 it is closed
// (virtual slot 0x74) and then deleted (virtual slot 0x18 with 1). When bit 0 of flags is set the
// object itself is freed with 0x00446a60. Returns this.
// FUNCTION: GP4 0x004d4ec0
Class_005f0f48* __fastcall Class_005f0f48_DeletingDestructor(Class_005f0f48* self, void* /*edx*/, uint32_t flags) {
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0f48;
    if ((*reinterpret_cast<Engine_004d4ec0**>(const_cast<void*>(static_cast<const void*>(&self->target_14c)))) != nullptr) {
        gp4::thiscall_<0x005a9d70, int>((*reinterpret_cast<Engine_004d4ec0**>(const_cast<void*>(static_cast<const void*>(&self->target_14c)))), static_cast<int>(self->code_0e));
        if (self->armed_131 == 1) {
            Engine_004d4ec0* engine = (*reinterpret_cast<Engine_004d4ec0**>(const_cast<void*>(static_cast<const void*>(&self->target_14c))));
            reinterpret_cast<EngineClose_004d4ec0>(engine->Vtable00[0x74 / 4])(engine);
            engine = (*reinterpret_cast<Engine_004d4ec0**>(const_cast<void*>(static_cast<const void*>(&self->target_14c))));
            if (engine != nullptr) {
                reinterpret_cast<EngineDelete_004d4ec0>(engine->Vtable00[0x18 / 4])(engine, 1);
            }
        }
    }
    if (flags & 1) {
        gp4::cdecl_<0x00446a60, int>(self);
    }
    return self;
}
GP4_IMPL(0x004d4ec0, Class_005f0f48_DeletingDestructor, "thiscall(ptr[0x160]:{0xe:u8, 0x131:u8{0,1,2}, 0x14c:nptr[656]:layout=sndeng_005ac7a0}, u32) -> i32")

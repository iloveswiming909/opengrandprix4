#include <gp4/gp4.h>
#include <gp4/types/Class_005f0f48.h>

#pragma pack(push, 1)
struct Unknown_004d4f80_Obj { uint32_t* Vtable00; };
#pragma pack(pop)

// Resets the vptr, then when the object at +0x14c exists notifies 0x005a9d70 with the byte at +0xe and, when
// the flag at +0x131 is 1, calls its slot +0x74 and then its deleting destructor (slot +0x18, argument 1).
// Callers read ecx and edx afterwards, so the register file is carried through every call.
// FUNCTION: GP4 0x004d4f80
void __cdecl Class_005f0f48_Destructor(gp4::Regs* r) {
    Class_005f0f48* self = reinterpret_cast<Class_005f0f48*>(r->ecx);
    (*reinterpret_cast<uint32_t*>(const_cast<void*>(static_cast<const void*>(&self->vtable)))) = 0x005f0f48;
    r->ecx = reinterpret_cast<uint32_t>((*reinterpret_cast<Unknown_004d4f80_Obj**>(const_cast<void*>(static_cast<const void*>(&self->target_14c)))));
    if ((*reinterpret_cast<Unknown_004d4f80_Obj**>(const_cast<void*>(static_cast<const void*>(&self->target_14c)))) != nullptr) {
        r->eax = (r->eax & 0xffffff00u) | self->code_0e;
        const uint32_t a1[1] = {r->eax};
        gp4::call_regs_stdcall(0x005a9d70, *r, a1);
        if (self->armed_131 == 1) {
            Unknown_004d4f80_Obj* o = (*reinterpret_cast<Unknown_004d4f80_Obj**>(const_cast<void*>(static_cast<const void*>(&self->target_14c))));
            r->ecx = reinterpret_cast<uint32_t>(o);
            r->edx = o->Vtable00[0];
            gp4::call_regs(o->Vtable00[0x74 / 4], *r);
            o = (*reinterpret_cast<Unknown_004d4f80_Obj**>(const_cast<void*>(static_cast<const void*>(&self->target_14c))));
            r->ecx = reinterpret_cast<uint32_t>(o);
            if (o != nullptr) {
                r->eax = o->Vtable00[0];
                const uint32_t one[1] = {1};
                gp4::call_regs_stdcall(o->Vtable00[0x18 / 4], *r, one);
            }
        }
    }
}
GP4_IMPL(0x004d4f80, Class_005f0f48_Destructor, "regs(ecx:ptr[0x160]:{0xe:u8, 0x131:u8{=0,1}, 0x14c:nptr[0x80]:{0:ptr[0x80]:{0x18:u32{=0x0046b3c0}, 0x74:u32{=0x005cb680}}}}, eax:u32, edx:u32) -> (ecx, edx)")

#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005faa50.h>

#pragma pack(push, 1)
struct Unknown_005d8870 {
    uint8_t Unknown00[0x14];
    uint32_t Value14;
    uint32_t Unknown18;
    uint32_t Value1c;
    uint32_t HolderIndex20;
    float Value24;
    float Value28;
    uint8_t Unknown2c[0x18];
    uint32_t Value44;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005d8870
void __cdecl FUN_005d8870(gp4::Regs* r, Unknown_005d8870* target, int32_t flag) {
    Class_005faa50* self = reinterpret_cast<Class_005faa50*>(static_cast<uintptr_t>(r->ecx));

    if (target != self->field_11c) {
        target->Value14 = target->Value1c;
        gp4::thiscall_<0x005c1250, void>(GP4_ARRAY(void*, 0x00b35afc)[self->field_0fc]);
        self->field_0fc = target->HolderIndex20;
        int eax = gp4::thiscall_<0x005c12c0, int>(GP4_ARRAY(void*, 0x00b35afc)[self->field_0fc]);
        self->field_11c = target;
        void* first = reinterpret_cast<void*>(GP4_FIELD(uint32_t, self, 0xe0));
        if (first != nullptr) {
            self->field_114 = 0;
            eax = gp4::thiscall_<0x005d5320, int>(first);
        }
        void* second = reinterpret_cast<void*>(GP4_FIELD(uint32_t, self, 0xe4));
        if (second != nullptr) {
            self->field_110 = 0;
            eax = gp4::thiscall_<0x005d5320, int>(second);
        }
        if (static_cast<uint8_t>(flag) == 0) {
            gp4::Regs append = {};
            append.eax = static_cast<uint32_t>(eax) & 0xffffff00u;
            append.ecx = reinterpret_cast<uint32_t>(&self->member_0e8);
            append.edx = self->field_0fc;
            const uint32_t args[1] = {self->field_0fc};
            gp4::call_regs_stdcall(0x005bb260, append, args);
        }
        reinterpret_cast<Unknown_005d8870*>(self->field_11c)->Value44 = static_cast<uint32_t>(self->field_28);
    }

    uint32_t edx = GP4_FIELD(uint32_t, self, 0x2c);
    void* holder = GP4_ARRAY(void*, 0x00b35afc)[edx];
    void* current = *reinterpret_cast<void**>(static_cast<uint8_t*>(holder) + 0x1c);
    if (current != nullptr) {
        edx = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(current) + 0x28);
        if (edx == static_cast<uint32_t>(self->field_28)) {
            const uint32_t* vtable = reinterpret_cast<const uint32_t*>(self->vtable);
            gp4::Regs call = *r;
            call.eax = static_cast<uint32_t>(self->field_28);
            call.ecx = reinterpret_cast<uint32_t>(self);
            call.edx = reinterpret_cast<uint32_t>(self->vtable);
            call.esi = reinterpret_cast<uint32_t>(self);
            call.edi = reinterpret_cast<uint32_t>(target);
            const uint32_t args[4] = {5, static_cast<uint32_t>(self->field_28), 0, 0};
            gp4::call_regs_stdcall(vtable[0x60 / 4], call, args);
            edx = call.edx;
        }
    }

    Unknown_005d8870* selected = reinterpret_cast<Unknown_005d8870*>(self->field_11c);
    if (selected != nullptr) {
        if (self->field_90 < selected->Value28) {
            GP4_FIELD(uint8_t, self, 0x118) = 0;
        } else if (self->field_8c < selected->Value24) {
            GP4_FIELD(uint8_t, self, 0x118) = 1;
        }
    }
    r->edx = edx;
}
GP4_IMPL(0x005d8870, FUN_005d8870, "regs(ecx:ptr[0x134]:{0:u32{=0x005fa138}, 0x28:i32{=0,1,7}, 0x2c:i32{=0,1}, 0x8c:f32{=0.0,1.0,100.0}, 0x90:f32{=0.0,1.0,100.0}, 0xe0:nptr[0x200]:layout=gadget_005ce930, 0xe4:nptr[0x200]:layout=gadget_005ce930, 0xfc:i32{=0,1}, 0x11c:u32{=0}}, arg0:nptr[0x50]:{0x1c:i32, 0x20:i32{=0,1}, 0x24:f32{=-1.0,0.0,0.5,2.0,100.0}, 0x28:f32{=-1.0,0.0,0.5,2.0,100.0}}, arg1:i32{=0,1,2,3}) -> (edx); pop=8; globals=layout=gadgets_00b3d52c+d3ddev_00b2e808; comfail=off:IDirect3DVertexBuffer8::Lock; gfields={0x00b35afc*2/4:ptr[0x40]:{0x10:u32{=1}, 0x18:u32{=0}, 0x1c:nptr[0x200]:layout=gadget_005ce930}}")

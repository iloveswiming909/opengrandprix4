#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Control_005b79d0 {
    const uint32_t* Vtable00;
    uint8_t Unknown04[0x24];
    uint32_t Id28;
    uint8_t Unknown2c[4];
    uint32_t Type30;
};
struct Holder_005b79d0 {
    uint8_t Unknown00[0x1c];
    Control_005b79d0* Current1c;
};
struct Screen_005b79d0 {
    uint8_t Unknown00[0x26c8];
    Holder_005b79d0* Holder26c8;
};
#pragma pack(pop)

#define DAT_009ed5cc GP4_GLOBAL(uint8_t, 0x009ed5cc)
#define DAT_00b3d52c GP4_ARRAY(uint32_t, 0x00b3d52c)

// FUNCTION: GP4 0x005b79d0
void __cdecl FUN_005b79d0(gp4::Regs* r, int32_t id, int32_t value) {
    gp4::Regs c = *r;
    Screen_005b79d0* self = reinterpret_cast<Screen_005b79d0*>(c.ecx);
    const uint32_t selfAddr = c.ecx;
    const uint32_t uid = static_cast<uint32_t>(id);
    const uint32_t uvalue = static_cast<uint32_t>(value);
    bool skip = false;

    if ((uvalue & 0xff) != 0) {
        Holder_005b79d0* holder = self->Holder26c8;
        c.eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(holder));
        if (holder != nullptr) {
            Control_005b79d0* current = holder->Current1c;
            c.eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(current));
            if (current != nullptr && uid == current->Id28) {
                skip = true;
            }
        }
    }

    if (!skip) {
        if (static_cast<int32_t>(uid) > 0xffff) {
            const uint32_t index = uid & 0xffff;
            uint32_t control = DAT_00b3d52c[index];
            c.ecx = control;
            gp4::call_regs(0x005bfbf0, c);
            const uint32_t selected = c.eax;
            control = DAT_00b3d52c[index];
            c.ecx = control;
            const uint32_t menuArgs[2] = {uid, uvalue};
            gp4::call_regs_stdcall(0x005c0160, c, menuArgs);
            if (selected != 0) {
                control = DAT_00b3d52c[index];
                c.ecx = control;
                const uint32_t selectedArgs[1] = {selected};
                gp4::call_regs_stdcall(0x005bf820, c, selectedArgs);
            }
        } else {
            uint32_t control = DAT_00b3d52c[uid];
            c.eax = control;
            if (control != 0) {
                Control_005b79d0* object = reinterpret_cast<Control_005b79d0*>(control);
                if (object->Type30 != 0xb) {
                    Holder_005b79d0* holder = self->Holder26c8;
                    c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(holder));
                    if (holder != nullptr) {
                        const uint32_t closeArgs[1] = {uid};
                        gp4::call_regs_stdcall(0x005c2390, c, closeArgs);
                    }
                    control = DAT_00b3d52c[uid];
                    object = reinterpret_cast<Control_005b79d0*>(control);
                    c.ecx = control;
                    c.eax = ((uvalue & 0xff) != 0 ? 1u : 0u) + 0xb;
                    if (control != 0) {
                        c.edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(object->Vtable00));
                        const uint32_t methodArgs[4] = {c.eax, 0, 1, 1};
                        gp4::call_regs_stdcall(object->Vtable00[0x60 / 4], c, methodArgs);
                    }
                }
            }
        }

        Holder_005b79d0* holder = self->Holder26c8;
        c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(holder));
        if (holder != nullptr) {
            c.eax = (c.eax & 0xffffff00u) | DAT_009ed5cc;
            if (DAT_009ed5cc != 0) {
                gp4::call_regs(0x005c1d60, c);
            }
        }
    }

    c.ecx = selfAddr;
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x005b79d0, FUN_005b79d0, "regs(eax:u32, ecx:ptr[0x26d0]:{0x26c8:nptr[0x40]:{0x1c:nptr[0x200]:{0:ptr[0x80]:{0x60:u32{=0x005ba060}}, 0x28:u32{=0,1,2}, 0x30:u32{=3,4,5}}}}, edx:u32, arg0:i32{=0,1,2,3,0x10000,0x10001,0x10002}, arg1:i32{=0,1,0x101}) -> (eax, ecx, edx); pop=8; gfields={0x009ed5cc:u8{=0,1}, 0x00b4763c:u32{=0}, 0x00b3d52c*3/4:ptr[0x200]:{0:ptr[0x80]:{0x60:u32{=0x005ba060}}, 0x28:u32{=0,1,2}, 0x30:u32{=0,3,0xb}, 0x14c:nptr[8]:{0:i32{=0,1,2,3}}, 0x174:nptr[0x20]:{0:i32{=1,2,3}, 4:i32{=0,1}, 0xc:u8{=0,1}, 0x18:nptr[0x20]:{0:i32{=1,2,3}, 4:i32{=0}, 0xc:u8{=0,1}, 0x18:u32{=0}}}}, 0x00b3d538:nptr[0x200]:{0:ptr[0x80]:{0x60:u32{=0x005ba060}}, 0x28:u32{=0,1,2}, 0x30:u32{=0,3,0xb}, 0x14c:nptr[8]:{0:i32{=0,1,2,3}}, 0x174:nptr[0x20]:{0:i32{=1,2,3}, 4:i32{=0,1}, 0xc:u8{=0,1}, 0x18:u32{=0}}}}")

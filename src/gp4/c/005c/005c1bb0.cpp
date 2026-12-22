#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c1bb0 {
    uint8_t Unknown00[0x0a];
    uint8_t Flag0a;
    uint8_t Unknown0b[0x11];
    uint32_t Object1c;
};

struct Unknown_005c1bb0_Object {
    const uint32_t* Vtable00;
    uint8_t Unknown04[0x1c];
    uint32_t Value20;
    uint8_t Unknown24[4];
    uint32_t Value28;
    uint8_t Unknown2c[4];
    uint32_t Kind30;
    uint8_t Unknown34[0x64];
    uint8_t Flag98;
    uint8_t Unknown99[0x63];
    uint32_t IndexFc;
    uint8_t Unknown100[0x4c];
    const int32_t* Key14c;
    uint8_t Unknown150[0x24];
    const void* List174;
    uint8_t Unknown178[0x88];
};
#pragma pack(pop)

static void Call_005b4500(gp4::Regs& c, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    const uint32_t args[5] = {a0, a1, a2, a3, a4};
    gp4::call_regs_cdecl(0x005b4500, c, args);
}

static void Call_005b7bf0(gp4::Regs& c, uint32_t value) {
    c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&GP4_GLOBAL(uint32_t, 0x00b2ea18)));
    const uint32_t args[5] = {0x10, value, 0, 0, 0};
    gp4::call_regs_stdcall(0x005b7bf0, c, args);
}

// FUNCTION: GP4 0x005c1bb0
void __cdecl FUN_005c1bb0(gp4::Regs* r) {
    gp4::Regs c = *r;
    Unknown_005c1bb0* self = reinterpret_cast<Unknown_005c1bb0*>(c.ecx);
    uint32_t objectAddr = self->Object1c;
    if (objectAddr != 0) {
        if (self->Flag0a == 0) {
            Unknown_005c1bb0_Object* obj = reinterpret_cast<Unknown_005c1bb0_Object*>(objectAddr);
            if (obj->Flag98 == 0 && obj->Kind30 != 3) {
                Call_005b4500(c, 2, GP4_GLOBAL(uint16_t, 0x00b47638), 0, 0, 0);
                c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&GP4_GLOBAL(uint32_t, 0x00b30498)));
                gp4::call_regs(0x005bc220, c);
                uint32_t data = c.eax;
                Call_005b4500(c, 8, GP4_GLOBAL(uint16_t, 0x00b47638), data, 0, 0);
                Call_005b4500(c, 1, GP4_GLOBAL(uint16_t, 0x00b47638), 0, 0, 0);
            }
            self->Flag0a = 1;
            objectAddr = self->Object1c;
            obj = reinterpret_cast<Unknown_005c1bb0_Object*>(objectAddr);
            if (obj->Kind30 == 3) {
                c.ecx = objectAddr;
                gp4::call_regs(0x005bfbf0, c);
                uint32_t value = c.eax;
                Call_005b7bf0(c, value);
                if (value != 0) {
                    Call_005b4500(c, 2, GP4_GLOBAL(uint16_t, 0x00b47638), 0, 0, 0);
                    c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&GP4_GLOBAL(uint32_t, 0x00b30498)));
                    gp4::call_regs(0x005bc220, c);
                    uint32_t data = c.eax;
                    Call_005b4500(c, 8, GP4_GLOBAL(uint16_t, 0x00b47638), data, 0, 0);
                    Call_005b4500(c, 1, GP4_GLOBAL(uint16_t, 0x00b47638), 0, 0, 0);
                }
            } else {
                Call_005b7bf0(c, obj->Value28);
            }
        }
        objectAddr = self->Object1c;
        Unknown_005c1bb0_Object* obj = reinterpret_cast<Unknown_005c1bb0_Object*>(objectAddr);
        c.ecx = objectAddr;
        uint32_t vtable = obj->Vtable00[0];
        gp4::call_regs(obj->Vtable00[0x50 / 4], c);
        if (static_cast<uint8_t>(c.eax) == 0) {
            objectAddr = self->Object1c;
            obj = reinterpret_cast<Unknown_005c1bb0_Object*>(objectAddr);
            c.ecx = objectAddr;
            vtable = obj->Vtable00[0];
            const uint32_t args60[4] = {8, 0, 0, 0};
            gp4::call_regs_stdcall(obj->Vtable00[0x60 / 4], c, args60);
            objectAddr = self->Object1c;
            obj = reinterpret_cast<Unknown_005c1bb0_Object*>(objectAddr);
            c.ecx = objectAddr;
            const uint32_t args68[1] = {4};
            gp4::call_regs_stdcall(obj->Vtable00[0x68 / 4], c, args68);
        }
    }
    if (GP4_GLOBAL(uint32_t, 0x00b47654) != 0) {
        c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
        const uint32_t args[1] = {0};
        gp4::call_regs_stdcall(0x005c1d00, c, args);
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
}
GP4_IMPL(0x005c1bb0, FUN_005c1bb0, "regs(ecx:ptr[0x100]:{0x0a:u8{=0,1}, 0x1c:nptr[0x200]:{0:ptr[0x80]:{0x50:u32{=0x005cb680}, 0x60:u32{=0x005ba060}, 0x68:u32{=0x005a82b0}}, 0x20:u32{=0,1}, 0x28:u32{=0,1,2,3}, 0x30:u32{=3,4}, 0x98:u8{=0,1}, 0xfc:u32{=0,1,2,3}, 0x14c:nptr[0x20]:{0:i32{=0,1,2,3}}, 0x174:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32{=0,1}, 0x18:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32{=0,1}, 0x18:nptr[0x20]:{0:i32{=0,1,2,3}, 4:i32{=0,1}}}}}}) -> (ecx); gfields={0x00b47654:u32{=0,1}, 0x00b47638:u32{=0,1}, 0x00b3d52c*4/4:ptr[0x800]:{0x78c:u32{=0xffffffff}}, 0x00b35afc*4/4:ptr[0x40]:{0x1c:nptr[0x100]:{0x30:u32{=3}, 0xfc:u32{=0,1,2,3}, 0x28:u32{=0,1,2,3}}}}")

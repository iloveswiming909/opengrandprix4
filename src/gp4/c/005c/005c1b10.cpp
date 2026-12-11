#include <gp4/gp4.h>
#include <gp4/x87.h>

struct Unknown_005c1b10_Voice;
typedef uint32_t (__fastcall *Voice_Slot4c)(Unknown_005c1b10_Voice* self, void* edx, int32_t arg);
typedef void (__fastcall *Voice_Slot68)(Unknown_005c1b10_Voice* self, void* edx, int32_t arg);
typedef void (__fastcall *Voice_Slot60)(Unknown_005c1b10_Voice* self, void* edx, int32_t a, int32_t b, int32_t c, int32_t d);

#pragma pack(push, 1)
struct Unknown_005c1b10_Voice {
    uint32_t* Vtable00;
    uint8_t Unknown04[0x90];
    float Value94;
};
struct Unknown_005c1b10 {
    uint8_t Unknown00[0xa];
    uint8_t Flag0a;
    uint8_t Unknown0b[0x11];
    Unknown_005c1b10_Voice* Voice1c;
};
#pragma pack(pop)

// Stops the voice held at +0x1c (virtual slot 0x4c with the argument; when it returns 0: slot 0x68(0) if its float
// at +0x94 equals the constant 0x005fa0c4, then slot 0x60(9,0,0,0)), then pushes event 0x11 through 0x005b7bf0 on
// 0x00b2ea18 and clears the byte at +0xa. Returns 1 (al) when a voice was present, else 0.
// Callers read ecx afterwards (left by 0x005b7bf0), so it is a regs routine.
// FUNCTION: GP4 0x005c1b10
void __cdecl FUN_005c1b10(gp4::Regs* r, int32_t arg) {
    gp4::Regs c = *r;
    Unknown_005c1b10* self = (Unknown_005c1b10*)c.ecx;
    uint8_t result = 0;
    if (self->Voice1c != nullptr) {
        Unknown_005c1b10_Voice* v = self->Voice1c;
        if ((uint8_t)((Voice_Slot4c)v->Vtable00[0x4c / 4])(v, nullptr, arg) == 0) {
            v = self->Voice1c;
            gp4::x87::Ext a = gp4::x87::ext_f32(v->Value94);
            gp4::x87::Ext b = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0c4));
            if (gp4::x87::fcom(a, b) & 0x4000) {
                ((Voice_Slot68)v->Vtable00[0x68 / 4])(v, nullptr, 0);
            }
            v = self->Voice1c;
            if (v != nullptr) {
                ((Voice_Slot60)v->Vtable00[0x60 / 4])(v, nullptr, 9, 0, 0, 0);
            }
        }
        result = 1;
    }
    c.ecx = 0x00b2ea18;
    const uint32_t a[5] = {0x11, 0, 0, 0, 0};
    gp4::call_regs_stdcall(0x005b7bf0, c, a);
    self->Flag0a = 0;
    c.eax = (c.eax & ~0xffu) | result;
    *r = c;
}
GP4_IMPL(0x005c1b10, FUN_005c1b10, "regs(ecx:ptr[0x40]:{0x1c:nptr[0xa0]:{0:ptr[0x80]:{0x4c:u32{=0x005a82b0,0x005a8270}, 0x60:u32{=0x005ba060}, 0x68:u32{=0x005a82b0}}, 0x94:f32{=0.0,1.0,0.5}}}, arg0:i32) -> (eax, ecx); pop=4")

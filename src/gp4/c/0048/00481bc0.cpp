#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_00481bc0 {
    void* Panel00;
    uint8_t Unknown04[4];
    uint8_t Enabled08;
    uint8_t Unknown09;
    uint8_t Flag0a;
    uint8_t Unknown0b;
    void* Engine0c;
    void* Target10;
};
#pragma pack(pop)

#define g_nView_Count GP4_GLOBAL(uint32_t, 0x0064594c)
#define DAT_00645954 GP4_GLOBAL(uint32_t, 0x00645954)
#define g_bPitLcd_FreezeScreenActive GP4_GLOBAL(uint8_t, 0x00852d99)

// Callers read edx after the call, so it is carried through every callee.
// FUNCTION: GP4 0x00481bc0
void __cdecl FUN_00481bc0(gp4::Regs* r) {
    Object_00481bc0* self = reinterpret_cast<Object_00481bc0*>(r->ecx);
    if (self->Enabled08 == 0) return;

    gp4::Regs call = *r;
    call.esi = r->ecx;
    call.eax = (r->eax & 0xffffff00u) | self->Enabled08;
    call.ecx = reinterpret_cast<uint32_t>(self->Engine0c);
    gp4::call_regs(0x0044c080, call);

    void* target = self->Target10;
    const uint32_t* vtable = *static_cast<uint32_t**>(target);
    call.ecx = reinterpret_cast<uint32_t>(target);
    call.eax = reinterpret_cast<uint32_t>(vtable);
    const uint32_t args[3] = { 0xffffffffu, 0, 0 };
    gp4::call_regs_stdcall(vtable[4], call, args);

    bool draw = false;
    if (g_nView_Count == 1) {
        bool checkFlag = true;
        if (DAT_00645954 != 0 && g_bPitLcd_FreezeScreenActive == 0) {
            call.ecx = reinterpret_cast<uint32_t>(self->Engine0c);
            gp4::call_regs(0x0044c080, call);
            call.ecx = r->ecx;
            gp4::call_regs(0x00481da0, call);
            checkFlag = g_nView_Count == 1;
        }
        if (checkFlag && self->Flag0a != 0) draw = true;
    }
    if (draw || g_bPitLcd_FreezeScreenActive != 0) {
        call.ecx = reinterpret_cast<uint32_t>(self->Panel00);
        gp4::call_regs(0x00482570, call);
    }
    r->edx = call.edx;
}
GP4_IMPL(0x00481bc0, FUN_00481bc0,
    "regs(eax:u32, ecx:ptr[0x30]:{0:ptr[0x60]:bytes, 8:u8{=0,1,1,1}, 0xa:u8{=0,1}, 0xc:ptr[0x24c0]:{0x24a8:u32{=0}}, 0x10:ptr[8]:{0:ptr[0x20]:{0x10:u32{=0x005a8350}}}, 0x28:u32{=0}}, edx:u32) -> (edx)"
    "; gfields={0x0064594c:u32{=1,1,2}, 0x00645954:u32{=0,1}, 0x00852d99:u8{=0,1}, 0x00a6e21c:u8{=1}}")

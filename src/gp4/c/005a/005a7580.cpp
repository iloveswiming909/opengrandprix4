#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a7580 { uint32_t Unknown00; void* Manager04; };
#pragma pack(pop)

// Looks the entry `index` up in the manager at +4 (0x005b1b70) and forwards `value` to its method
// 0x005aae70. Returns 0x1b59 when there is no manager and 7000 when the entry does not exist.
// Callers read edx afterwards, so the registers are carried through the callees' call_regs.
// FUNCTION: GP4 0x005a7580
void __cdecl FUN_005a7580(gp4::Regs* r, uint32_t index, uint32_t value) {
    auto* self = reinterpret_cast<Unknown_005a7580*>(r->ecx);
    if (self->Manager04 == nullptr) {
        r->eax = 0x1b59;
        return;
    }
    gp4::Regs call = *r;
    call.ecx = reinterpret_cast<uint32_t>(self->Manager04);
    const uint32_t a1[1] = {index};
    gp4::call_regs_stdcall(0x005b1b70, call, a1);
    if (call.eax == 0) {
        r->eax = 7000;
        r->edx = call.edx;
        return;
    }
    call.ecx = call.eax;
    const uint32_t a2[1] = {value};
    gp4::call_regs_stdcall(0x005aae70, call, a2);
    r->eax = call.eax;
    r->edx = call.edx;
}
GP4_IMPL(0x005a7580, FUN_005a7580,
         "regs(ecx:ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16[0..3], 8:ptr[0x10]:{0*4/4:nptr[0x100]:{0x1c:ptr[0x100]:{0:ptr[0xa0]:{0x8c:u32{=0x005bc6e0,0x005a82a0}, 0x90:u32{=0x005bc6e0,0x005a82a0}}}, 0x54:u16, 0x3a:u8{=0,1}, 0x56:u8{=0,2}}}, 0xc:ptr[8]:bytes}}}, eax:u32, edx:u32, arg0:u32{=0,1,2,3,4,0x10001,0xffff0003}, arg1:u32{0,1,2,3,100,0x10001,0xffff0003,0xffffffff}) -> (eax, edx); pop=8")

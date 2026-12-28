#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005a7740 { uint32_t Unknown00; uint32_t Manager04; };
#pragma pack(pop)

// Looks the entry `index` up in the manager at +4 (0x005b1b70) and, when found, runs 0x005aaf70 on it.
// Returns al = 0 when there is no manager or no entry; eax/ecx/edx are left as the callees left them.
// FUNCTION: GP4 0x005a7740
void __cdecl FUN_005a7740(gp4::Regs* r, int32_t index) {
    Unknown_005a7740* self = reinterpret_cast<Unknown_005a7740*>(r->ecx);
    r->ecx = self->Manager04;
    if (r->ecx == 0) {
        r->eax &= 0xffffff00u;
        return;
    }
    {
        const uint32_t args[1] = {static_cast<uint32_t>(index)};
        gp4::call_regs_stdcall(0x005b1b70, *r, args);
    }
    if (r->eax == 0) {
        r->eax &= 0xffffff00u;
        return;
    }
    r->ecx = r->eax;
    gp4::call_regs(0x005aaf70, *r);
}
GP4_IMPL(0x005a7740, FUN_005a7740, "regs(eax:u32, ecx:ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x18]:{0:u32{=0x005f9a10}, 4:u16[0..8], 6:u16[0..8], 8:ptr[0x40]:{0*4/4:nptr[0x60]:layout=voice_005aaf70}, 0xc:ptr[0x20]:bytes}}}, arg0:i32{=0,1,2,3,4,0x10001,-1}) -> (eax, ecx, edx); pop=4")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b7830 { uint8_t Unknown00[0x30]; int32_t Kind30; };
#pragma pack(pop)

// Looks the index up in the control table; when the control is of kind 0xb, forwards the other four
// arguments to 0x005c6ea0 (first stack argument 0) and returns al = 1, else al = 0. ecx ends as the
// control pointer on the early path, the callee's registers otherwise (`ret 0x14`).
// FUNCTION: GP4 0x005b7830
void __cdecl FUN_005b7830(gp4::Regs* r, int32_t index, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    Unknown_005b7830* control = GP4_ARRAY(Unknown_005b7830*, 0x00b3d52c)[index];
    r->eax &= 0xffffff00u;
    r->ecx = (uint32_t)(uintptr_t)control;
    if (control != nullptr && control->Kind30 == 0xb) {
        gp4::Regs c = *r;
        c.eax = a1;
        c.edx = a2;
        const uint32_t args[5] = {0, a1, a2, a3, a4};
        gp4::call_regs_stdcall(0x005c6ea0, c, args);
        r->eax = (c.eax & 0xffffff00u) | 1;
        r->ecx = c.ecx;
        r->edx = c.edx;
    }
}
GP4_IMPL(0x005b7830, FUN_005b7830, "regs(eax:u32, edx:u32, arg0:i32[0..56], arg1:i32, arg2:i32, arg3:i32, arg4:nptr[0x40]:{0*24/1:u8{=0,0x20,0x2e,0x41,0x42,0x5c,0x61,0x62}}) -> (eax, ecx, edx); pop=20; gfields={0x00b3d52c*57/4:nptr[0x2c0]:{0x30:i32{=0xb,0xb,0,1}, 0x108:ptr[0x40]:bytes, 0x120:ptr[0x40]:bytes}}")

#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the object pointer at 0x00b2dd0c is set, forwards its four stack arguments plus -1 to 0x005b5b30
// (thiscall on the object); otherwise returns leaving the caller's eax.
// FUNCTION: GP4 0x005b46d0
void __cdecl FUN_005b46d0(gp4::Regs* r, int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3) {
    uint32_t object = GP4_GLOBAL(uint32_t, 0x00b2dd0c);
    r->ecx = object;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(object));
    if (object != 0) {
        gp4::Regs c = *r;
        c.eax = (uint32_t)arg1;
        c.edx = (uint32_t)arg0;
        const uint32_t args[5] = {(uint32_t)arg0, (uint32_t)arg1, (uint32_t)arg2, (uint32_t)arg3, 0xffffffffu};
        gp4::call_regs_stdcall(0x005b5b30, c, args);
        r->eax = c.eax;
        r->ecx = c.ecx;
        r->edx = c.edx;
        r->eflags = c.eflags;
    }
}
GP4_IMPL(0x005b46d0, FUN_005b46d0, "regs(eax:u32, edx:u32, arg0:i32[0..3], arg1:i32[0..3], arg2:i32[0..3], arg3:i32[0..3]) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=0; globals=layout=d3ddev_00b2e808; gfields={0x00b2dd0c:nptr[0x100]:{0x38:ptr[16]:com=IDirect3DVertexBuffer8, 0x44:u32{=1,2}, 0x18:i32[0..3], 0x4c:u32{=0,1}, 0x34:u32{=0,1,2}}}")

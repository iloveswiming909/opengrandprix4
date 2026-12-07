#include <gp4/gp4.h>
#include <gp4/flags.h>

// When the object pointer at 0x00b2dd0c is set, tail-jumps to 0x005b5b60 with it in ecx; otherwise returns
// with eax unchanged (the original never writes eax on that path).
// FUNCTION: GP4 0x005b4700
void __cdecl FUN_005b4700(gp4::Regs* r) {
    uint32_t object = GP4_GLOBAL(uint32_t, 0x00b2dd0c);
    r->ecx = object;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(object));
    if (object == 0) {
        return;
    }
    gp4::call_regs(0x005b5b60, *r);
}
GP4_IMPL(0x005b4700, FUN_005b4700, "regs(eax:u32) -> (eax, ecx, cf, pf, af, zf, sf, of); gfields={0x00b2dd0c:nptr[0x60]:{0x40:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:nptr[0x50]:{0x4c:u32{=0}}}}}, 0x38:nptr[16]:com=IDirect3DVertexBuffer8}, 0x00b2e808:ptr[16]:com=IDirect3DDevice8}")

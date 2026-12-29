#include <gp4/gp4.h>
#include <gp4/flags.h>

// Range guard of the tyre-mark renderer: with the segment record pointer in ebx, runs the
// near-row build routine 0x0050e938 (register-passed, eax = the offset, ecx = the slot count)
// only when 0x00868500 <= ebx < 0x00868504 (unsigned); otherwise returns with the flags of the
// last compare.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050f853
void __cdecl TyreMarks_PitInner_NearRow_EBX(gp4::Regs* r) {
    using namespace gp4::flags;
    const uint32_t ebx = r->ebx;
    const uint32_t low = GP4_GLOBAL(uint32_t, 0x00868500);
    r->eflags = merge(r->eflags, sub32(ebx, low));
    if (ebx < low) {
        return;
    }
    const uint32_t high = GP4_GLOBAL(uint32_t, 0x00868504);
    r->eflags = merge(r->eflags, sub32(ebx, high));
    if (ebx >= high) {
        return;
    }
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x0050e938, c);
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->ebx = c.ebx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x0050f853, TyreMarks_PitInner_NearRow_EBX, "regs(eax:u32{4,0xfffffffc}, ebx:rec[0x008943a0,0x160,0..7], ecx:u32) -> (eax, ecx, edx, ebx, esi, edi, ebp, cf, pf, af, zf, sf, of); comfail=off; wall=900; gfields={0x00868500:u32{=0x00894660}, 0x00868504:u32{=0x00894920}, 0x00645950:u32{=0,1,2}, 0x007ad869:u8{=0,0xff}, 0x007ad894:u32{=9,0}, 0x0073d241:u8{=0,0xff}, 0x00891500:u32{=0x00894660,0x00894920}, 0x00891504:u32{=0x008943a0}, 0x0073d258:ptr[0x11000]:bytes, 0x0066d8d0:i32{=0}, 0x009e21b6:u16{=0xffff}, 0x009e21ba:u16{=0xffff}, 0x009e21c2:u16{=0xffff}, 0x009e2398:u16{=0xffff}, 0x009e239a:u16{=0xffff}, 0x009e239c:u16{=0xffff}, 0x009e23a0:u16{=0xffff}, 0x009e23a2:u16{=0xffff}, 0x00894438:u32{=0}, 0x00894598:u32{=0}, 0x008946f8:u32{=0}, 0x00894858:u32{=0}, 0x008949b8:u32{=0}, 0x00894b18:u32{=0}, 0x00894c78:u32{=0}, 0x00894dd8:u32{=0}, 0x0065d7e8*894/4:i32[0..7], 0x0065e428:u32{=1,2,3,16}, 0x0064594c:i32[1..2], 0x00a64f24:u8{=0,1}, 0x00a64f25:u8{=0,1}, 0x00a64f26:u8{=0,1}, 0x00a60718*26/4:u32{=0x20000000,0x20001000}, 0x00a64798*26/4:u32{=0x20000000,0x20001000}, 0x00a4dc28:ptr[8]:{4:ptr[0x40]:{0x24:ptr[0x2f8]:{0x38*8/0x4c:ptr[16]:com=IDirect3DTexture8, 0x14*8/0x4c:u32[0..0x1a]}}}}")

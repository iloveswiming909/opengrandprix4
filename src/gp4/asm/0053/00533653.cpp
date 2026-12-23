#include <gp4/gp4.h>
#include <gp4/flags.h>

// Allocates edx bytes of fixed global memory (thunk 0x005a48d0) and records {size, pointer} in the
// first free entry of the temp-memory table; the pointer is returned in eax. A failed allocation
// jumps through the fatal-error target at 0x008334d7. A full table leaves the block unrecorded.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00533653
void __cdecl Menu_Op74_TempMem_Alloc_EDX_RetEAX(gp4::Regs* r) {
    const uint32_t size = r->edx;
    gp4::Regs c = *r;
    c.eax = size;
    const uint32_t alloc_args[2] = {0u, size};
    gp4::call_regs_stdcall(0x005a48d0, c, alloc_args);
    c.edx = size;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));

    if (c.eax == 0u) {
        gp4::call_regs(GP4_GLOBAL(uint32_t, 0x008334d7), c);
    } else {
        gp4::call_regs(0x005336c6, c);
        if ((c.eflags & gp4::flags::CF) == 0u) {
            GP4_FIELD(uint32_t, c.edi, 0) = c.edx;
            GP4_FIELD(uint32_t, c.edi, 4) = c.eax;
            const uint32_t old = GP4_GLOBAL(uint32_t, 0x0082801c);
            GP4_GLOBAL(uint32_t, 0x0082801c) = old + 1u;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::inc32(old, c.eflags));
        }
    }

    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x00533653, Menu_Op74_TempMem_Alloc_EDX_RetEAX, "regs(edx:u32{0,1,0x10,0x100,0x1000,0xffffffff}) -> (eax, ecx, edx, edi, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x00828020*32/4:u32{=0,1}, 0x008334d7:u32{=0x005336c6}}; allocfail=1")

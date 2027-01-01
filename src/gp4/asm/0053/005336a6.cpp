#include <gp4/gp4.h>
#include <gp4/flags.h>

enum { kSlots = 16 };

// Meant to free every block of a table of 16 temporary blocks at edi. It hands the block over in eax where the callee
// takes edx, and counts in ecx, which the callee does not keep. Nothing calls it.
// FUNCTION: GP4 0x005336a6
void __cdecl TempMem_FreeAll_Broken_Unreferenced(gp4::Regs* r)
{
    gp4::Regs c = *r;
    c.esi = 0x00828020;  // g_abTempMem_Table_16x8
    c.ecx = kSlots;
    do {
        if (GP4_FIELD(uint32_t, c.edi, 0) != 0) {
            c.eax = GP4_FIELD(uint32_t, c.edi, 4);
            gp4::call_regs(0x0053367c, c);  // Menu_Op75_TempMem_Free_EDX
        }
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::dec32(c.ecx, gp4::flags::add32(c.edi, 8)));
        c.edi += 8;
    } while (--c.ecx != 0);
    c.ecx = r->ecx;
    *r = c;
}
GP4_IMPL(0x005336a6, TempMem_FreeAll_Broken_Unreferenced, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, edi:ptr[0x400]:{0*128/8:u32{=0,0,1}, 4*128/8:u32}, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp); model=0x53367c")

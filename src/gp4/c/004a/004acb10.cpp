#include <gp4/gp4.h>

// Five 0x230-byte records at 0x00a65160, then one more at 0x00a66154: each non-empty one
// (first dword set) is passed to 0x0045bcc0. Written as a regs routine because callers read
// ecx/edx: the original ends `push 0xa66154; call; pop ecx`, so ecx is the last argument
// pushed, and otherwise what the calls (or the caller) left.
// FUNCTION: GP4 0x004acb10
void __cdecl FUN_004acb10(gp4::Regs* r) {
    gp4::Regs c = *r;
    uint32_t* p = &GP4_GLOBAL(uint32_t, 0x00a65160);
    int i = 5;
    do {
        if (*p != 0) {
            const uint32_t args[1] = {reinterpret_cast<uint32_t>(p)};
            c.esi = reinterpret_cast<uint32_t>(p);
            c.edi = static_cast<uint32_t>(i);
            gp4::call_regs_cdecl(0x0045bcc0, c, args);
        }
        p += 0x8c;
        i--;
    } while (i != 0);
    uint32_t* q = &GP4_GLOBAL(uint32_t, 0x00a66154);
    c.eax = *q;
    c.esi = r->esi;
    c.edi = r->edi;
    if (c.eax != 0) {
        const uint32_t args[1] = {reinterpret_cast<uint32_t>(q)};
        gp4::call_regs_cdecl(0x0045bcc0, c, args);
        c.ecx = reinterpret_cast<uint32_t>(q);
    }
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x004acb10, FUN_004acb10, "regs(ecx:u32, edx:u32) -> (eax, ecx, edx); gfields={0x00a65160*5/0x230:nptr[0x40]:{0:ptr[0x10]:{4:ptr[0xba0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 4:i32{=-1,0,1}, 8:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0xc:u32{=0x00a80100,0x00a80200,0x00a80400,0}}, 0x00a66154:nptr[0x40]:{0:ptr[0x10]:{4:ptr[0xba0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 4:i32{=-1,0,1}, 8:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0xc:u32{=0x00a80100,0x00a80200,0x00a80400,0}}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")

#include <gp4/gp4.h>

// Draws the datalogging graph: grid and labels, a black frame two pixels outside the graph, then the
// background and foreground lap traces clipped to the graph rectangle. Keeps all registers.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005442e1
void __cdecl PerfPrint_DrawGraphFrameAndTraces(gp4::Regs* r) {
    gp4::Regs local = *r;
    gp4::call_regs(0x0054402f, local);
    gp4::stdcall_<0x00546654, void>(GP4_GLOBAL(int32_t, 0x00b1bf38));
    gp4::stdcall_<0x00508640, void>(GP4_GLOBAL(int32_t, 0x00831547) - 2, GP4_GLOBAL(int32_t, 0x0083153b) - 2,
                                    GP4_GLOBAL(int32_t, 0x0083154b) + 2, GP4_GLOBAL(int32_t, 0x0083153f) + 2);
    gp4::stdcall_<0x00508550, void>(GP4_GLOBAL(int32_t, 0x00831547), GP4_GLOBAL(int32_t, 0x0083153b),
                                    GP4_GLOBAL(int32_t, 0x0083154b), GP4_GLOBAL(int32_t, 0x0083153f));
    gp4::cdecl_<0x005085a0, void>();
    if (GP4_GLOBAL(int32_t, 0x008312d0) >= 0 && GP4_GLOBAL(uint8_t, 0x008312d5) == 0xff) {
        local.eax = 0x0083131fu;
        GP4_GLOBAL(uint8_t, 0x008312d6) = 0xff;
        local.esi = GP4_GLOBAL(uint32_t, 0x00831383);
        gp4::call_regs(0x005443a1, local);
    }
    if (GP4_GLOBAL(int32_t, 0x008312cc) >= 0 && GP4_GLOBAL(uint8_t, 0x008312d4) == 0xff) {
        local.eax = 0x0083130fu;
        GP4_GLOBAL(uint8_t, 0x008312d6) = 0;
        local.esi = GP4_GLOBAL(uint32_t, 0x006975cc);
        gp4::call_regs(0x005443a1, local);
    }
    gp4::cdecl_<0x005085c0, void>();
    gp4::cdecl_<0x00508580, void>();
}
GP4_IMPL(0x005442e1, PerfPrint_DrawGraphFrameAndTraces, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54402f+0x546654+0x508640+0x508550+0x5085a0+0x5443a1+0x5085c0+0x508580; gfields={0x008312d4:u8{=0,0xff}, 0x008312d5:u8{=0,0xff}, 0x008312cc:u32{=0,3,0xffffffff}, 0x008312d0:u32{=0,3,0xffffffff}}")

#include <gp4/gp4.h>

// With the audio transfer object (0x00b1d3dc) set: hands it 0x00b2dce8 (0x004cb030), then tail-runs
// 0x004caf10 on it. Callers read edx afterwards, so the registers are carried through.
// FUNCTION: GP4 0x00509c80
void __cdecl FUN_00509c80(gp4::Regs* r) {
    const uint32_t transfer = GP4_GLOBAL(uint32_t, 0x00b1d3dc);
    r->ecx = transfer;
    if (transfer == 0) {
        return;
    }
    const uint32_t args[1] = {0x00b2dce8};
    gp4::call_regs_stdcall(0x004cb030, *r, args);
    r->ecx = GP4_GLOBAL(uint32_t, 0x00b1d3dc);
    gp4::call_regs(0x004caf10, *r);
}
GP4_IMPL(0x00509c80, FUN_00509c80, "regs(edx:u32) -> (edx); gfields={0x00b1d3dc:nptr[0x100]:{0:ptr[0x40]:{0x10:u32{=0x005cb680}, 0x30:u32{=0x005cb680}}}}")

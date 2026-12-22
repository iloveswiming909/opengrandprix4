#include <gp4/gp4.h>

#define DAT_00b1bf44 GP4_GLOBAL(uint32_t, 0x00b1bf44)
#define DAT_00b1bf8c GP4_GLOBAL(uint32_t, 0x00b1bf8c)
#define DAT_00b1bfa8 GP4_GLOBAL(uint32_t, 0x00b1bfa8)
#define DAT_00b1bfac GP4_GLOBAL(uint32_t, 0x00b1bfac)
#define DAT_00b1c7f0 GP4_GLOBAL(uint32_t, 0x00b1c7f0)

typedef uint32_t(__stdcall* GlobalAllocFn)(uint32_t, uint32_t);

template <unsigned N>
static uint32_t CallStd(gp4::Regs& c, uint32_t addr, const uint32_t (&args)[N]) {
    gp4::call_regs_stdcall(addr, c, args);
    return c.eax;
}

// Finds the default printer, opens it and stores its DEVMODE (size, buffer, name) in globals.
// Callers read edx after the call, so it is left as the last callee produced it.
// FUNCTION: GP4 0x00507a20
void __cdecl FUN_00507a20(gp4::Regs* r) {
    gp4::Regs c = *r;
    gp4::call_regs(0x00507bc0, c);

    gp4::call_regs(0x005448eb, c);
    uint32_t name = c.eax;
    if (name != 0) {
        const uint32_t openArgs[3] = {name, 0x00b1bfa8, 0};
        CallStd(c, 0x005a4996, openArgs);
        if (c.eax != 0) {
            const uint32_t sizeArgs[6] = {DAT_00b1c7f0, DAT_00b1bfa8, name, 0, 0, 0};
            DAT_00b1bf44 = CallStd(c, 0x005a4990, sizeArgs);
            uint32_t buf = GP4_IAT(GlobalAllocFn, 0x5f0248)(0, DAT_00b1bf44 + 0x200);
            DAT_00b1bfac = buf;
            if (buf != 0) {
                const uint32_t getArgs[6] = {DAT_00b1c7f0, DAT_00b1bfa8, name, buf, buf, 2};
                CallStd(c, 0x005a4990, getArgs);
                DAT_00b1bf8c = name;
            }
            const uint32_t closeArgs[1] = {DAT_00b1bfa8};
            CallStd(c, 0x005a498a, closeArgs);
        }
    }
    r->edx = c.edx;
}
GP4_IMPL(0x00507a20, FUN_00507a20, "regs() -> (edx); pop=0; globals=layout=pool_005389b9+lang_005448eb; gfields={0x007ab538:u32[0..7], 0x00838766*8/4:u32{=0x00835807,0x00831584}, 0x0082fcb0:u32{=0xa06100}, 0x00829cb8*3/24:u32{=0,0x10,0x3f}, 0x00829d00:u32{=0}}")

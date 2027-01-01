#include <gp4/gp4.h>
#include <gp4/flags.h>

#define DAT_00826d11 GP4_GLOBAL(uint8_t*, 0x00826d11)
#define DAT_0081ea24 GP4_GLOBAL(uint32_t, 0x0081ea24)
#define DAT_008339ac GP4_GLOBAL(uint8_t, 0x008339ac)
#define DAT_008339ad GP4_GLOBAL(uint8_t, 0x008339ad)
#define DAT_008339b0 GP4_GLOBAL(int32_t, 0x008339b0)

// Loads and parses "f1system.txt". On a failed file load it builds an error text in the message buffer
// 0x00822300 and shows it with GP_MessageBoxWarn; on a parse that yields too many entries it hands over to
// the handler pointer at 0x008334d7. The registers are threaded through the regs callees: callers read eax/edx.
// FUNCTION: GP4 0x0054c2a3
void __cdecl SysCfg_LoadF1systemTxtAtStartup(gp4::Regs* r) {
    gp4::Regs c = *r;
    DAT_00826d11 = GP4_ARRAY(uint8_t, 0x00833b4a);
    c.eax = ((uint32_t)(uintptr_t)DAT_00826d11 & 0xffffff00u) | DAT_00826d11[0x55];
    gp4::call_regs(0x00536823, c);
    gp4::call_regs(0x00535d14, c);
    if (c.eflags & 1u) {
        c.edi = 0x00822300;
        c.esi = 2;
        gp4::call_regs(0x0054d798, c);
        c.esi = 0x00833b4a;
        gp4::call_regs(0x0054d7c0, c);
        *(uint8_t*)c.edi = 0xd;
        c.edi += 1;
        c.esi = 3;
        gp4::call_regs(0x0054d798, c);
        c.esi = 1;
        gp4::call_regs(0x0054d1ad, c);
        c.edi = 0x00822300;
        const uint32_t args[2] = {c.edi, c.esi};
        gp4::call_regs_stdcall(0x0054c257, c, args);
        DAT_0081ea24 = 7;
        c.eax = 0;
    } else {
        uint8_t* rec = DAT_00826d11;
        uint8_t* end = *(uint8_t**)(rec + 0x38) + *(uint32_t*)(rec + 0x40);
        end[0] = 0xd;
        end[1] = 0xa;
        end[2] = 0;
        c.esi = *(uint32_t*)(rec + 0x38);
        gp4::call_regs(0x0054c472, c);
        if (!(c.eflags & 1u)) {
            if (DAT_008339b0 > 0x66) {
                DAT_0081ea24 = 0xe;
                gp4::call_regs(GP4_GLOBAL(uint32_t, 0x008334d7), c);
                *r = c;
                return;
            }
            gp4::call_regs(0x0053728e, c);
            c.eax = 0xffffffffu;
        }
    }
    c.eax = (c.eax & 0xffffff00u) | DAT_008339ac;
    DAT_008339ad = DAT_008339ac;
    r->eax = c.eax;   // esi, edi and ebp are saved on entry and restored
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x0054c2a3, SysCfg_LoadF1systemTxtAtStartup, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x536823+0x535d14+0x54c472+0x53728e+0x54d798+0x54d7c0+0x54d1ad+0x54c257; gfields={0x00833b82:u32{=0x00a10000}}")

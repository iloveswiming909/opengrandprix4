#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bTimerQPC_FrequencyInitDone GP4_GLOBAL(uint8_t, 0x00838c4a)
#define g_dwTimerQPC_Frequency GP4_GLOBAL(uint64_t, 0x00838c4c)
#define g_dwTimerQPC_FrequencyHigh GP4_GLOBAL(uint32_t, 0x00838c50)
#define g_dwFatalError_Code GP4_GLOBAL(uint32_t, 0x0081ea24)

// FUNCTION: GP4 0x0054e59e
void __cdecl Timer_QPC_InitFrequency_CF(gp4::Regs* r) {
    if (g_bTimerQPC_FrequencyInitDone == 0) {
        const uint32_t ok = static_cast<uint32_t>(gp4::stdcall_<0x005a48c4, int32_t>(&g_dwTimerQPC_Frequency));
        r->eax = ok;
        if (static_cast<int32_t>(ok) != 1) {
            g_dwFatalError_Code = 0x15;
            r->eflags |= gp4::flags::CF;
        } else if (g_dwTimerQPC_FrequencyHigh != 0) {
            g_dwFatalError_Code = 0x16;
            r->eflags |= gp4::flags::CF;
        } else {
            g_bTimerQPC_FrequencyInitDone = 0xff;
            r->eflags &= ~gp4::flags::CF;
        }
    } else {
        gp4::cdecl_<0x0054e232, void>();
        r->eflags |= gp4::flags::CF;
    }
}
GP4_IMPL(0x0054e59e, Timer_QPC_InitFrequency_CF, "regs() -> (eax, ecx, edx, cf); gfields={0x00838c4a:u8{=0,0,0xff}}; model=0x5a48c4")

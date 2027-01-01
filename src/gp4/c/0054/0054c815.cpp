#include <gp4/gp4.h>

enum { kRounds = 400000 };

// Measures how long 400,000 rounds of the benchmark take; eax = the time in microseconds.
// FUNCTION: GP4 0x0054c815
void __cdecl SpeedTest_TimeCpuBenchLoop_400000x_RetEAX(gp4::Regs* r)
{
    gp4::call_regs(0x0054e615, *r);  // Timer_QPC_StoreStartCount
    for (uint32_t left = kRounds; left != 0; left--) {
        r->ecx = left;
        gp4::call_regs(0x0054c82f, *r);  // SpeedTest_CpuBenchBody
    }
    r->ecx = 0;
    gp4::call_regs(0x0054e6f7, *r);  // Timer_QPC_ElapsedSinceStart_PitMicrosec_RetEAX
}
GP4_IMPL(0x0054c815, SpeedTest_TimeCpuBenchLoop_400000x_RetEAX, "regs(ebx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp); model=0x54e615+0x54c82f+0x54e6f7; cases=2; maxinsn=80000000; wall=3600")

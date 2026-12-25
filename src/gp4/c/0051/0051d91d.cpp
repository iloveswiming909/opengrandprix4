#include <gp4/gp4.h>

extern "C" void __cdecl __debugbreak(void);

#define g_nNetLink_JoyPollTime_fx16 GP4_GLOBAL(uint32_t, 0x007a93c0)
#define g_dwJoyAxis_PollMask GP4_GLOBAL(uint32_t, 0x007a93c8)
#define g_nCfgTimeStep_fx16 GP4_GLOBAL(uint32_t, 0x007ad8b8)

// End of a two-PC driving-loop frame: stores min(elapsed + 1/256 s, 2 time steps); with a joystick
// axis mask, waits for the timer to move on and polls the axes. Two reads 0x1e00 or more apart hit
// int3. Callers read ecx and edx. (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x0051d91d
void __cdecl NetLinkFrame_EndOfFrameJoyPoll(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    gp4::call_regs(0x0054e6af, c);
    const uint32_t start = c.eax;
    uint32_t target = start + 0x100u;
    const uint32_t limit = g_nCfgTimeStep_fx16 << 1;
    if (target >= limit) {
        target = limit;
    }
    g_nNetLink_JoyPollTime_fx16 = target;
    c.edx = limit;
    c.eax = start;

    if (g_dwJoyAxis_PollMask != 0) {
        uint32_t now;
        do {
            gp4::call_regs(0x0054e6af, c);
            now = c.eax;
            c.edx = now;
            c.eax = start;
        } while (start == now);

        gp4::call_regs(0x0054e6af, c);
        c.edx = c.eax + 0x1e00u;
        c.eax = start;
        gp4::call_regs(0x0054e6af, c);
        c.eax -= c.edx;
        if (static_cast<int32_t>(c.eax) >= 0) {
            __debugbreak();
        }
        const uint32_t args[1] = { g_dwJoyAxis_PollMask };
        gp4::call_regs_stdcall(0x005064f0, c, args);
    }

    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x0051d91d, NetLinkFrame_EndOfFrameJoyPoll, "regs() -> (eax, ecx, edx); globals=fuzz:i32+layout=rate_007ad8b8+wait_0051d97c+timer_00838c4c; gfields={0x007a93c8:u32{=0,1}, 0x00838c4c:u32{=0x10000000}}; wall=600")

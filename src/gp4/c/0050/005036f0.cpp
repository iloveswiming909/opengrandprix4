#include <gp4/gp4.h>

#define g_dwGP2001Menu_IsActive GP4_GLOBAL(uint32_t, 0x00abc07c)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define g_nCtrlAxis_SteerEndRight GP4_GLOBAL(uint32_t, 0x007ab134)
#define g_nCtrlAxis_SteerEndLeft GP4_GLOBAL(uint32_t, 0x007ab138)
#define g_nCtrlAxis_SteerCenter GP4_GLOBAL(int32_t, 0x007ab13c)
#define g_nCtrlAxis_ThrottleFull GP4_GLOBAL(uint32_t, 0x007ab140)
#define g_nCtrlAxis_ThrottleRest GP4_GLOBAL(int32_t, 0x007ab144)
#define g_nCtrlAxis_BrakeFull GP4_GLOBAL(uint32_t, 0x007ab148)
#define g_nCtrlAxis_BrakeRest GP4_GLOBAL(uint32_t, 0x007ab14c)
#define DAT_007ab54a GP4_ARRAY(char, 0x007ab54a)

// While the menu is active, passes the steering centre and throttle rest axis values (each nudged when the
// matching flag byte is set) with the other calibration values to FUN_005b4670. The hand-written caller keeps
// eax, ecx and edx, so they go back as the call leaves them.
// FUNCTION: GP4 0x005036f0
void __cdecl FUN_005036f0(gp4::Regs* r) {
    const uint8_t nudgeSteer = static_cast<uint8_t>(GP4_REGS_ARG(0, uint32_t));
    const uint8_t nudgeThrottle = static_cast<uint8_t>(GP4_REGS_ARG(1, uint32_t));
    r->eax = g_dwGP2001Menu_IsActive;
    if (g_dwGP2001Menu_IsActive == 0) {
        return;
    }
    float steer = static_cast<float>(g_nCtrlAxis_SteerCenter);
    float throttle = static_cast<float>(g_nCtrlAxis_ThrottleRest);
    if (nudgeSteer != 0) {
        steer += DAT_005f0424;
    }
    if (nudgeThrottle != 0) {
        throttle += DAT_005f0424;
    }
    r->eax = *reinterpret_cast<uint32_t*>(&steer);
    r->ecx = g_nCtrlAxis_SteerEndLeft;
    r->edx = *reinterpret_cast<uint32_t*>(&throttle);
    const uint32_t args[8] = {r->eax, r->edx, g_nCtrlAxis_SteerEndLeft, g_nCtrlAxis_SteerEndRight,
                              g_nCtrlAxis_ThrottleFull, g_nCtrlAxis_BrakeFull, g_nCtrlAxis_BrakeRest,
                              reinterpret_cast<uint32_t>(&DAT_007ab54a[0])};
    gp4::call_regs_cdecl(0x005b4670, *r, args);
}
GP4_IMPL(0x005036f0, FUN_005036f0,
         "regs(ecx:u32, edx:u32, arg0:i32{=0,1,0x100}, arg1:i32{=0,1,0x100}) -> (eax, ecx, edx); pop=8; gfields={0x00abc07c:u32{=0,1}, 0x007ab134:i32[-1000..1000], 0x007ab138:i32[-1000..1000], 0x007ab13c:i32[-1000..1000], 0x007ab140:i32[-1000..1000], 0x007ab144:i32[-1000..1000], 0x007ab148:i32[-1000..1000], 0x007ab14c:i32[-1000..1000], 0x007ab54a:u8{=0x41,0x42,0x20,0}}")

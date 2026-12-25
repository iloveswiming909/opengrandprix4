#include <gp4/gp4.h>

#define g_dwView_SecondViewActive GP4_GLOBAL(uint32_t, 0x00a53ad0)
#define g_nInput_SecondViewSaveDepth GP4_GLOBAL(int32_t, 0x00853abe)
#define playerDynamicData GP4_GLOBAL(uint8_t*, 0x0066d820)
#define driverStatusEnabled GP4_GLOBAL(uint8_t, 0x007aafd4)
#define g_dwJoyAxis_PollMask GP4_GLOBAL(uint32_t, 0x007a93c8)

// Re-reads the player car controls once per step, inside view context 2 when the second view is
// active. Register routine: callers read eax, ecx and edx as the callees left them.
// (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x0051d856
void __cdecl Input_UpdatePlayerCarControls(gp4::Regs* r) {
    if (g_dwView_SecondViewActive != 0) {
        if (g_nInput_SecondViewSaveDepth < 1) {
            const uint32_t keep = r->eax;
            ++g_nInput_SecondViewSaveDepth;
            r->eax = g_nInput_SecondViewSaveDepth + 2;
            gp4::call_regs(0x00510309, *r);
            r->eax = keep;
        }
        r->eax = 2;
        gp4::call_regs(0x0051006c, *r);
    }

    r->esi = reinterpret_cast<uint32_t>(playerDynamicData);
    if (r->esi != 0) {
        GP4_FIELD(uint8_t, reinterpret_cast<uint8_t*>(r->esi), 0x6f) = 0;
        if (driverStatusEnabled == 0 && g_dwJoyAxis_PollMask != 0) {
            const uint32_t args[1] = { g_dwJoyAxis_PollMask };
            gp4::call_regs_stdcall(0x005064f0, *r, args);
        }
        gp4::call_regs(0x0051dcc7, *r);
        gp4::call_regs(0x0051de03, *r);
        gp4::call_regs(0x0051dfb2, *r);
        gp4::call_regs(0x0051e0bb, *r);
        gp4::call_regs(0x0051e2e2, *r);
        gp4::call_regs(0x0051e1c4, *r);
        r->esi = reinterpret_cast<uint32_t>(playerDynamicData);
        gp4::call_regs(0x0051d809, *r);
    }

    if (g_dwView_SecondViewActive != 0) {
        r->eax = 2;
        gp4::call_regs(0x00510309, *r);
        if (g_nInput_SecondViewSaveDepth != 0) {
            const uint32_t keep = r->eax;
            r->eax = g_nInput_SecondViewSaveDepth + 2;
            gp4::call_regs(0x0051006c, *r);
            --g_nInput_SecondViewSaveDepth;
            r->eax = keep;
        }
    }
}
GP4_IMPL(0x0051d856, Input_UpdatePlayerCarControls, "regs() -> (eax, ecx, edx); globals=fuzz:i32; gfields={0x00a53ad0:u32{=0,1}, 0x00853abe:u32{=0,1,0xffffffff}, 0x0066d820:nptr[0x420]:bytes, 0x007aafd4:u8{=0,1}, 0x007a93c8:u32{=0,1}}")

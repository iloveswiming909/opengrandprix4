#include <gp4/gp4.h>

// Turns this frame's mouse, keyboard, joystick or queued key input into a menu event. Registers flow from callee
// to callee; the flags on return are those of "cmp g_bMenuInput_FrameEventBits, 1" (CF: nothing happened; ZF: only
// a key event) (after gp4-decomp's note, deoka31).
#define g_dwMenuInput_UnusedPollAccumulator GP4_GLOBAL(uint32_t, 0x0082fda4)
#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_bNetLink_LocalDialogActive GP4_GLOBAL(uint8_t, 0x007aafe0)
#define g_bNetLink_ThisMachineHasControl GP4_GLOBAL(uint8_t, 0x007ab1a0)
#define g_dwMenu_CurrentMenuDefPtr GP4_GLOBAL(uint32_t, 0x0082fd34)
#define g_bMouse_Available GP4_GLOBAL(uint8_t, 0x007a9794)
#define g_bMenuInput_HeldDeviceBits GP4_GLOBAL(uint8_t, 0x0082fd6b)
#define g_bMenuInput_FrameEventBits GP4_GLOBAL(uint8_t, 0x0082fd6a)
#define g_dwJoyAxis_PollMask GP4_GLOBAL(uint32_t, 0x007a93c8)
#define g_bMenu_NavKeysEnabledLatched GP4_GLOBAL(uint8_t, 0x0082fd79)
#define DAT_007aaffc GP4_GLOBAL(uint8_t, 0x007aaffc)
#define g_bMenu_KeyQueueEnabled GP4_GLOBAL(uint8_t, 0x0082fd49)
#define g_wMenuKey_LastKeyEvent GP4_GLOBAL(uint16_t, 0x007ab00e)

static void PollJoysticks(gp4::Regs& r, uint32_t mask) {
    const uint32_t ebx = r.ebx, ecx = r.ecx, edx = r.edx;
    const uint32_t args[1] = {mask};
    gp4::call_regs_stdcall(0x005064f0, r, args);
    r.ebx = ebx;
    r.ecx = ecx;
    r.edx = edx;
}

static void PollDevices(gp4::Regs& r) {
    if (g_bNetLink_IsConnected == 0xff && g_bNetLink_LocalDialogActive != 0xff &&
        g_bNetLink_ThisMachineHasControl != 0xff)
        goto keyQueue;
    {
        gp4::Regs saved = r;
        gp4::call_regs(0x005086b0, saved);
    }
    if (g_dwMenu_CurrentMenuDefPtr == 0)
        goto keyQueue;
    if (g_bMouse_Available == 0xff && (g_bMenuInput_HeldDeviceBits & 5) == 0) {
        gp4::call_regs(0x0053c500, r);
        if (!(r.eflags & gp4::CF))
            return;
    }
    if ((g_bMenuInput_HeldDeviceBits & 6) == 0) {
        gp4::call_regs(0x0053c600, r);
        if (!(r.eflags & gp4::CF))
            return;
    }
    if ((g_bMenuInput_HeldDeviceBits & 3) == 0) {
        gp4::call_regs(0x005345c1, r);
        if (!(r.eflags & gp4::CF)) {
            PollJoysticks(r, 0);
            gp4::call_regs(0x0053c756, r);
            if (g_bMenuInput_HeldDeviceBits & 4)
                return;
            PollJoysticks(r, g_dwJoyAxis_PollMask);
            gp4::call_regs(0x0053438f, r);
            gp4::call_regs(0x0053455f, r);
            if (g_bMenu_NavKeysEnabledLatched == 0xff)
                DAT_007aaffc &= 0xef;
            if (static_cast<uint8_t>(r.edx) != 0) {
                gp4::call_regs(0x0054ef3e, r);
                g_bMenuInput_FrameEventBits |= 4;
                return;
            }
        }
    }
keyQueue:
    if ((g_bMenuInput_HeldDeviceBits & 7) == 0 && g_bMenu_KeyQueueEnabled != 0) {
        gp4::call_regs(0x0052d729, r);
        if (!(r.eflags & gp4::CF)) {
            gp4::call_regs(0x0053c4b1, r);
            g_wMenuKey_LastKeyEvent = static_cast<uint16_t>(r.eax);
            g_bMenuInput_FrameEventBits |= 1;
            gp4::call_regs(0x0054ef3e, r);
        }
    }
}

// FUNCTION: GP4 0x0053c394
void __cdecl MenuInput_PollDevicesToEvent_CF(gp4::Regs* r) {
    gp4::call_regs(0x00509b50, *r);
    g_dwMenuInput_UnusedPollAccumulator += 0x1458604;
    PollDevices(*r);
    gp4::call_regs(0x0054ec8b, *r);
    gp4::call_regs(0x0053c815, *r);
    const uint8_t bits = g_bMenuInput_FrameEventBits;
    const uint8_t diff = static_cast<uint8_t>(bits - 1);
    uint8_t parity = diff;
    parity ^= parity >> 4;
    parity ^= parity >> 2;
    parity ^= parity >> 1;
    uint32_t flags = r->eflags & ~0x8d5u;
    if (bits < 1) flags |= gp4::CF;
    if (!(parity & 1)) flags |= 0x4;
    if ((bits & 0xf) == 0) flags |= 0x10;
    if (diff == 0) flags |= gp4::ZF;
    if (diff & 0x80) flags |= gp4::SF;
    if (bits == 0x80) flags |= 0x800;
    r->eflags = flags;
}
GP4_IMPL(0x0053c394, MenuInput_PollDevicesToEvent_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32) -> (eax, ebx, ecx, edx, esi, edi, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=keyq_008245c0+menu_0084300a+state_0053d9a6+mouse_0053c500+sel_0053d8c5+key_0053c600+ctl_007ab548+mask_005345c1+hot_0054ede8+tip_0054ee4f+pool_00538a24+hover_0054ec8b; gfields={0x00b1c8c8:u32{=1,2}, 0x007aafd3:u8{0xff,0xff,0}, 0x007aafe0:u8{0xff,0,1}, 0x007ab1a0:u8{0xff,0,1}, 0x0082fd34:u32{=0,0xa38000,0xa38000,0xa38000}, 0x007a9794:u8{0xff,0xff,0}, 0x0082fd6b:u8{0,0,1,2,4,4,4,0xfe,0xff}, 0x007aaffe:u8{0,0xff}, 0x007aaffd:u8{0,0,1,8},0x0082fd49:u8{0,1,1}, 0x0082fd79:u8{0xff,0xff,0xff,1}, 0x007a979c:u32{0,1,5}, 0x007ab003:u8{0,0,2,0x0a}}")

#include <gp4/gp4.h>

#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_bNetLink_ThisMachineHasControl GP4_GLOBAL(uint8_t, 0x007ab1a0)
#define g_bMouse_Available GP4_GLOBAL(uint8_t, 0x007a9794)
#define g_bMouse_ButtonState GP4_GLOBAL(uint8_t, 0x007a9469)
#define g_dwJoyButtonBitmap GP4_GLOBAL(uint32_t, 0x007a979c)
#define g_wTimer_Countdown4Ticks GP4_GLOBAL(uint16_t, 0x007a9476)
#define g_bMenuInput_HeldDeviceBits GP4_GLOBAL(uint8_t, 0x0082fd6b)

static bool KeyDown(gp4::Regs* r, uint8_t key) {
    r->eax = (r->eax & 0xffffff00u) | key;
    gp4::call_regs(0x0052d738, *r);
    return (r->eflags & gp4::ZF) == 0;
}

// True while Space, Enter, Esc, a joystick button or a mouse button is held.
static __forceinline bool AnyInputHeld(gp4::Regs* r) {
    if (KeyDown(r, 0x20) || KeyDown(r, 0x0d) || KeyDown(r, 0x1b)) return true;
    gp4::call_regs(0x005345c1, *r);
    if ((r->eflags & gp4::CF) == 0) {
        gp4::stdcall_<0x005064f0, int>(0);
        r->eax = g_dwJoyButtonBitmap;
        if (r->eax != 0) return true;
    }
    if (g_bMouse_Available == 0xff) {
        r->eax = (r->eax & 0xffffff00u) | g_bMouse_ButtonState;
        if ((r->eax & 0xff) != 0) return true;
    }
    return false;
}

// Waits until Space, Enter, Esc, all joystick buttons and the mouse buttons are up, emptying the
// key queue meanwhile; a link game exchanges packets every 8 timer ticks (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0053e0e2
void __cdecl Input_WaitUntilAllInputsReleased(gp4::Regs* r) {
    if (g_bNetLink_IsConnected != 0xff) {
        for (;;) {
            gp4::call_regs(0x00509b50, *r);
            gp4::call_regs(0x005ae990, *r);
            gp4::call_regs(0x00549e2c, *r);
            gp4::cdecl_<0x005086b0, int>();
            if (!AnyInputHeld(r)) break;
            gp4::call_regs(0x0052d752, *r);
        }
    } else if (g_bNetLink_ThisMachineHasControl == 0xff) {
        for (;;) {
            gp4::call_regs(0x00509b50, *r);
            gp4::call_regs(0x005ae990, *r);
            gp4::call_regs(0x0054a848, *r);
            if (r->eflags & gp4::CF) goto done;
            g_wTimer_Countdown4Ticks = 8;
            do {
                if (!AnyInputHeld(r)) goto sync;
                gp4::call_regs(0x0052d752, *r);
            } while (g_wTimer_Countdown4Ticks != 0);
            gp4::call_regs(0x0054ac83, *r);
            gp4::call_regs(0x0054a2c3, *r);
            if (r->eflags & gp4::CF) goto done;
        }
    } else {
    sync:
        gp4::call_regs(0x0054aff0, *r);
    }
done:
    g_bMenuInput_HeldDeviceBits = 0;
}
GP4_IMPL(0x0053e0e2, Input_WaitUntilAllInputsReleased, "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx); gfields={0x00b1c8c8:u32{=1}}; emu=skip:win32 PeekMessageA")

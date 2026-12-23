#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwMenu_CurrentMenuDefPtr GP4_GLOBAL(uint32_t, 0x0082fd34)
#define g_dwMenu_WindowStackEntryPtr GP4_GLOBAL(uint32_t, 0x0082fd62)
#define g_bMenu_EnterLeaveMode GP4_GLOBAL(uint8_t, 0x0082fd61)
#define g_bMenu_ResetInputStateOnNextEnter GP4_GLOBAL(uint8_t, 0x0082fd30)
#define g_nMenu_InputLockItemNo GP4_GLOBAL(uint32_t, 0x0082fd40)
#define g_bMenu_InputLockedToItem GP4_GLOBAL(uint8_t, 0x0082fd44)
#define g_bMenu_FocusedItemNo GP4_GLOBAL(uint8_t, 0x0082fd45)
#define g_bMenu_NavKeysEnabled GP4_GLOBAL(uint8_t, 0x0082fd46)
#define DAT_0082fd48 GP4_GLOBAL(uint8_t, 0x0082fd48)
#define g_bMenu_RunHeaderHookOnce GP4_GLOBAL(uint8_t, 0x0082fd5f)
#define g_bMenu_RunDrawHookOnce GP4_GLOBAL(uint8_t, 0x0082fd60)
#define DAT_0082fd78 GP4_GLOBAL(uint8_t, 0x0082fd78)
#define g_nMenuMouse_CapturedItemNo GP4_GLOBAL(uint32_t, 0x0082fd88)
#define g_bMenu_ExitItemReleased GP4_GLOBAL(uint8_t, 0x0081e4fa)
#define g_dwMenuPrsrv_CurSnapshotPtr GP4_ARRAY(uint8_t, 0x0082fd38)

static void SetFlags(gp4::Regs& c, uint32_t arith) { c.eflags = gp4::flags::merge(c.eflags, arith); }

// Menu entry: esi = menu definition, edi = window stack entry, dl = mode (0 fresh, 1/2 return).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0053c8fa
void __cdecl Menu_Enter_ESI_EDI_DLmode(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    g_dwMenu_CurrentMenuDefPtr = c.esi;
    g_dwMenu_WindowStackEntryPtr = c.edi;
    g_bMenu_EnterLeaveMode = static_cast<uint8_t>(c.edx);

    const int screen = gp4::stdcall_<0x004fd4a0, int>(g_dwMenu_CurrentMenuDefPtr);
    if (screen != 0) {
        gp4::stdcall_<0x004fff80, int>(screen);
    }

    SetFlags(c, gp4::flags::sub8(g_bMenu_EnterLeaveMode, 0));
    if (g_bMenu_EnterLeaveMode == 0) {
        gp4::call_regs(0x0053ca9a, c);
        c.esi = g_dwMenu_CurrentMenuDefPtr;
        gp4::call_regs(0x0053e632, c);
        gp4::call_regs(0x0053cb67, c);
        SetFlags(c, gp4::flags::sub8(g_bMenu_ResetInputStateOnNextEnter, 0xff));
        if (g_bMenu_ResetInputStateOnNextEnter != 0xff) {
            gp4::call_regs(0x0053ddbb, c);
        }
        g_bMenu_ResetInputStateOnNextEnter = 0;
        g_nMenu_InputLockItemNo = 0;
        g_bMenu_InputLockedToItem = 0;
        g_bMenu_NavKeysEnabled = 0xff;
    } else {
        const uint8_t* source = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(g_dwMenu_WindowStackEntryPtr + 8));
        uint8_t* target = g_dwMenuPrsrv_CurSnapshotPtr;
        c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(source));
        for (int i = 0; i < 0x12; i++) {
            target[i] = source[i];
        }
        c.esi += 0x12;
        c.edi = 0x0082fd38 + 0x12;
        c.ecx = 0;
        c.eax = (c.eax & 0xffffff00u) | DAT_0082fd48;
        gp4::call_regs(0x0053ee02, c);
        c.esi = g_dwMenu_CurrentMenuDefPtr;
        gp4::call_regs(0x0053ca9a, c);
        c.esi = g_dwMenu_CurrentMenuDefPtr;
        gp4::call_regs(0x0053e632, c);
        SetFlags(c, gp4::flags::sub8(g_bMenu_EnterLeaveMode, 2));
        if (g_bMenu_EnterLeaveMode == 2) {
            g_bMenu_FocusedItemNo = 0xff;
        }
    }

    gp4::call_regs(0x0054eb99, c);
    g_nMenuMouse_CapturedItemNo = 0;
    g_bMenu_ExitItemReleased = 0;
    c.esi = g_dwMenu_CurrentMenuDefPtr;
    const uint8_t* def = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(c.esi));
    uint8_t value = (def[0x11] & 0x10) != 0 ? 0xff : 0;
    c.eax = (c.eax & 0xffffff00u) | value;
    g_bMenu_RunHeaderHookOnce = value;
    SetFlags(c, gp4::flags::logic8(def[0x11] & 8));
    value = (def[0x11] & 8) != 0 ? 0xff : 0;
    c.eax = (c.eax & 0xffffff00u) | value;
    g_bMenu_RunDrawHookOnce = value;
    DAT_0082fd78 = 0xff;
    gp4::call_regs(0x0053cb41, c);

    SetFlags(c, gp4::flags::sub8(g_bMenu_EnterLeaveMode, 1));
    if (g_bMenu_EnterLeaveMode != 1) {
        gp4::call_regs(0x0053cd0f, c);
        gp4::call_regs(0x00549d81, c);
    }
    *r = c;
}
GP4_IMPL(0x0053c8fa, Menu_Enter_ESI_EDI_DLmode, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32{0,1,2,0x101,0x102,0x100}, esi:u32{=0x84300a}, edi:ptr[0x40]:{0*0x40:u8, 0x15:u8{=0,1}}, ebp:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=keys_0052848b+frames_008174f8+mode_007aafd3+flag_007ab020+cell_0053ae38+drv22_0052d402+anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+surfcopy_00549d55+frame_0082fd70+list_00549db9+pool_00549db9; gfields={0x0084300a:u32{=0x843040}, 0x00843017:u8{=0,1}, 0x00843019:u8{=0,1}, 0x0084301b:u8{=0,8,0x10,0x18}, 0x00843026:u32{=0}, 0x0084302a:u32{=0x54e232}, 0x00843032:u16{=0}, 0x00843040:u32{=0}, 0x0084304c:u8{=1}, 0x0084304d:u8{=0,1,2}, 0x0084304e:u32{=0x81e4f8}, 0x00843056:u32{=0x54e232}, 0x0084305a:u32{=0x54e232}, 0x0084305e:u8{=0x40,0x41,0xc0}, 0x0084305f:u8{=0,1,0x40,0x80}, 0x006698e8:u32{=0,0x84300a,0x84300a}, 0x006698ec:u32{=0x104,0x102,0x103,0xbe}, 0x006698f0:u32{=0,0x667108}, 0x00aa2d40:u32{=0,0x84300a}, 0x00abc08c:u32{=0}, 0x0082fd30:u8{=0,0xff}, 0x0082fd3c:ptr[0x400]:bytes, 0x0082fd52:u32{=1}, 0x0082fd56:u32{=0}, 0x0082fd5e:u8{=0,1}, 0x00aa2d38:u32{=0,0x667108}}; maxinsn=20000000; wall=3600; cases=60")

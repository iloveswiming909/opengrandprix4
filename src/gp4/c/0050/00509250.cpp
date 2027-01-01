#include <gp4/gp4.h>

typedef int (__stdcall* DefWindowProcA_t)(uint32_t window, uint32_t message, uint32_t wParam, uint32_t lParam);
typedef uint32_t (__stdcall* BeginPaint_t)(uint32_t window, void* paint);
typedef int (__stdcall* EndPaint_t)(uint32_t window, const void* paint);
typedef void (__stdcall* PostQuitMessage_t)(int exitCode);
typedef int (__stdcall* ReplyMessage_t)(int result);
typedef uint32_t (__stdcall* SetCursor_t)(uint32_t cursor);
typedef void (__stdcall* OutputDebugStringA_t)(const char* text);

#define g_bWin_WndProcBypass_NeverSet GP4_GLOBAL(uint8_t, 0x00b1c8db)
#define g_dwWin_IsActive GP4_GLOBAL(uint32_t, 0x00b1c8c8)
#define g_dwWin_IsMinimized_NoReader GP4_GLOBAL(uint32_t, 0x00b1c8cc)
#define g_dwWin_InGame3D_NoReader GP4_GLOBAL(uint32_t, 0x00b1c8d4)
#define DAT_00b1c7f0 GP4_GLOBAL(uint32_t, 0x00b1c7f0)
#define DAT_00b2cefc GP4_GLOBAL(uint32_t, 0x00b2cefc)
#define DAT_00b1bfb8 GP4_GLOBAL(uint32_t, 0x00b1bfb8)
#define DAT_00b1bfbc GP4_GLOBAL(uint32_t, 0x00b1bfbc)
#define DAT_00b1bfc0 GP4_GLOBAL(uint32_t, 0x00b1bfc0)
#define DAT_00b1bfc4 GP4_GLOBAL(uint32_t, 0x00b1bfc4)
#define DAT_00a4b320 GP4_GLOBAL(uint32_t, 0x00a4b320)
#define DAT_00a64c10 GP4_GLOBAL(uint32_t, 0x00a64c10)
#define DAT_0064ad04 GP4_GLOBAL(uint32_t, 0x0064ad04)
#define g_dwGP2001Menu_IsActive GP4_GLOBAL(uint32_t, 0x00abc07c)
#define g_dwD3D_Windowed GP4_GLOBAL(uint32_t, 0x00a6fe68)
#define g_nMouse_PosX GP4_GLOBAL(uint32_t, 0x007a9460)
#define g_nMouse_PosY GP4_GLOBAL(uint32_t, 0x007a9464)
#define g_bMouse_MovedFlag_NoReader GP4_GLOBAL(uint8_t, 0x007a9468)
#define g_bMouse_ButtonState GP4_GLOBAL(uint8_t, 0x007a9469)
#define g_nGfx_CurrentResolutionMode GP4_GLOBAL(int32_t, 0x007ad87c)
#define g_bMenu_FullRedrawAfterPaint GP4_GLOBAL(uint8_t, 0x0081e4fc)
#define g_abKeyDownBitmap GP4_ARRAY(uint8_t, 0x008245a0)
#define g_abScreenFade_Palette GP4_ARRAY(uint8_t, 0x007a9480)

static __forceinline void DebugPrint(const char* text)
{
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text);
}

// The GP2001 menu gets a copy of the message (MSG-like: window, message, wParam, lParam).
static __forceinline void ForwardToMenu(uint32_t eax)
{
    gp4::Regs r = {};
    r.eax = eax;
    gp4::call_regs_cdecl(0x005b4d00, r, {static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&DAT_00b1bfb8))});
}

static __forceinline void StoreMousePosition(uint32_t lParam)
{
    g_nMouse_PosY = lParam >> 16;
    g_nMouse_PosX = lParam & 0xffff;
}

// FUNCTION: GP4 0x00509250
int __stdcall WndProc_GP4MainWindow(uint32_t window, uint32_t message, uint32_t wParam, uint32_t lParam)
{
    uint8_t paint[0x40];

    if (g_bWin_WndProcBypass_NeverSet)
        return GP4_IAT(DefWindowProcA_t, 0x005f0324)(window, message, wParam, lParam);

    switch (message) {
    case 0x0f: // WM_PAINT
        GP4_IAT(BeginPaint_t, 0x005f0328)(window, paint);
        GP4_IAT(EndPaint_t, 0x005f032c)(window, paint);
        g_bMenu_FullRedrawAfterPaint = 0xff;
        return 0;
    case 0x01:
    case 0x10:
    case 0x113:
        return 0;
    case 0x02: // WM_DESTROY
        GP4_IAT(PostQuitMessage_t, 0x005f0330)(0);
        break;
    case 0x06: // WM_ACTIVATE
        g_dwWin_IsActive = wParam & 0xffff;
        g_dwWin_IsMinimized_NoReader = wParam >> 16;
        if (wParam & 0xffff) {
            if (wParam >> 16) {
                DebugPrint(GP4_ARRAY(const char, 0x0066d680));
            } else {
                DebugPrint(GP4_ARRAY(const char, 0x0066d658));
                gp4::stdcall_<0x005cad90, void>(0, 0x100, static_cast<int>(reinterpret_cast<uintptr_t>(g_abScreenFade_Palette)));
                gp4::Regs r = {};
                gp4::call_regs(0x00537453, r);
            }
        } else if (wParam >> 16) {
            DebugPrint(GP4_ARRAY(const char, 0x0066d634));
        } else {
            DebugPrint(GP4_ARRAY(const char, 0x0066d60c));
        }
        break;
    case 0x11:
        DebugPrint(GP4_ARRAY(const char, 0x0066d5f8));
        break;
    case 0x16:
        DebugPrint(GP4_ARRAY(const char, 0x0066d5e8));
        break;
    case 0x20: // WM_SETCURSOR
        GP4_IAT(SetCursor_t, 0x005f0354)(0);
        return 1;
    case 0x41: // WM_COMPACTING
        DebugPrint(GP4_ARRAY(const char, 0x0066d5c8));
        break;
    case 0xa0: // WM_NCMOUSEMOVE
        if (DAT_00b2cefc == 0) {
            DebugPrint(GP4_ARRAY(const char, 0x0066d5d8));
            gp4::cdecl_<0x0050a1a0, uint8_t>();
        }
        break;
    case 0x102: { // WM_CHAR
        const uint32_t menu = g_dwGP2001Menu_IsActive;
        if (menu) {
            DAT_00b1bfb8 = window;
            DAT_00b1bfbc = message;
            DAT_00b1bfc4 = lParam;
            DAT_00b1bfc0 = wParam;
            ForwardToMenu(menu);
        }
        gp4::stdcall_<0x0052d777, void>(static_cast<int>(
            ((static_cast<int32_t>(lParam) >> 16) & 0x2100) | (wParam & 0xff) | 0x200));
        return 0;
    }
    case 0x100: // WM_KEYDOWN (the original leaves WM_SYSKEYDOWN and WM_SYSKEYUP to Windows)
        if (g_dwGP2001Menu_IsActive) {
            DAT_00b1bfb8 = window;
            DAT_00b1bfbc = message;
            DAT_00b1bfc4 = lParam;
            DAT_00b1bfc0 = wParam;
            ForwardToMenu(window);
        }
        g_abKeyDownBitmap[(wParam & 0xff) >> 3] |= static_cast<uint8_t>(1 << (wParam & 7));
        gp4::stdcall_<0x0052d777, void>(static_cast<int>(
            ((static_cast<int32_t>(lParam) >> 16) & 0x2100) | (wParam & 0xff) | 0x400));
        return 0;
    case 0x101: // WM_KEYUP
        if (g_dwGP2001Menu_IsActive) {
            DAT_00b1bfb8 = window;
            DAT_00b1bfbc = message;
            DAT_00b1bfc4 = lParam;
            DAT_00b1bfc0 = wParam;
            ForwardToMenu(wParam);
        }
        g_abKeyDownBitmap[(wParam & 0xff) >> 3] &= static_cast<uint8_t>(~(1 << (wParam & 7)));
        gp4::stdcall_<0x0052d777, void>(static_cast<int>(
            ((static_cast<int32_t>(lParam) >> 16) & 0x2100) | (wParam & 0xff) | 0x600));
        return 0;
    case 0x112: // WM_SYSCOMMAND
        switch (wParam & 0xfff0) {
        case 0xf000:
            DebugPrint(GP4_ARRAY(const char, 0x0066d5bc));
            return 0;
        case 0xf010:
            DebugPrint(GP4_ARRAY(const char, 0x0066d5b0));
            if (g_dwD3D_Windowed == 0)
                return 0;
            break;
        case 0xf020:
            DebugPrint(GP4_ARRAY(const char, 0x0066d594));
            {
                gp4::Regs r = {};
                gp4::call_regs(0x0053744b, r);
                gp4::Regs s = {};
                gp4::call_regs(0x005ae990, s);
            }
            break;
        case 0xf040:
            DebugPrint(GP4_ARRAY(const char, 0x0066d584));
            break;
        case 0xf050:
            DebugPrint(GP4_ARRAY(const char, 0x0066d574));
            break;
        case 0xf070:
            DebugPrint(GP4_ARRAY(const char, 0x0066d568));
            break;
        case 0xf090:
            DebugPrint(GP4_ARRAY(const char, 0x0066d518));
            break;
        case 0xf120:
            DebugPrint(GP4_ARRAY(const char, 0x0066d54c));
            {
                gp4::Regs r = {};
                gp4::call_regs(0x005ae990, r);
                gp4::Regs s = {};
                gp4::call_regs(0x00537453, s);
            }
            break;
        case 0xf130:
            DebugPrint(GP4_ARRAY(const char, 0x0066d508));
            {
                gp4::Regs r = {};
                gp4::call_regs(0x0053744b, r);
            }
            break;
        case 0xf140:
            DebugPrint(GP4_ARRAY(const char, 0x0066d53c));
            if (g_dwWin_IsActive != 0)
                return 0;
            break;
        case 0xf170:
            DebugPrint(GP4_ARRAY(const char, 0x0066d528));
            break;
        default:
            DebugPrint(GP4_ARRAY(const char, 0x0066d4ec));
            break;
        }
        break;
    case 0x200: // WM_MOUSEMOVE
        g_bMouse_MovedFlag_NoReader = 1;
        StoreMousePosition(lParam);
        return 0;
    case 0x201:
        g_bMouse_ButtonState = 1;
        StoreMousePosition(lParam);
        return 0;
    case 0x204:
        g_bMouse_ButtonState = 2;
        StoreMousePosition(lParam);
        return 0;
    case 0x202:
    case 0x205:
        g_bMouse_ButtonState = 0;
        StoreMousePosition(lParam);
        return 0;
    case 0x218:
        DebugPrint(GP4_ARRAY(const char, 0x0066d490));
        break;
    case 0x30f:
        DebugPrint(GP4_ARRAY(const char, 0x0066d4a4));
        break;
    case 0x311:
        if (wParam == DAT_00b1c7f0)
            DebugPrint(GP4_ARRAY(const char, 0x0066d4c4));
        else
            DebugPrint(GP4_ARRAY(const char, 0x0066d4dc));
        break;
    case 0x401:
        g_dwWin_InGame3D_NoReader = 0;
        gp4::cdecl_<0x00497d10, int>();
        DAT_00a4b320 = 0;
        DAT_00a64c10 = 0;
        DAT_0064ad04 = 1;
        GP4_IAT(ReplyMessage_t, 0x005f0334)(0);
        break;
    case 0x402:
        g_dwWin_InGame3D_NoReader = 1;
        gp4::cdecl_<0x00504a50, int>(g_nGfx_CurrentResolutionMode);
        GP4_IAT(ReplyMessage_t, 0x005f0334)(0);
        break;
    case 0x408:
        if (gp4::cdecl_<0x00505d50, int>()) {
            gp4::cdecl_<0x0051d1cf, void>();
            gp4::cdecl_<0x00505da0, int>();
        }
        GP4_IAT(ReplyMessage_t, 0x005f0334)(0);
        break;
    case 0x404:
    case 0x407:
    case 0x409:
        GP4_IAT(ReplyMessage_t, 0x005f0334)(0);
        break;
    case 0x40a:
        gp4::cdecl_<0x0046aed0, int>(gp4::cdecl_<0x00506d30, int>() & 0xff);
        break;
    }
    return GP4_IAT(DefWindowProcA_t, 0x005f0324)(window, message, wParam, lParam);
}
GP4_IMPL(0x00509250, WndProc_GP4MainWindow, "stdcall(i32, u32{=0x01,0x02,0x03,0x06,0x0f,0x10,0x11,0x16,0x20,0x21,0x41,0xa0,0x100,0x101,0x102,0x103,0x104,0x105,0x106,0x111,0x112,0x112,0x112,0x112,0x112,0x112,0x113,0x200,0x201,0x202,0x203,0x204,0x205,0x218,0x30f,0x311,0x401,0x402,0x403,0x406,0x404,0x407,0x408,0x409,0x40a,0x40b}, u32{0x0,0x1,0x10000,0x10001,0xf000,0xf012,0xf020,0xf030,0xf040,0xf050,0xf060,0xf070,0xf080,0xf090,0xf100,0xf120,0xf130,0xf140,0xf150,0xf170,0xf180}, u32) -> i32; gfields={0x00b1c8db:u8{=0,0,0,0,0,1}, 0x00abc07c:u32{=0,1}, 0x00b2cefc:u32{=0,1}, 0x00a6fe68:u32{=0,1}, 0x00b1c8c8:u32{=0,1}, 0x00b1c7f0:u32{=0x10001,0xf000}}; model=0x5cad90+0x537453+0x53744b+0x5ae990+0x50a1a0+0x5b4d00+0x52d777+0x497d10+0x504a50+0x505d50+0x51d1cf+0x505da0+0x506d30+0x46aed0")

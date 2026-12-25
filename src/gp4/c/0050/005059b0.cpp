#include <gp4/gp4.h>

typedef int(__stdcall* MessageBoxA_t)(void* window, const char* text, const char* caption, unsigned type);

#define g_appTitle GP4_GLOBAL(const char*, 0x00ae6618)
#define g_appWindow GP4_GLOBAL(uint32_t, 0x00b1c7f0)

static void CopyText(char* dest, const char* src) {
    int i = 0;
    char c;
    do {
        c = src[i];
        dest[i] = c;
        ++i;
    } while (c != '\0');
}

static void AppendText(char* dest, const char* src) {
    while (*dest != '\0') {
        ++dest;
    }
    CopyText(dest, src);
}

// Shows the message box for a Direct3D framework error code. type 1 is fatal (adds the exit note and
// asks the window to close), type 2 adds the switch-to-reference-rasterizer note. Returns the code.
// (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x005059b0
int __cdecl D3D_DisplayErrorMsg(int hr, int type) {
    char text[512];
    switch (hr) {
    case (int)0x82000001:
        CopyText(text, GP4_ARRAY(const char, 0x0066c7e8));
        break;
    case (int)0x82000002:
    default:
        CopyText(text, GP4_ARRAY(const char, 0x0066c5d8));
        break;
    case (int)0x82000003:
        CopyText(text, GP4_ARRAY(const char, 0x0066c7a4));
        break;
    case (int)0x82000004:
        CopyText(text, GP4_ARRAY(const char, 0x0066c6f8));
        break;
    case (int)0x82000005:
        CopyText(text, GP4_ARRAY(const char, 0x0066c628));
        break;
    case (int)0x82000006:
        CopyText(text, GP4_ARRAY(const char, 0x0066c530));
        break;
    case (int)0x82000007:
        CopyText(text, GP4_ARRAY(const char, 0x0066c58c));
        break;
    case (int)0x82000008:
        CopyText(text, GP4_ARRAY(const char, 0x0066c5ac));
        break;
    case (int)0x8007000e:
        CopyText(text, GP4_ARRAY(const char, 0x0066c7d4));
        break;
    }
    if (type == 1) {
        AppendText(text, GP4_ARRAY(const char, 0x0066c50c));
        GP4_IAT(MessageBoxA_t, 0x005f02e4)(0, text, g_appTitle, 0x10);
        if (g_appWindow != 0) {
            gp4::stdcall_<0x0046ae90, int>(g_appWindow, 0x10u, 0u, 0u);
        }
    } else {
        if (type == 2) {
            AppendText(text, GP4_ARRAY(const char, 0x0066c488));
        }
        GP4_IAT(MessageBoxA_t, 0x005f02e4)(0, text, g_appTitle, 0x30);
    }
    return hr;
}
GP4_IMPL(0x005059b0, D3D_DisplayErrorMsg, "cdecl(u32{=0x82000001,0x82000002,0x82000003,0x82000004,0x82000005,0x82000006,0x82000007,0x82000008,0x8007000e,0,0x82000009}, u32{=0,1,2,3}) -> i32; gfields={0x00ae6618:u32{=0x0066c7d4,0x0066c58c}, 0x00b1c7f0:u32{=0,0x1234}}")

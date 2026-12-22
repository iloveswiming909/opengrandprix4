#include <gp4/gp4.h>

// GP4's text table: string pointers indexed by text id.
#define g_apText_PtrByTextId GP4_ARRAY(const char*, 0x00835846)
#define DAT_00aa3568 GP4_GLOBAL(uint32_t, 0x00aa3568)
#define g_bMenuBridge_PopupOpen GP4_GLOBAL(uint8_t, 0x00aa3570)
#define g_dwGP2001Menu_IsActive GP4_GLOBAL(uint32_t, 0x00abc07c)

#pragma pack(push, 1)
struct Unknown_004fdec0 {
    int32_t Text00;
    int32_t Text04;
    int32_t Text08;
    int32_t Text0c;
    int32_t Text10;
};
#pragma pack(pop)

// Copies src into the caller's buffer, dropping control characters other than '\n', at most
// `remaining` source characters; when the source did not fit, the last buffer byte is dropped.
static void CopyMessageText(char*& out, int32_t& remaining, const char* src) {
    if (*src == '\0') {
        return;
    }
    for (;;) {
        if (remaining == 0) {
            --out;
            break;
        }
        const signed char c = *src;
        if (c < 0 || c >= 0x20 || c == '\n') {
            *out++ = c;
        }
        ++src;
        --remaining;
        if (*src == '\0') {
            if (remaining == 0) {
                --out;
            }
            break;
        }
    }
}

// Calls the menu text routine 0x005b4b50 with eax as the original call site leaves it.
static void CallMenuText(uint32_t eax, uint32_t id, const char* text) {
    gp4::Regs regs = {};
    regs.eax = eax;
    const uint32_t args[2] = {id, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(text))};
    gp4::call_regs_cdecl<2>(0x005b4b50, regs, args);
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004fdec0
void __stdcall MenuBridge_ShowMessageBox(Unknown_004fdec0* message) {
    char text[0x200];
    char* out = text;
    int32_t remaining = 0x200;

    DAT_00aa3568 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(message));

    CopyMessageText(out, remaining, g_apText_PtrByTextId[message->Text0c]);

    const uint32_t active = g_dwGP2001Menu_IsActive;
    if (active == 0) {
        return;
    }

    CallMenuText(active, 0x18b, text);

    out = text;
    remaining = 0x200;
    CopyMessageText(out, remaining, g_apText_PtrByTextId[message->Text10]);
    CallMenuText(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(text)), 0x18c, text);

    if (message->Text00 != -1) {
        CallMenuText(static_cast<uint32_t>(message->Text00), 0x188,
                     g_apText_PtrByTextId[message->Text00]);
        int32_t code;
        if (message->Text04 == -1) {
            code = 0x104;
        } else {
            CallMenuText(static_cast<uint32_t>(message->Text04), 0x189,
                         g_apText_PtrByTextId[message->Text04]);
            if (message->Text08 == -1) {
                code = 0x102;
            } else {
                CallMenuText(static_cast<uint32_t>(message->Text08), 0x18a,
                             g_apText_PtrByTextId[message->Text08]);
                code = 0x103;
            }
        }
        gp4::cdecl_<0x005b4a90, void>(code);
    }
    g_bMenuBridge_PopupOpen = 1;
}
GP4_IMPL(0x004fdec0, MenuBridge_ShowMessageBox,
         "stdcall(ptr[0x14]:{0:i32{=0xffffffff,0,1,2}, 4:i32{=0xffffffff,0,1,2}, "
         "8:i32{=0xffffffff,0,1,2}, 0xc:u32{=0,1,2}, 0x10:u32{=0,1,2}}) -> void; "
         "gfields={0x00835846*3/4:ptr[0x300]:u8[0x20..0x7e], 0x0083584a:ptr[0x10]:{0:u8{=0}}, "
         "0x0083584e:ptr[0x10]:{0:u8{=0x81}, 1:u8{=0x09}, 2:u8{=0x0a}, 3:u8{=0x41}, 4:u8{=0}}, "
         "0x00abc07c:u32{=0,1}}")

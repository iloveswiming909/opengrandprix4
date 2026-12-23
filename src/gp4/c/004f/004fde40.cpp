#include <gp4/gp4.h>

#pragma pack(push, 1)
struct PopupItem {
    uint8_t Unknown00[8];
    int32_t TextId;
};
#pragma pack(pop)

#define g_apText_PtrByTextId GP4_ARRAY(const char*, 0x00835846)
#define g_bMenuBridge_PopupOpen GP4_GLOBAL(uint8_t, 0x00aa3570)
#define g_dwGP2001Menu_IsActive GP4_GLOBAL(int32_t, 0x00abc07c)

// Copies the item's text, keeping only printable characters, high-bit characters and newlines
// (at most 512 characters read), and shows it in the legacy popup when the GP2001 menu is active.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004fde40
void __stdcall MenuBridge_ShowTextPopup(PopupItem* item) {
    char buffer[0x200];
    char* out = buffer;
    int32_t left = 0x200;
    for (const signed char* p = reinterpret_cast<const signed char*>(g_apText_PtrByTextId[item->TextId]); *p != 0; ++p, --left) {
        if (left == 0) {
            break;
        }
        const signed char c = *p;
        if (c < 0 || c >= 0x20 || c == 0xa) {
            *out++ = c;
        }
    }
    if (left == 0) {
        --out;
    }
    *out = 0;
    if (g_dwGP2001Menu_IsActive != 0) {
        gp4::cdecl_<0x005b4b50, int>(0x204, buffer);
        gp4::cdecl_<0x005b4a90, void>(0x138);
        g_bMenuBridge_PopupOpen = 1;
    }
}
GP4_IMPL(0x004fde40, MenuBridge_ShowTextPopup, "stdcall(ptr[0x100]:{8:u32{=0,1}}) -> void; gfields={0x00835846:ptr[0x240]:{0:u8{0,0x41,0x42,0x0a,0x0d,0x1f,0x20,0x80,0xff}}, 0x0083584a:ptr[0x240]:{0*0x220/1:u8{0x41,0x0a,0x0d,0x1f,0x20,0x80,0xff}}, 0x00abc07c:u32{=0,1}}")

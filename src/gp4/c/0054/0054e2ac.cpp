#include <gp4/gp4.h>

// Builds the language choice of the menu setup window: scans and sorts the language names, finds
// "english" in the list and makes it the current and selected index, stores the last index in the
// menu item reached through ten links from the menu definition and fills the GUI list
// (after gp4-decomp's note, deoka31). The registers are those the pushal/popal around the list fill
// restores.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054e2ac
void __cdecl LangMenu_InitLanguageChoice(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x0054e33d, c);
    gp4::call_regs(0x0054e456, c);
    c.ebx = 0x00838b8d;
    gp4::call_regs(0x0054e4c2, c);
    gp4::call_regs(0x0054e426, c);
    gp4::call_regs(0x0054e491, c);

    c.ebx = 0x00838b99;
    const uint32_t* names = GP4_ARRAY(const uint32_t, 0x00838b99);
    uint32_t left = GP4_GLOBAL(uint32_t, 0x00838b91);
    while (left != 0) {
        const uint8_t* name = reinterpret_cast<const uint8_t*>(*names++);
        c.ebx += 4;
        const uint8_t* english = GP4_ARRAY(const uint8_t, 0x008339b4);
        uint8_t ch;
        bool found = false;
        do {
            ch = *name;
            if (ch != *english) {
                break;
            }
            ++name;
            ++english;
            found = ch == 0;
        } while (ch != 0);
        c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(name));
        if (found) {
            break;
        }
        --left;
    }
    if (left == 0) {
        left = GP4_GLOBAL(uint32_t, 0x00838b91);
    }
    const uint32_t index = GP4_GLOBAL(uint32_t, 0x00838b91) - left;
    GP4_GLOBAL(uint32_t, 0x0082ff07) = index;
    GP4_GLOBAL(uint32_t, 0x0082ff0b) = index;
    gp4::call_regs(0x0054e456, c);

    uint32_t item = 0x00844f7f;
    for (int step = 10; step != 0; --step) {
        item = *reinterpret_cast<const uint32_t*>(item);
    }
    uint32_t last = GP4_GLOBAL(uint32_t, 0x00838b91);
    if (last != 0) {
        --last;
    }
    GP4_FIELD(uint32_t, item, 0x2a) = last;
    gp4::stdcall_<0x004fd140, void>(0x00838b8d, GP4_GLOBAL(uint32_t, 0x0082ff07));
    r->eax = last;
    r->ebx = c.ebx;
    r->ecx = 0;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = item;
}
GP4_IMPL(0x0054e2ac, LangMenu_InitLanguageChoice, "regs() -> (eax, ebx, ecx, edx, esi, edi); gfields={0x00833d49:u8{=0x31}, 0x00833e49:u8{=0x31}, 0x008339b4:u8{=0x31,0x31,0x32}, 0x008339b5:u8{=0x31,0x31,0,0x32}, 0x008339b6:u8{=0}, 0x00838a45:u8{=0x31}, 0x00838a46:u8{=0x31}, 0x00838a47:u8{=0x2e}, 0x00838a48:u8{=0}}")

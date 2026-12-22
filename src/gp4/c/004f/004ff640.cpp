#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004ff640 {
    uint8_t Unknown00[2];
    uint8_t UseChar02;
    uint8_t Char03;
    const uint16_t* Text04;
    uint32_t Index08;
};
#pragma pack(pop)

#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)

// Calls 0x005b4620 (regs: eax in, eax out) with the four cdecl arguments; returns the eax it leaves.
static __declspec(noinline) uint32_t callPut(uint32_t eax, uint32_t a0, uint32_t a1, uint32_t slot, uint32_t text) {
    gp4::Regs out{};
    out.eax = eax;
    const uint32_t args[4] = {a0, a1, slot, text};
    gp4::call_regs_cdecl(0x005b4620, out, args);
    return out.eax;
}

static __declspec(noinline) void callColour(uint32_t a0, uint32_t a1) {
    gp4::Regs d{};
    const uint32_t args[3] = {a0, a1, 0xff00ffffu};
    gp4::call_regs_cdecl(0x005b4e30, d, args);
}

static __declspec(noinline) void callCopy() {
    gp4::Regs e{};
    gp4::call_regs(0x0052dd8e, e);
}

// Draws one text item: sets the colour (when there is no text pointer) and puts the item's name string and its text/char through 0x005b4620.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwBridgeVar_878, g_dwBridgeVar_87C.
// FUNCTION: GP4 0x004ff640
void __stdcall Console_DrawTextItem(Unknown_004ff640* item, uint32_t p1, uint32_t p2) {
    uint8_t buf[0xfc];
    if (item->Text04 == 0) {
        callColour(p1, p2);
        uint32_t r = callPut(item->Index08, p1, p2, 0, GP4_ARRAY(uint32_t, 0x00835846)[item->Index08]);
        buf[0] = 0;
        callPut(r, p1, p2, 1, (uint32_t)(uintptr_t)buf);
        return;
    }
    uint32_t r = callPut(item->Index08, p1, p2, 0, GP4_ARRAY(uint32_t, 0x00835846)[item->Index08]);
    if (item->UseChar02 == 0) {
        if (*item->Text04 == 0) {
            return;
        }
        g_dwBridgeVar_878 = *item->Text04;
        g_dwBridgeVar_87C = (uint32_t)(uintptr_t)buf;
        callCopy();
        callPut(*item->Text04, p1, p2, 1, (uint32_t)(uintptr_t)buf);
    } else {
        buf[0] = item->Char03;
        buf[1] = 0;
        callPut((r & 0xffffff00u) | item->UseChar02, p1, p2, 1, (uint32_t)(uintptr_t)buf);
    }
}
GP4_IMPL(0x004ff640, Console_DrawTextItem, "stdcall(ptr[0x10]:{2:u8{=0,1}, 3:u8{=0x41,0x42}, 4:nptr[0x10]:u16{=0,1,2}, 8:u32[0..3]}, i32[0..3], i32) -> void; gfields={0x00b2dd0c:nptr[0x100]:bytes, 0x00b3d52c*16/4:ptr[0x40]:{0:ptr[0x50]:{0x20:u32{=0x005a8350}}, 0x30:i32{=0,1}}}")

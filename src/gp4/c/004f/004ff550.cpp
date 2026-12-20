#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Menu_004ff550 {
    uint8_t Unknown00[4];
    uint32_t Count04;  // item count - 1 in the high 28 bits
};
#pragma pack(pop)

static __declspec(noinline) void setFont(uint32_t eax) {
    gp4::Regs c{};
    c.eax = eax;
    const uint32_t args[1] = {0x8bf};
    gp4::call_regs_cdecl(0x005b4650, c, args);
}

// Direct-call wrapper (compiles to a tail jump) so the loop does not keep the callee address in a register.
static __declspec(noinline) void __stdcall drawItem(uint8_t* item, uint32_t font, uint32_t index) {
    gp4::stdcall_<0x004ff640, void>(item, font, index);
}

// Draws the items (0xc bytes each) of a menu column with 0x004ff640; the item count is (Count04 >> 4) + 1.
// FUNCTION: GP4 0x004ff550
void __stdcall FUN_004ff550(Menu_004ff550* menu, uint8_t* items) {
    const uint32_t count = (menu->Count04 >> 4) + 1;
    setFont((uint32_t)(uintptr_t)menu);
    uint32_t i = 0;
    if (count != 0) {
        do {
            drawItem(items + i * 0xc, 0x8bf, i);
            i++;
        } while (i < count);
    }
}
GP4_IMPL(0x004ff550, FUN_004ff550, "stdcall(ptr[0x10]:{4:u32[0..0x2f]}, ptr[0x40]:{0x2:u8{=0,1}, 0x3:u8{=0x41,0x42}, 0x4:nptr[0x10]:u16{=0,1,2}, 0x8:u32[0..3], 0xe:u8{=0,1}, 0xf:u8{=0x41,0x42}, 0x10:nptr[0x10]:u16{=0,1,2}, 0x14:u32[0..3], 0x1a:u8{=0,1}, 0x1b:u8{=0x41,0x42}, 0x1c:nptr[0x10]:u16{=0,1,2}, 0x20:u32[0..3]}) -> void")

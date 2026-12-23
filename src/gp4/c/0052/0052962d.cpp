#include <gp4/gp4.h>

// Draws a stop-lap slider (menu item esi): the slider bar and, unless flag bit 3 of +0x1f is set,
// "<value>%(<lap>/<race laps>)" built in the number text buffer. The value is a percentage of the race
// distance. All registers are restored (pushal/popal); the flags are those of the last colour call.
// (after gp4-decomp's note, deoka31)
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0052962d
void __cdecl CarSetupMain_StopLapSlider_Draw(gp4::Regs* r) {
    uint8_t* item = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->esi));
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.eax = 0u;
    gp4::call_regs(0x0054cb71, c);
    c.eax = (GP4_FIELD(uint8_t, item, 0x1f) & 0x20u) != 0u ? 0x318u : 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    gp4::call_regs(0x0053a805, c);
    if ((GP4_FIELD(uint8_t, item, 0x1f) & 8u) == 0u) {
        const uint32_t middle =
            (static_cast<uint32_t>(GP4_FIELD(uint16_t, item, 4)) + GP4_FIELD(uint16_t, item, 8)) >> 1;
        c.ebp = GP4_FIELD(uint16_t, item, 8);
        c.ebx = GP4_FIELD(uint32_t, item, 0xe);
        gp4::call_regs(0x00539944, c);
        const uint32_t itemAddress = c.esi;
        const uint32_t value = c.eax;
        c.edi = 0x00823100u;
        c.ebx &= 0xffff00ffu;
        gp4::call_regs(0x0054dad5, c);
        c.esi = 0x90u;
        gp4::call_regs(0x0054d798, c);
        c.esi = 0xc1u;
        gp4::call_regs(0x0054d798, c);
        const uint64_t product =
            static_cast<uint64_t>(value) * GP4_GLOBAL(uint16_t, 0x007ad8a2);
        const uint64_t dividend = (product & 0xffffffff00000000ull) | static_cast<uint32_t>(product + 0x32u);
        uint32_t remainder;
        c.eax = gp4::div64(dividend, 100u, &remainder);
        c.ebx = 100u;
        c.edx = GP4_GLOBAL(uint32_t, 0x007ad894);
        gp4::call_regs(0x00410901, c);
        c.ebx &= 0xffff00ffu;
        gp4::call_regs(0x0054dad5, c);
        *reinterpret_cast<char*>(static_cast<uintptr_t>(c.edi)) = '/';
        c.edi += 1u;
        c.eax = GP4_GLOBAL(uint16_t, 0x007ad8a2);
        c.edx = GP4_GLOBAL(uint32_t, 0x007ad894);
        gp4::call_regs(0x00410901, c);
        c.ebx &= 0xffff00ffu;
        gp4::call_regs(0x0054dad5, c);
        c.esi = 0xc2u;
        gp4::call_regs(0x0054d798, c);
        c.esi = GP4_FIELD(uint32_t, reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(itemAddress)), 0x12);
        gp4::call_regs(0x0054d798, c);
        c.ebx = middle;
        c.esi = 0x00823100u;
        gp4::call_regs(0x0054d707, c);
        gp4::call_regs(0x0054d211, c);
    }
    c.eax = 1u;
    gp4::call_regs(0x0054cb71, c);
    c.eax = 0x7fffu;
    gp4::call_regs(0x0054cc96, c);
    r->eflags = c.eflags;
}
GP4_IMPL(0x0052962d, CarSetupMain_StopLapSlider_Draw, "regs(esi:u32{=0x00843040}, eax:u32, ebx:u32, ecx:u32[0..14], edx:u32, ebp:u32, edi:u32) -> (cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=menu_0084300a+list_00549db9+script_0054d798+textout_0054d211; gfields={0x00843044:u16[0..600], 0x00843048:u16[0..600], 0x0084304e:ptr[8]:u8[0..3], 0x00843052:u32{=0,1,2,3,5,6,7}, 0x0084305f:u8{=0,8,0x20,1}, 0x007ad894:u32[0..16], 0x007ad8a2:u16[0..100], 0x00835a86:ptr[0x40]:u8{0x20,0x41,0}, 0x00835b4a:ptr[0x40]:u8{0x20,0x42,0}, 0x00835b4e:ptr[0x40]:u8{0x20,0x43,0}}")

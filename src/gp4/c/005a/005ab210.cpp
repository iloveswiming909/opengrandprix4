#include <gp4/gp4.h>

// Sets the byte flag at +0x3b. Enabling it (value 1 while it is clear) first asks 0x005aaf70; when that
// answers 1 the flag stays clear and 0x1777 is returned. Otherwise stores the value and returns 0.
// FUNCTION: GP4 0x005ab210
int32_t __fastcall FUN_005ab210(uint8_t* self, void* /*edx*/, uint32_t value) {
    uint8_t v = (uint8_t)value;
    if (v == 1 && self[0x3b] == 0) {
        gp4::Regs c = {};
        c.eax = 1;
        c.edx = 0;
        c.ecx = (uint32_t)self;
        gp4::call_regs(0x005aaf70, c);
        if ((uint8_t)c.eax == 1) {
            return 0x1777;
        }
    }
    self[0x3b] = v;
    return 0;
}
GP4_IMPL(0x005ab210, FUN_005ab210, "thiscall(ptr[0x60]:{0x1c:ptr[0x40]:{0*4/4:ptr[0x100]:{0x2c:u32{=0x005a82b0,0x005a8270}, 0x78:u32{=0x005a82b0,0x005a8270}, 0x80:u32{=0x005a82b0}}}, 0x3b:u8{=0,1}, 0x54:u16{=0xffff,1,2}, 0x56:u8{=0,1}}, u32{=0,1,2}) -> i32")

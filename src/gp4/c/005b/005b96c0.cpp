#include <gp4/gp4.h>

// FUNCTION: GP4 0x005b96c0
void __cdecl Fonts_EnumerateAvailable(gp4::Regs* r) {
    gp4::call_regs(0x005b9a40, *r);
}
GP4_IMPL(0x005b96c0, Fonts_EnumerateAvailable, "regs(ecx:ptr[0x10]:{8:nptr[0x90]:{0x80:ptr[8]:{0:u32{=0x47,0x41}},0x88:nptr[0x90]:{0x80:ptr[8]:{0:u32{=0x47,0x41}}}}}) -> (ecx); pop=0")

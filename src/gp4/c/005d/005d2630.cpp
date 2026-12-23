#include <gp4/gp4.h>
#include <string.h>
#include <gp4/types/Class_005fa754.h>

// Copies the string at +0x39c over the buffer at +0x3a0, restores the values at +0x3a4 and
// +0x3ac..+0x3b4 from their saved copies at +0x3a8 and +0x3b8..+0x3c0, then calls 0x005cecc0.
// FUNCTION: GP4 0x005d2630
void __fastcall FUN_005d2630(Class_005fa754* self, void* /*edx*/) {
    strcpy(GP4_FIELD(char*, self, 0x3a0), GP4_FIELD(const char*, self, 0x39c));
    GP4_FIELD(uint32_t, self, 0x3b0) = GP4_FIELD(uint32_t, self, 0x3bc);
    GP4_FIELD(uint32_t, self, 0x3b4) = GP4_FIELD(uint32_t, self, 0x3c0);
    GP4_FIELD(uint32_t, self, 0x3ac) = GP4_FIELD(uint32_t, self, 0x3b8);
    GP4_FIELD(uint32_t, self, 0x3a4) = GP4_FIELD(uint32_t, self, 0x3a8);
    gp4::thiscall_<0x005cecc0, void>(self);
}
GP4_IMPL(0x005d2630, FUN_005d2630, "thiscall(ptr[0x3c8]:{*bytes, 0:u32{=0x005fa754}, 0x39c:ptr[0x40]:u8{0,0x41,0x62}, 0x3a0:ptr[0x100]:bytes}) -> void")

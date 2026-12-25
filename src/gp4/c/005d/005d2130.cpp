#include <gp4/gp4.h>
#include <string.h>

// Constructor: base constructor 0x005ce0c0, member constructor 0x005d92b0 at +0xe0, then the two
// text buffers at +0x19c and +0x29c (pointers at +0x39c/+0x3a0) are set to "None"; returns this.
// FUNCTION: GP4 0x005d2130
int32_t __fastcall FUN_005d2130(uint8_t* self, void* /*edx*/) {
    gp4::Regs c = {};
    c.ecx = reinterpret_cast<uint32_t>(self);
    gp4::call_regs(0x005ce0c0, c);
    c.ecx = reinterpret_cast<uint32_t>(self + 0xe0);
    gp4::call_regs(0x005d92b0, c);
    *reinterpret_cast<char**>(self + 0x3a0) = reinterpret_cast<char*>(self + 0x29c);
    *reinterpret_cast<uint32_t*>(self) = 0x005fa754;
    *reinterpret_cast<char**>(self + 0x39c) = reinterpret_cast<char*>(self + 0x19c);
    strcpy(reinterpret_cast<char*>(self + 0x19c), "None");
    strcpy(*reinterpret_cast<char**>(self + 0x3a0), "None");
    *reinterpret_cast<uint32_t*>(self + 0x3a4) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0x3a8) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(self + 0x3ac) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x3b0) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x3b4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x3b8) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x3bc) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x3c0) = 0;
    return reinterpret_cast<int32_t>(self);
}
GP4_IMPL(0x005d2130, FUN_005d2130, "thiscall(ptr[0x3c4]:bytes) -> i32")

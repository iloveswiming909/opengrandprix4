#include <gp4/gp4.h>

// Calls 0x00466d70, then 0x00467aa0 (tail jump) unless the byte at +0x19c is set, in which case eax keeps
// 0x00466d70's upper bits with the flag in al.
// FUNCTION: GP4 0x00468580
int __fastcall FUN_00468580(uint8_t* self, void* /*edx*/) {
    int result = gp4::thiscall_<0x00466d70, int>(self);
    uint8_t flag = GP4_FIELD(uint8_t, self, 0x19c);
    if (flag == 0) {
        return gp4::thiscall_<0x00467aa0, int>(self);
    }
    return (int)(((uint32_t)result & 0xffffff00u) | flag);
}
GP4_IMPL(0x00468580, FUN_00468580, "thiscall(ptr[0x200]:{0x19c:u8{0,1}}) -> i32")

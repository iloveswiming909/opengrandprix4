#include <gp4/gp4.h>

// Slot setter on a UI state object (ecx = self). sel 0 copies the string (with terminator) into the
// buffer at self+0x108, stores arg3's low byte at self+0x114 and arg1/arg2 at self+0x298/0x294;
// sel 1 does the same through the buffer at self+0x120, arg3 as a dword at self+0x124 and
// arg1/arg2 at self+0x2a0/0x29c. Other sel values do nothing. Leaves eax = arg2, ecx = arg1
// (self when sel is not 0/1), edx = self.
// FUNCTION: GP4 0x005c6ea0
void __cdecl FUN_005c6ea0(gp4::Regs* r, int32_t sel, int32_t arg1, int32_t arg2, int32_t arg3, const char* s) {
    uint8_t* self = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ecx));
    r->edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    r->eax = static_cast<uint32_t>(sel);
    if (sel == 0) {
        if (s != nullptr) {
            char* dst = *reinterpret_cast<char**>(self + 0x108);
            do { *dst++ = *s; } while (*s++ != 0);
        }
        r->eax = static_cast<uint32_t>(arg2);
        *(self + 0x114) = static_cast<uint8_t>(arg3);
        r->ecx = static_cast<uint32_t>(arg1);
        *reinterpret_cast<uint32_t*>(self + 0x294) = static_cast<uint32_t>(arg2);
        *reinterpret_cast<uint32_t*>(self + 0x298) = static_cast<uint32_t>(arg1);
    } else if (sel == 1) {
        if (s != nullptr) {
            char* dst = *reinterpret_cast<char**>(self + 0x120);
            do { *dst++ = *s; } while (*s++ != 0);
        }
        r->eax = static_cast<uint32_t>(arg2);
        r->ecx = static_cast<uint32_t>(arg1);
        *reinterpret_cast<uint32_t*>(self + 0x124) = static_cast<uint32_t>(arg3);
        *reinterpret_cast<uint32_t*>(self + 0x29c) = static_cast<uint32_t>(arg2);
        *reinterpret_cast<uint32_t*>(self + 0x2a0) = static_cast<uint32_t>(arg1);
    }
}
GP4_IMPL(0x005c6ea0, FUN_005c6ea0, "regs(ecx:ptr[0x2c0]:{0x108:ptr[0x40]:bytes, 0x120:ptr[0x40]:bytes}, arg0:i32{=0,1,2}, arg1:i32, arg2:i32, arg3:i32, arg4:nptr[0x40]:{0*24/1:u8{=0,0x20,0x2e,0x41,0x42,0x5c,0x61,0x62}}) -> (eax, ecx, edx); pop=0x14")

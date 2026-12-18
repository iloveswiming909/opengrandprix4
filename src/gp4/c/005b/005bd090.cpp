#include <gp4/gp4.h>

// Constructor: runs the base constructor 0x005c7b30, constructs the member at +0xa8 (0x0050a0a0),
// clears +0xa4, +0xbc and +0xc0; returns this.
// FUNCTION: GP4 0x005bd090
int32_t __fastcall FUN_005bd090(void* self, void* /*edx*/) {
    gp4::thiscall_<0x005c7b30, int32_t>(self);
    gp4::thiscall_<0x0050a0a0, uint32_t>(reinterpret_cast<uint8_t*>(self) + 0xa8);
    uint32_t* w = reinterpret_cast<uint32_t*>(self);
    w[0xbc / 4] = 0;
    w[0xa4 / 4] = 0;
    w[0xc0 / 4] = 0;
    return reinterpret_cast<int32_t>(self);
}
GP4_IMPL(0x005bd090, FUN_005bd090, "thiscall(ptr[0x100]:bytes) -> i32; gfields={0x00b2e80c:ptr[16]:com=IDirectInput8A, 0x00ae6adc:u32{=0,0x1234}, 0x00b47728:nptr[16]:com=IDirectInputDevice8A, 0x00b2dd10:u32{=0,0x5678}}; emu=skip:win32 GetClientRect+ClientToScreen+SetCursorPos+CreateMutexA")

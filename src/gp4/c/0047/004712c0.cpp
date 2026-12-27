#include <gp4/gp4.h>

#pragma pack(push, 1)
struct GP4FileWrapper {
    uint8_t Flag00;
    uint8_t Unknown01[7];
    uint32_t File08;
    uint32_t Buffer0c;
    uint32_t Name10;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004712c0
int __fastcall GP4FileWrapper_OpenIfNeeded(GP4FileWrapper* self, void* /*edx*/) {
    if (self->File08 != 0) {
        return static_cast<int>((self->File08 & 0xffffff00u) | 1u);
    }
    const uint32_t buffer = self->Buffer0c;
    if (buffer == 0) {
        return 0;
    }
    const uint32_t name = self->Name10;
    if (name == 0) {
        return static_cast<int>(buffer & 0xffffff00u);
    }
    gp4::cdecl_<0x005dd2d6, int>(buffer, 0x180);
    const uint32_t opened = gp4::stdcall_<0x0046b070, uint32_t>(buffer);
    const uint32_t handle = gp4::cdecl_<0x005dc713, uint32_t>(opened, name);
    self->File08 = handle;
    gp4::cdecl_<0x005dca8d, int>(*reinterpret_cast<uint32_t*>(handle + 0x10), 0x4000);
    self->Flag00 = 0;
    if (handle != 0) {
        const uint32_t seekResult = gp4::cdecl_<0x005dcb47, uint32_t>(handle, 0, 0);
        return static_cast<int>((seekResult & 0xffffff00u) | 1u);
    }
    return static_cast<int>(handle & 0xffffff00u);
}
GP4_IMPL(0x004712c0, GP4FileWrapper_OpenIfNeeded, "thiscall(ptr[0x100]:{0:u8, 8:u32{=0,0x1000,0x2000,0x3000,0x4000}, 0xc:u32{=0,0x0064c2b0}, 0x10:u32{=0,0x00642dcc}}) -> i32; emu=skip:win32 SetFileAttributesA; seed=1")

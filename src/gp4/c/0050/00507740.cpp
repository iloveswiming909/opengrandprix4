#include <gp4/gp4.h>

typedef int (__stdcall* EnumSessionsFn)(void* self, void* sessionsDesc, uint32_t zero,
                                        void* callback, uint32_t context, uint32_t flags);

static bool Same16(const uint32_t* a, const uint32_t* b) {
    for (int i = 0; i < 4; ++i) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

// FUNCTION: GP4 0x00507740
int __cdecl DirectPlay_EnumSessions() {
    uint32_t* const current = GP4_ARRAY(uint32_t, 0x005f6280);
    uint32_t* const stored = GP4_ARRAY(uint32_t, 0x00b1b8c8);
    uint32_t* const table = GP4_ARRAY(uint32_t, 0x00ae6b68);
    uint32_t* const tableEnd = GP4_ARRAY(uint32_t, 0x00ae6ca0);

    GP4_GLOBAL(uint32_t, 0x00b1b3e0) = 0;

    gp4::Regs regs = {};
    const uint32_t args[1] = {0x1320};
    gp4::call_regs_cdecl<1>(0x005b4650, regs, args);

    for (uint32_t* p = table; p < tableEnd; p += 0xd) {
        p[0] = current[0];
        p[1] = current[1];
        p[2] = current[2];
        p[3] = current[3];
    }

    void* const dp = GP4_GLOBAL(void*, 0x00b1bb4c);
    void** const vtable = *reinterpret_cast<void***>(dp);
    const EnumSessionsFn enumSessions = reinterpret_cast<EnumSessionsFn>(vtable[0xd]);
    int hr;
    do {
        hr = enumSessions(dp, reinterpret_cast<void*>(0x00b1b870), 0,
                          reinterpret_cast<void*>(0x005078b0),
                          GP4_GLOBAL(uint32_t, 0x00b1c7f0), 0x11);
    } while (hr == static_cast<int>(0x8877015e));

    if (!Same16(stored, current)) {
        bool found = false;
        for (uint32_t* p = table; p < tableEnd; p += 0xd) {
            if (Same16(p, stored)) {
                found = true;
                break;
            }
        }
        if (!found) {
            stored[0] = current[0];
            stored[1] = current[1];
            stored[2] = current[2];
            stored[3] = current[3];
        }
    }

    return static_cast<int>(GP4_GLOBAL(uint32_t, 0x00b1b3e0));
}
GP4_IMPL(0x00507740, DirectPlay_EnumSessions, "cdecl() -> i32; globals=fuzz:i32; gfields={0x00b1bb4c:u32{=0x00b1c800},0x00b1c800:u32{=0x00b1c840},0x00b1c874:u32{=0x00b1c880},0x00b1c878:u32{=0},0x00b1c87c:u32{=0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15},0x00b1c880:u32{=0xb1c87ca1},0x00b1c884:u32{=0x7402a800},0x00b1c888:u32{=0x780d8b1c},0x00b1c88c:u32{=0x8500b1c8},0x00b1c890:u32{=0xc71275c9},0x00b1c894:u32{=0xb1c87805},0x00b1c898:u32{=0x00000100},0x00b1c89c:u32{=0x015eb800},0x00b1c8a0:u32{=0x18c28877},0x00b1c8a4:u32{=0x7408a800},0x00b1c8a8:u32{=0xbe575615},0x00b1c8ac:u32{=0x005f6280},0x00b1c8b0:u32{=0xb1b8c8bf},0x00b1c8b4:u32{=0x0004b900},0x00b1c8b8:u32{=0xa5f30000},0x00b1c8bc:u32{=0x05a85e5f},0x00b1c8c0:u32{=0x04a81f74},0x00b1c8c4:u32{=0x05c70a74},0x00b1c8c8:u32{=0x00b1b3e0},0x00b1c8cc:u32{=0x00000005},0x00b1c8d0:u32{=0x1024548b},0x00b1c8d4:u32{=0x006a006a},0x00b1c8d8:u32{=0xc068006a},0x00b1c8dc:u32{=0xff00b1b8},0x00b1c8e0:u32{=0xc2c033d2},0x00b1c8e4:u32{=0x00000018},0x00b1b8f0:u32{=0},0x00b1b8c4:u32{=0,1,2,3}}")

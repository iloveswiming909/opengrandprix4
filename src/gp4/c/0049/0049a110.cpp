#include <gp4/gp4.h>

// Converts (value at [DAT_00a53aa0 + 0xc] - K1) * K2 * K3 to a float and, when the flag at 0x009fa9ec
// is set, queues it for entry 0x13 of groups 0..3 through the 0x0044d310 update queue.
// FUNCTION: GP4 0x0049a110
int __cdecl FUN_0049a110() {
    const uint32_t raw = *reinterpret_cast<uint32_t*>(GP4_GLOBAL(uint32_t, 0x00a53aa0) + 0xc);
    const float v = (static_cast<float>(static_cast<int64_t>(raw)) - GP4_GLOBAL(float, 0x005f051c)) *
                    GP4_GLOBAL(float, 0x005f04e4) * GP4_GLOBAL(float, 0x005f06e4);
    if (GP4_GLOBAL(uint32_t, 0x009fa9ec) != 0) {
        const uint32_t bits = *reinterpret_cast<const uint32_t*>(&v);
        for (uint32_t g = 0; g < 4; g++) {
            gp4::Regs r = {};
            r.ecx = GP4_GLOBAL(uint32_t, 0x00a4dc28);
            const uint32_t args[3] = {g, 0x13, bits};
            gp4::call_regs_stdcall(0x0044d310, r, args);
        }
    }
    return 0;
}
GP4_IMPL(0x0049a110, FUN_0049a110, "cdecl() -> i32; globals=fuzz:i32; gfields={0x00a53aa0:ptr[0x20]:bytes, 0x00a4dc28:ptr[0x2000]:{*bytes, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}}, 0x009fa9ec:u32{=0,1}}")

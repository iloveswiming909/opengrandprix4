#include <gp4/gp4.h>

static uint32_t Call5b4b30(uint32_t eax, int32_t id, uint32_t value) {
    gp4::Regs c = {};
    c.eax = eax;
    const uint32_t args[2] = {(uint32_t)id, value};
    gp4::call_regs_cdecl(0x005b4b30, c, args);
    return c.eax;
}

// FUNCTION: GP4 0x005039a0
int32_t __stdcall FUN_005039a0(const uint8_t* data, uint32_t a, uint32_t b) {
    uint32_t r = Call5b4b30(a & 0xff, 0x22d, a & 0xff);
    r = Call5b4b30(r, 0x22e, b & 0xff);
    const uint8_t* p = data + 4;
    for (uint32_t i = 0; i < 0x3c; i += 0xc) {
        uint32_t id0 = GP4_GLOBAL(uint32_t, 0x0066a670 + i);
        uint32_t v0 = p[-1];
        r = Call5b4b30(v0, (int32_t)id0, v0);
        uint32_t id1 = GP4_GLOBAL(uint32_t, 0x0066a674 + i);
        uint32_t v1 = p[0];
        r = Call5b4b30(id1, (int32_t)id1, v1);
        uint32_t id2 = GP4_GLOBAL(uint32_t, 0x0066a678 + i);
        uint32_t v2 = p[1];
        r = Call5b4b30(r, (int32_t)id2, v2);
        p += 6;
    }
    return (int32_t)r;
}
GP4_IMPL(0x005039a0, FUN_005039a0, "stdcall(ptr[0x40]:bytes, i32, i32) -> i32")

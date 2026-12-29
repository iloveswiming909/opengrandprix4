#include <gp4/gp4.h>

#include <stdint.h>

// FUNCTION: GP4 0x004a9500
int __cdecl FUN_004a9500(void) {
    const int32_t track = GP4_GLOBAL(int32_t, 0x007ad894);
    const uint32_t* rec = GP4_ARRAY(const uint32_t, 0x0064ad68) + track * 3;
    const uint32_t base = (rec[0] * 0x100u + rec[1]) * 0x100u + rec[2];

    uint32_t idx = 0;
    uint32_t i = 0;
    do {
        uint32_t step = ((uint32_t)GP4_ARRAY(const uint8_t, 0x006e2588)[i] & 0x1fu) * 8u;
        if ((idx & 1u) == 0u) {
            step += 4u;
        }
        GP4_ARRAY(uint32_t, 0x00a64808)[idx] = base + step * 0x10101u;
        i += 4u;
        idx++;
    } while (idx != 0x16u);

    {
        uint32_t step = (GP4_GLOBAL(uint32_t, 0x006e25e4) & 0x1fu) * 8u;
        if ((idx & 1u) == 0u) step += 4u;
        GP4_ARRAY(uint32_t, 0x00a64808)[idx] = base + step * 0x10101u;
    }
    idx++;
    {
        uint32_t step = (GP4_GLOBAL(uint32_t, 0x006e25f0) & 0x1fu) * 8u;
        if ((idx & 1u) == 0u) step += 4u;
        GP4_ARRAY(uint32_t, 0x00a64808)[idx] = base + step * 0x10101u;
    }
    idx++;
    {
        uint32_t step = (GP4_GLOBAL(uint32_t, 0x006e25f4) & 0x1fu) * 8u;
        if ((idx & 1u) == 0u) step += 4u;
        GP4_ARRAY(uint32_t, 0x00a64808)[idx] = base + step * 0x10101u;
    }
    idx++;
    {
        uint32_t step = (GP4_GLOBAL(uint32_t, 0x006e25f8) & 0x1fu) * 8u;
        if ((idx & 1u) == 0u) step += 4u;
        GP4_ARRAY(uint32_t, 0x00a64808)[idx] = base + step * 0x10101u;
    }
    idx++;

    {
        const uint32_t c = GP4_GLOBAL(uint32_t, 0x006e2678) & 0xffffu;
        const uint32_t mid = (c & 0x7e0u) + (c & 0xf800u) * 8u;
        const uint32_t packed = ((c & 0x1fu) + mid * 4u) * 8u;
        GP4_ARRAY(uint32_t, 0x00a64808)[idx] = packed;
    }
    idx++;

    {
        gp4::Regs r = {};
        const uint32_t colour = (uint32_t)GP4_GLOBAL(uint16_t, 0x006e2684);
        r.eax = colour;
        const uint32_t args[3] = {idx, colour, 0u};
        gp4::call_regs_cdecl(0x004a9470u, r, args);
    }
    idx++;
    {
        gp4::Regs r = {};
        const uint32_t colour = (uint32_t)GP4_GLOBAL(uint16_t, 0x006e2688);
        r.eax = colour;
        const uint32_t args[3] = {idx, colour, 0u};
        gp4::call_regs_cdecl(0x004a9470u, r, args);
    }
    idx++;
    {
        gp4::Regs r = {};
        const uint32_t colour = (uint32_t)GP4_GLOBAL(uint16_t, 0x006e2690);
        r.eax = colour;
        const uint32_t args[3] = {idx, colour, 0u};
        gp4::call_regs_cdecl(0x004a9470u, r, args);
    }
    idx++;
    {
        gp4::Regs r = {};
        const uint32_t colour = (uint32_t)GP4_GLOBAL(uint16_t, 0x006e2694);
        r.eax = colour;
        const uint32_t args[3] = {idx, colour, 0u};
        gp4::call_regs_cdecl(0x004a9470u, r, args);
    }
    idx++;
    {
        gp4::Regs r = {};
        const uint32_t colour = (uint32_t)GP4_GLOBAL(uint16_t, 0x006e2698);
        r.eax = colour;
        const uint32_t args[3] = {idx, colour, 0u};
        gp4::call_regs_cdecl(0x004a9470u, r, args);
    }

    return gp4::cdecl_<0x004a93d0, int>();
}
GP4_IMPL(0x004a9500, FUN_004a9500, "cdecl() -> i32; globals=fuzz:i32; gfields={0x007ad894:u32[0..3], 0x0064ad68*12/4:u32, 0x006e2588*88/4:u8, 0x006e25e4:u32, 0x006e25f0:u32, 0x006e25f4:u32, 0x006e25f8:u32, 0x006e2678:u32, 0x006e2684:u16, 0x006e2688:u16, 0x006e2690:u16, 0x006e2694:u16, 0x006e2698:u16}")

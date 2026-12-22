#include <gp4/gp4.h>

#define COS_TAB GP4_ARRAY(uint16_t, 0x007c5c5c)
#define OUT_TAB GP4_ARRAY(uint8_t, 0x009beb94)
#define EXP_A GP4_GLOBAL(uint32_t, 0x009e14cc)
#define EXP_B GP4_GLOBAL(uint32_t, 0x009e14d0)

static uint16_t step4(uint16_t ax, uint16_t bp)
{
    int32_t prod = (int32_t)(int16_t)ax * (int32_t)(int16_t)bp;
    uint32_t v = (uint32_t)prod;
    return (uint16_t)((v << 2) >> 16);
}

static uint16_t power4(uint16_t base, uint32_t exp)
{
    uint16_t r = base;
    uint32_t n = exp;
    do {
        r = step4(r, base);
        --n;
    } while (n != 0);
    return r;
}

static uint16_t clamp_0_3fff(uint16_t v)
{
    if ((int16_t)v > 0x3fff) v = 0x3fff;
    if ((int16_t)v < 0) v = 0;
    return v;
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050b842
void __cdecl Light_BuildCos4Table_2048_NoReader()
{
    for (uint32_t i = 0; i < 0x800; ++i) {
        uint16_t ang = (uint16_t)((uint16_t)(i << 5) - 0x8000);
        if ((int16_t)ang < 0) {
            uint16_t mag = (uint16_t)(-(int16_t)ang);
            if (mag >= 0x4000) mag = 0x4000;
            ang = (uint16_t)(-(int16_t)mag);
        } else if ((uint16_t)ang >= 0x4000) {
            ang = 0x4000;
        }

        uint16_t absa = (int16_t)ang < 0 ? (uint16_t)(-(int16_t)ang) : ang;
        uint32_t offA = (absa >> 2) & 0xfffe;
        uint16_t baseA = COS_TAB[offA >> 1];

        uint16_t fx = clamp_0_3fff(power4(baseA, EXP_A));
        uint16_t bx = (uint16_t)((3u * (uint32_t)fx) >> 9);

        uint32_t offB = (absa >> 2) & 0xfffe;
        uint16_t baseB = COS_TAB[offB >> 1];

        uint16_t gy = clamp_0_3fff(power4(baseB, EXP_B));
        int8_t out = (int8_t)((uint8_t)((uint8_t)((int16_t)gy >> 9) + (uint8_t)bx + 1));
        if ((int8_t)out < 8) out = 8;

        OUT_TAB[i] = (uint8_t)out;
    }

    gp4::cdecl_<0x0050b973, void>();
}
GP4_IMPL(0x0050b842, Light_BuildCos4Table_2048_NoReader, "cdecl() -> void; globals=fuzz:i32; gfields={0x009e14cc:u32[1..6], 0x009e14d0:u32[1..6]}")

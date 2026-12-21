#include <gp4/gp4.h>

#define DAT_008911f6 GP4_GLOBAL(uint16_t, 0x008911f6)
#define DAT_008911f8 GP4_GLOBAL(uint16_t, 0x008911f8)
#define DAT_008911fa GP4_GLOBAL(uint16_t, 0x008911fa)
#define DAT_008911fc GP4_GLOBAL(uint16_t, 0x008911fc)
#define DAT_0089120e GP4_GLOBAL(uint16_t, 0x0089120e)
#define DAT_00891210 GP4_GLOBAL(uint16_t, 0x00891210)
#define DAT_0096a3d8 GP4_ARRAY(uint8_t, 0x0096a3d8)
#define DAT_0098673c GP4_ARRAY(int32_t, 0x0098673c)
#define DAT_0098674c GP4_ARRAY(uint32_t, 0x0098674c)
#define DAT_0098675c GP4_GLOBAL(uint32_t, 0x0098675c)
#define DAT_00986760 GP4_GLOBAL(int32_t, 0x00986760)
#define DAT_00986764 GP4_GLOBAL(int32_t, 0x00986764)
#define DAT_00986768 GP4_ARRAY(uint8_t, 0x00986768)
#define DAT_00996768 GP4_ARRAY(uint8_t, 0x00996768)
#define DAT_009a6768 GP4_ARRAY(uint8_t, 0x009a6768)
#define DAT_009beb69 GP4_GLOBAL(uint8_t, 0x009beb69)
#define DAT_009beb6a GP4_GLOBAL(uint8_t, 0x009beb6a)
#define DAT_009beb6c GP4_GLOBAL(uint16_t, 0x009beb6c)
#define DAT_009beb6e GP4_GLOBAL(uint16_t, 0x009beb6e)
#define DAT_009e167f GP4_GLOBAL(uint8_t, 0x009e167f)
#define DAT_009e1680 GP4_GLOBAL(uint8_t, 0x009e1680)
#define DAT_009e1681 GP4_GLOBAL(uint8_t, 0x009e1681)
#define DAT_009e1682 GP4_GLOBAL(uint8_t, 0x009e1682)
#define DAT_009e1683 GP4_GLOBAL(uint8_t, 0x009e1683)
#define DAT_009e1684 GP4_GLOBAL(uint8_t, 0x009e1684)
#define DAT_009e16a0 GP4_GLOBAL(uint8_t, 0x009e16a0)
#define DAT_009e16a1 GP4_GLOBAL(uint8_t, 0x009e16a1)
#define DAT_009e16a4 GP4_GLOBAL(uint8_t, 0x009e16a4)
#define DAT_009e16a5 GP4_GLOBAL(uint8_t, 0x009e16a5)

static int32_t MulQ14(int32_t a, int32_t b) {
    const int64_t p = static_cast<int64_t>(a) * b;
    return static_cast<int32_t>(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 14));
}

static uint32_t PackedNormal() {
    gp4::Regs r{};
    gp4::call_regs(0x0050a87c, r);
    gp4::call_regs(0x0050a952, r);
    return r.eax;
}

static uint8_t NormalSum(uint8_t h0, uint8_t h1, uint8_t h2,
                         uint8_t l0, uint8_t l1, uint8_t l2) {
    const uint8_t* const normal = DAT_0096a3d8;
    return static_cast<uint8_t>(normal[(static_cast<uint16_t>(h0) << 8) | l0] +
                                normal[(static_cast<uint16_t>(h1) << 8) | l1] +
                                normal[(static_cast<uint16_t>(h2) << 8) | l2]);
}

static uint8_t ShadeByte(int32_t value, uint32_t curve) {
    gp4::Regs r{};
    r.eax = static_cast<uint32_t>(value);
    r.ecx = curve;
    gp4::call_regs(0x0050b68d, r);
    int32_t result = static_cast<int32_t>(r.eax);
    if (result < 0) result = 0;
    if (result > 0x3fff) result = 0x3fff;
    return static_cast<uint8_t>(result >> (DAT_009beb69 == 0 ? 10 : 9));
}

// Fills the three 256x256 shade maps from the normal map and the two reference direction samples.
// FUNCTION: GP4 0x0050b27e
void __cdecl Renderer_BuildShadeMaps(void) {
    DAT_008911fa = DAT_008911f6;
    DAT_008911fc = DAT_008911f8;
    DAT_009e16a0 = static_cast<uint8_t>(DAT_008911fa >> 8);
    DAT_009e16a1 = static_cast<uint8_t>(DAT_008911fc >> 8);
    const uint16_t midA = static_cast<uint16_t>((0x8000u + DAT_008911fa) >> 1);
    DAT_0089120e = midA;
    DAT_009beb6c = midA;
    DAT_009e16a4 = static_cast<uint8_t>(midA >> 8);
    const uint16_t halfB = static_cast<uint16_t>(static_cast<int16_t>(DAT_008911fc) >> 1);
    DAT_00891210 = halfB;
    DAT_009beb6e = halfB;
    DAT_009e16a5 = static_cast<uint8_t>(halfB >> 8);

    uint32_t packed = PackedNormal();
    DAT_009e167f = static_cast<uint8_t>(packed);
    DAT_009e1680 = static_cast<uint8_t>(packed >> 8);
    DAT_009e1681 = static_cast<uint8_t>(packed >> 16);

    DAT_0089120e = DAT_008911fa;
    DAT_00891210 = DAT_008911fc;
    packed = PackedNormal();
    DAT_009e1682 = static_cast<uint8_t>(packed);
    DAT_009e1683 = static_cast<uint8_t>(packed >> 8);
    DAT_009e1684 = static_cast<uint8_t>(packed >> 16);

    DAT_00891210 = 0xc000;
    do {
        DAT_0089120e = 0;
        do {
            const uint16_t index = static_cast<uint16_t>((DAT_0089120e >> 8) |
                ((static_cast<uint16_t>(DAT_00891210 + 0x4000) >> 8) << 8));
            packed = PackedNormal();
            const uint8_t l0 = static_cast<uint8_t>(packed);
            const uint8_t l1 = static_cast<uint8_t>(packed >> 8);
            const uint8_t l2 = static_cast<uint8_t>(packed >> 16);

            const uint8_t edgeSum = NormalSum(DAT_009e1682, DAT_009e1683, DAT_009e1684,
                                              l0, l1, l2);
            uint8_t edge;
            if (DAT_009beb69 == 0) {
                edge = static_cast<uint8_t>((static_cast<int8_t>(edgeSum) >> 4) + 8);
            } else {
                int32_t e = static_cast<int8_t>(edgeSum) +
                    ((static_cast<uint16_t>(edgeSum) * 0x101u) >> 4) + 0x80;
                if (e < 0) e = 0;
                if (e > 0xff) e = 0xff;
                edge = static_cast<uint8_t>(e >> 3);
            }
            DAT_00986768[index] = edge;

            const uint8_t centreSum = NormalSum(DAT_009e167f, DAT_009e1680, DAT_009e1681,
                                                l0, l1, l2);
            const int32_t centre =
                static_cast<int32_t>(static_cast<uint32_t>(static_cast<int8_t>(centreSum)) << 14) / 0x78;
            DAT_00986760 = centre;
            const uint32_t curve = DAT_0098675c;

            if (centre < 0) {
                DAT_00996768[index] = ShadeByte(0, curve + 1);
                if (DAT_009beb6a != 0xff) {
                    DAT_009a6768[index] = ShadeByte(0, curve);
                }
            } else {
                int32_t sample = MulQ14(centre, DAT_00986764);
                if (sample > 0x4000) sample = 0x4000;
                const int32_t factor = sample;
                uint32_t n = DAT_0098674c[curve];
                do {
                    sample = MulQ14(sample, factor);
                    --n;
                } while (n != 0);
                sample = MulQ14(sample, DAT_0098673c[curve + 1]);
                DAT_00996768[index] = ShadeByte(sample, curve + 1);

                if (DAT_009beb6a != 0xff) {
                    sample = MulQ14(centre, DAT_00986764);
                    if (sample > 0x4000) sample = 0x4000;
                    const int32_t factor2 = sample;
                    n = DAT_0098674c[curve];
                    do {
                        sample = MulQ14(sample, factor2);
                        --n;
                    } while (n != 0);
                    sample = MulQ14(sample, DAT_0098673c[curve]);
                    DAT_009a6768[index] = ShadeByte(sample, curve);
                }
            }

            DAT_0089120e = static_cast<uint16_t>(DAT_0089120e + 0x100);
        } while (DAT_0089120e != 0);
        DAT_00891210 = static_cast<uint16_t>(DAT_00891210 + 0x100);
    } while (DAT_00891210 != 0xc000);
}
GP4_IMPL(0x0050b27e, Renderer_BuildShadeMaps, "cdecl() -> void; globals=fuzz:i32; gfields={0x009beb69:u8{=0,1}, 0x009beb6a:u8{=0}, 0x008911f6:u16, 0x008911f8:u16, 0x0098675c:u32{=0,1}, 0x0098674c*4/4:u32{=2}, 0x0098673c:i32{=0x8000}, 0x00986740:i32{=0xffff8000}, 0x00986744:i32{=0x8000}, 0x00986748:i32{=0xffff8000}, 0x00986764:i32{=0x4000}, 0x009866ec*4/4:i32{=0}, 0x009866fc:i32{=0x8000}, 0x00986700:i32{=0xffff8000}, 0x00986704:i32{=0x8000}, 0x00986708:i32{=0xffff8000}, 0x0098670c*4/4:i32{=0x8000}, 0x0098671c*4/4:u32{=1}, 0x0098672c*4/4:i32{=0x8000}, 0x0096a3d8*4096/1:u8, 0x0096b3d8*4096/1:u8, 0x0096c3d8*4096/1:u8, 0x0096d3d8*4096/1:u8, 0x0096e3d8*4096/1:u8, 0x0096f3d8*4096/1:u8, 0x009703d8*4096/1:u8, 0x009713d8*4096/1:u8, 0x009723d8*4096/1:u8, 0x009733d8*4096/1:u8, 0x009743d8*4096/1:u8, 0x009753d8*4096/1:u8, 0x009763d8*4096/1:u8, 0x009773d8*4096/1:u8, 0x009783d8*4096/1:u8, 0x009793d8*4096/1:u8}; maxinsn=50000000; wall=1800; seed=9")

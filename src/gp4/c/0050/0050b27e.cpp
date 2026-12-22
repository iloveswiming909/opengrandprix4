#include <gp4/gp4.h>

#define g_wLight_SunAzimuth GP4_GLOBAL(uint16_t, 0x008911f6)
#define g_wLight_SunElevation GP4_GLOBAL(uint16_t, 0x008911f8)
#define g_wLight_SpecTab_SunAzimuthCopy GP4_GLOBAL(uint16_t, 0x008911fa)
#define g_wLight_SpecTab_SunElevationCopy GP4_GLOBAL(uint16_t, 0x008911fc)
#define g_wVec_InYawAngle GP4_GLOBAL(uint16_t, 0x0089120e)
#define g_wVec_InPitchAngle GP4_GLOBAL(uint16_t, 0x00891210)
#define g_abMath_ByteProductTable_256x256 GP4_ARRAY(uint8_t, 0x0096a3d8)
#define g_anLight_SpecParam_SpecGain_4 GP4_ARRAY(int32_t, 0x0098673c)
#define g_anLight_SpecParam_SpecPower_4 GP4_ARRAY(uint32_t, 0x0098674c)
#define g_nLight_SpecParamSet GP4_GLOBAL(uint32_t, 0x0098675c)
#define g_nLight_SpecRawDot GP4_GLOBAL(int32_t, 0x00986760)
#define g_nLight_SpecDotGain GP4_GLOBAL(int32_t, 0x00986764)
#define g_abLight_DiffuseTable_256x256_NoReader GP4_ARRAY(uint8_t, 0x00986768)
#define g_abLight_SpecTableA_256x256 GP4_ARRAY(uint8_t, 0x00996768)
#define g_abLight_SpecTableB_256x256 GP4_ARRAY(uint8_t, 0x009a6768)
#define g_bLight_SpecTab_D3DScale GP4_GLOBAL(uint8_t, 0x009beb69)
#define g_bLight_SpecTab_SkipTableB GP4_GLOBAL(uint8_t, 0x009beb6a)
#define g_wLight_HalfAngleYaw GP4_GLOBAL(uint16_t, 0x009beb6c)
#define g_wLight_HalfAnglePitch GP4_GLOBAL(uint16_t, 0x009beb6e)
#define g_abLight_SpecHalfDirByte120_3 GP4_GLOBAL(uint8_t, 0x009e167f)
#define DAT_009e1680 GP4_GLOBAL(uint8_t, 0x009e1680)
#define DAT_009e1681 GP4_GLOBAL(uint8_t, 0x009e1681)
#define g_abLight_SpecSunDirByte120_3 GP4_GLOBAL(uint8_t, 0x009e1682)
#define DAT_009e1683 GP4_GLOBAL(uint8_t, 0x009e1683)
#define DAT_009e1684 GP4_GLOBAL(uint8_t, 0x009e1684)
#define g_bLight_SunAzimuthHighByte GP4_GLOBAL(uint8_t, 0x009e16a0)
#define g_bLight_SunElevationHighByte GP4_GLOBAL(uint8_t, 0x009e16a1)
#define g_bLight_HalfAngleYawHigh_NoReader GP4_GLOBAL(uint8_t, 0x009e16a4)
#define g_bLight_HalfAnglePitchHigh_NoReader GP4_GLOBAL(uint8_t, 0x009e16a5)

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
    const uint8_t* const normal = g_abMath_ByteProductTable_256x256;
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
    return static_cast<uint8_t>(result >> (g_bLight_SpecTab_D3DScale == 0 ? 10 : 9));
}

// Fills the three 256x256 shade maps from the normal map and the two reference direction samples.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_abLight_DiffuseTable_256x256_NoReader, g_abLight_SpecHalfDirByte120_3, g_abLight_SpecSunDirByte120_3, g_abLight_SpecTableA_256x256, g_abLight_SpecTableB_256x256, g_abMath_ByteProductTable_256x256, g_anLight_SpecParam_SpecGain_4, g_anLight_SpecParam_SpecPower_4, g_bLight_HalfAnglePitchHigh_NoReader, g_bLight_HalfAngleYawHigh_NoReader, g_bLight_SpecTab_D3DScale, g_bLight_SpecTab_SkipTableB, g_bLight_SunAzimuthHighByte, g_bLight_SunElevationHighByte, g_nLight_SpecDotGain, g_nLight_SpecParamSet, g_nLight_SpecRawDot, g_wLight_HalfAnglePitch, g_wLight_HalfAngleYaw, g_wLight_SpecTab_SunAzimuthCopy, g_wLight_SpecTab_SunElevationCopy, g_wLight_SunAzimuth, g_wLight_SunElevation, g_wVec_InPitchAngle, g_wVec_InYawAngle.
// FUNCTION: GP4 0x0050b27e
void __cdecl Light_BuildSpecularTables_256x256(void) {
    g_wLight_SpecTab_SunAzimuthCopy = g_wLight_SunAzimuth;
    g_wLight_SpecTab_SunElevationCopy = g_wLight_SunElevation;
    g_bLight_SunAzimuthHighByte = static_cast<uint8_t>(g_wLight_SpecTab_SunAzimuthCopy >> 8);
    g_bLight_SunElevationHighByte = static_cast<uint8_t>(g_wLight_SpecTab_SunElevationCopy >> 8);
    const uint16_t midA = static_cast<uint16_t>((0x8000u + g_wLight_SpecTab_SunAzimuthCopy) >> 1);
    g_wVec_InYawAngle = midA;
    g_wLight_HalfAngleYaw = midA;
    g_bLight_HalfAngleYawHigh_NoReader = static_cast<uint8_t>(midA >> 8);
    const uint16_t halfB = static_cast<uint16_t>(static_cast<int16_t>(g_wLight_SpecTab_SunElevationCopy) >> 1);
    g_wVec_InPitchAngle = halfB;
    g_wLight_HalfAnglePitch = halfB;
    g_bLight_HalfAnglePitchHigh_NoReader = static_cast<uint8_t>(halfB >> 8);

    uint32_t packed = PackedNormal();
    g_abLight_SpecHalfDirByte120_3 = static_cast<uint8_t>(packed);
    DAT_009e1680 = static_cast<uint8_t>(packed >> 8);
    DAT_009e1681 = static_cast<uint8_t>(packed >> 16);

    g_wVec_InYawAngle = g_wLight_SpecTab_SunAzimuthCopy;
    g_wVec_InPitchAngle = g_wLight_SpecTab_SunElevationCopy;
    packed = PackedNormal();
    g_abLight_SpecSunDirByte120_3 = static_cast<uint8_t>(packed);
    DAT_009e1683 = static_cast<uint8_t>(packed >> 8);
    DAT_009e1684 = static_cast<uint8_t>(packed >> 16);

    g_wVec_InPitchAngle = 0xc000;
    do {
        g_wVec_InYawAngle = 0;
        do {
            const uint16_t index = static_cast<uint16_t>((g_wVec_InYawAngle >> 8) |
                ((static_cast<uint16_t>(g_wVec_InPitchAngle + 0x4000) >> 8) << 8));
            packed = PackedNormal();
            const uint8_t l0 = static_cast<uint8_t>(packed);
            const uint8_t l1 = static_cast<uint8_t>(packed >> 8);
            const uint8_t l2 = static_cast<uint8_t>(packed >> 16);

            const uint8_t edgeSum = NormalSum(g_abLight_SpecSunDirByte120_3, DAT_009e1683, DAT_009e1684,
                                              l0, l1, l2);
            uint8_t edge;
            if (g_bLight_SpecTab_D3DScale == 0) {
                edge = static_cast<uint8_t>((static_cast<int8_t>(edgeSum) >> 4) + 8);
            } else {
                int32_t e = static_cast<int8_t>(edgeSum) +
                    ((static_cast<uint16_t>(edgeSum) * 0x101u) >> 4) + 0x80;
                if (e < 0) e = 0;
                if (e > 0xff) e = 0xff;
                edge = static_cast<uint8_t>(e >> 3);
            }
            g_abLight_DiffuseTable_256x256_NoReader[index] = edge;

            const uint8_t centreSum = NormalSum(g_abLight_SpecHalfDirByte120_3, DAT_009e1680, DAT_009e1681,
                                                l0, l1, l2);
            const int32_t centre =
                static_cast<int32_t>(static_cast<uint32_t>(static_cast<int8_t>(centreSum)) << 14) / 0x78;
            g_nLight_SpecRawDot = centre;
            const uint32_t curve = g_nLight_SpecParamSet;

            if (centre < 0) {
                g_abLight_SpecTableA_256x256[index] = ShadeByte(0, curve + 1);
                if (g_bLight_SpecTab_SkipTableB != 0xff) {
                    g_abLight_SpecTableB_256x256[index] = ShadeByte(0, curve);
                }
            } else {
                int32_t sample = MulQ14(centre, g_nLight_SpecDotGain);
                if (sample > 0x4000) sample = 0x4000;
                const int32_t factor = sample;
                uint32_t n = g_anLight_SpecParam_SpecPower_4[curve];
                do {
                    sample = MulQ14(sample, factor);
                    --n;
                } while (n != 0);
                sample = MulQ14(sample, g_anLight_SpecParam_SpecGain_4[curve + 1]);
                g_abLight_SpecTableA_256x256[index] = ShadeByte(sample, curve + 1);

                if (g_bLight_SpecTab_SkipTableB != 0xff) {
                    sample = MulQ14(centre, g_nLight_SpecDotGain);
                    if (sample > 0x4000) sample = 0x4000;
                    const int32_t factor2 = sample;
                    n = g_anLight_SpecParam_SpecPower_4[curve];
                    do {
                        sample = MulQ14(sample, factor2);
                        --n;
                    } while (n != 0);
                    sample = MulQ14(sample, g_anLight_SpecParam_SpecGain_4[curve]);
                    g_abLight_SpecTableB_256x256[index] = ShadeByte(sample, curve);
                }
            }

            g_wVec_InYawAngle = static_cast<uint16_t>(g_wVec_InYawAngle + 0x100);
        } while (g_wVec_InYawAngle != 0);
        g_wVec_InPitchAngle = static_cast<uint16_t>(g_wVec_InPitchAngle + 0x100);
    } while (g_wVec_InPitchAngle != 0xc000);
}
GP4_IMPL(0x0050b27e, Light_BuildSpecularTables_256x256, "cdecl() -> void; globals=fuzz:i32; gfields={0x009beb69:u8{=0,1}, 0x009beb6a:u8{=0}, 0x008911f6:u16, 0x008911f8:u16, 0x0098675c:u32{=0,1}, 0x0098674c*4/4:u32{=2}, 0x0098673c:i32{=0x8000}, 0x00986740:i32{=0xffff8000}, 0x00986744:i32{=0x8000}, 0x00986748:i32{=0xffff8000}, 0x00986764:i32{=0x4000}, 0x009866ec*4/4:i32{=0}, 0x009866fc:i32{=0x8000}, 0x00986700:i32{=0xffff8000}, 0x00986704:i32{=0x8000}, 0x00986708:i32{=0xffff8000}, 0x0098670c*4/4:i32{=0x8000}, 0x0098671c*4/4:u32{=1}, 0x0098672c*4/4:i32{=0x8000}, 0x0096a3d8*4096/1:u8, 0x0096b3d8*4096/1:u8, 0x0096c3d8*4096/1:u8, 0x0096d3d8*4096/1:u8, 0x0096e3d8*4096/1:u8, 0x0096f3d8*4096/1:u8, 0x009703d8*4096/1:u8, 0x009713d8*4096/1:u8, 0x009723d8*4096/1:u8, 0x009733d8*4096/1:u8, 0x009743d8*4096/1:u8, 0x009753d8*4096/1:u8, 0x009763d8*4096/1:u8, 0x009773d8*4096/1:u8, 0x009783d8*4096/1:u8, 0x009793d8*4096/1:u8}; maxinsn=50000000; wall=1800; seed=9")

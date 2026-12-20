// RenderCarSteeringWheels (0x0048b390): builds the steering-wheel quads for
// every lod-managed car into the shared wheel vertex/index buffers, then runs
// the two draw passes through the D3D8 device at [arg0 + 8] whose state cache
// lives inline on arg0. The pass-2 world copy lands at [esp+0x2f4] (a pending
// push biases its lea to read +0x2f8).

#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i64;
using gp4::x87::narrow_f32;
using gp4::x87::fcom;
using gp4::x87::fchs;
using gp4::x87::fabs;

namespace {

#pragma pack(push, 1)
struct WheelLodRecord {              // 0x78 bytes inside the lod manager
    int32_t  CarIndex00;             // +0x00 slot into arrCars (0xa51fd8)
    float    Distance04;             // +0x04 vs stWheelMaxDistance
    uint8_t  Pad08[0x6c];
    uint8_t  Enabled74;              // +0x74
    uint8_t  Pad75[3];
};

struct WheelLodManager {
    uint8_t         Pad00[0x3c48];
    uint32_t        Count3c48;
    WheelLodRecord  Records3c4c[8];
};

struct WheelCar {
    uint8_t  Pad00[0x20];
    int32_t  Team20;                 // colour + uv-offset index
    uint8_t  Pad24[0xac];
    int32_t  TextureD0;              // -1 => untextured wheel
    uint8_t  PadD4[0x260];
    float    Matrix334[16];          // car-to-world transform
    uint8_t  Pad374[0x4a0];
    uint8_t  Draw814;
    uint8_t  Pad815[0x4213];
    float    Steer4a28;              // steering angle (f32 bits)
    uint8_t  Seat4a2c;               // seat/uv anchor selector
};

struct TexTableObj {                 // *(dev + 4): owns the texture table
    uint8_t  Pad00[0x24];
    uint8_t* Table24;                // 0x4c-stride records, tex ptr at +0x38
};

struct WheelDevice {                 // arg0: state cache + device owner
    uint8_t            Pad00[4];
    TexTableObj*       Obj04;
    IDirect3DDevice8*  Dev08;
    uint8_t            Pad0c[0x528];
    int32_t            LightOk534;
    uint8_t            Pad538[0x1a44];
    uint32_t           Tex1f7c[8];
    int8_t             TexDirty1f9c[8];
    uint8_t            TexAny1fa4;
    uint8_t            Pad1fa5[3];
    uint32_t           Extra1fa8;
    int8_t             ExtraDirty1fac;
    uint8_t            Pad1fad[3];
    uint32_t           Stream1fb0;
    uint8_t            Pad1fb4[0xc];
    uint32_t           Stride1fc0;
    uint8_t            Pad1fc4[0xc];
    uint32_t           Indices1fd0;
    uint32_t           IndexBase1fd4;
    uint8_t            Pad1fd8[0x40];
    float              Mat2018[16];
    uint8_t            Pad2058[0x3c8];
    float              Mat2420[16];
    uint8_t            Pad2460[0x40];
    uint32_t           Field24a0;
};
#pragma pack(pop)

inline uint32_t texTableLookup(WheelDevice* dev, int32_t idx) {
    return *reinterpret_cast<uint32_t*>(dev->Obj04->Table24 + idx * 0x4c + 0x38);
}

inline void queueRS(WheelDevice* dev, int32_t idx, int32_t val) {
    gp4::thiscall_<0x0044d290, int32_t>(dev, idx, val);
}

inline void tss(WheelDevice* dev, uint32_t grp, uint32_t idx, uint32_t val) {
    gp4::Regs r = {};
    r.ecx = reinterpret_cast<uint32_t>(dev);
    const uint32_t a[3] = { grp, idx, val };
    gp4::call_regs_stdcall(0x0044d310, r, a);
}

inline void flushCache(WheelDevice* dev, uint32_t texVal) {
    gp4::Regs r = {};
    r.eax = texVal;
    r.ecx = reinterpret_cast<uint32_t>(dev);
    gp4::call_regs(0x0044d440, r);
}

}  // namespace

// FUNCTION: GP4 0x0048b390
void __cdecl RenderCarSteeringWheels(WheelDevice* dev, int32_t skipCar)
{
    IDirect3DVertexBuffer8* vb = GP4_GLOBAL(IDirect3DVertexBuffer8*, 0xa4d698);
    if (vb == 0) return;

    WheelLodManager* lod = GP4_GLOBAL(WheelLodManager*, 0xa4f55c);
    uint32_t count = lod->Count3c48;

    uint8_t S[0x500];                                       // esp-relative locals
#define SU(off) (*reinterpret_cast<uint32_t*>(S + (off)))
#define SF(off) (*reinterpret_cast<float*>(S + (off)))

    uint32_t primB = 0, vbaseB = 0;                         // S[0x44], S[0x1c]
    uint32_t vptrA = 0, vptrB = 0, iptrB = 0, iptrA = 0;    // S[0x38], S[0x3c], S[0x2c], S[0x34]
    uint32_t numA = 0;                                      // S[0x30]

    uint8_t flag = GP4_GLOBAL(uint8_t, 0xa4c8e8);
    GP4_GLOBAL(int32_t, 0xa4d6a0) = 0;
    if (!(flag & 1)) {
        GP4_GLOBAL(uint32_t, 0xa4cbf8) = GP4_GLOBAL(uint32_t, 0x644bec);
        flag |= 1;
        GP4_GLOBAL(uint8_t, 0xa4c8e8) = flag;
    }
    if (!(flag & 2)) {
        GP4_GLOBAL(float, 0xa4d448) = narrow_f32(
            ext_f32(GP4_GLOBAL(float, 0x644bf4)) - ext_f32(GP4_GLOBAL(float, 0x5f09ac)));
        flag |= 2;
        GP4_GLOBAL(uint8_t, 0xa4c8e8) = flag;
    }
    if (count == 0) return;

    static_assert(sizeof(WheelLodRecord) == 0x78, "record stride");
    for (uint32_t i = 0; i < count; ++i) {
        WheelLodRecord* rec = &lod->Records3c4c[i];
        if (skipCar != -1 && skipCar == rec->CarIndex00) continue;
        WheelCar* car = GP4_ARRAY(WheelCar*, 0xa51fd8)[rec->CarIndex00];
        if (rec->Enabled74 == 0) continue;
        if (!((fcom(ext_f32(rec->Distance04),
                    ext_f32(GP4_GLOBAL(float, 0x5f09a8))) & 0x500) == 0x100))
            continue;
        if (car->Draw814 == 0) continue;

        if (GP4_GLOBAL(int32_t, 0xa4d6a0) == 0) {
            if (vb->Lock(0, 0, reinterpret_cast<uint8_t**>(&S[0x3c]), 0x2000) < 0) break;
            IDirect3DIndexBuffer8* ib = GP4_GLOBAL(IDirect3DIndexBuffer8*, 0xa4d69c);
            if (ib->Lock(0, 0, reinterpret_cast<uint8_t**>(&S[0x2c]), 0x2000) < 0) {
                vb->Unlock();
                break;
            }
            vptrB = SU(0x3c);
            iptrB = SU(0x2c);
            vptrA = vptrB + 0x3720;
            iptrA = iptrB + 0x6e4;
        }

        SU(0x4c) = reinterpret_cast<uint32_t>(car);

        // seat anchor uv from byte +0x4a2c (qword fild of {lo,0})
        uint32_t seat = static_cast<uint32_t>(car->Seat4a2c) - 1;
        float fS18 = narrow_f32(ext_i64(static_cast<int64_t>(seat & 1)) *
                                ext_f32(GP4_GLOBAL(float, 0x5f0424)));
        float fS14 = narrow_f32(ext_i64(static_cast<int64_t>(seat >> 1)) *
                                    ext_f32(GP4_GLOBAL(float, 0x5f06e0)) +
                                ext_f32(GP4_GLOBAL(float, 0x5f09a4)));

        // steering angle wrapped then clamped to +/- pi/2
        float angle = car->Steer4a28;
        uint16_t sw;
        sw = fcom(ext_f32(angle), ext_f32(GP4_GLOBAL(float, 0x5f0420)));
        if ((sw & 0x500) == 0x100)
            angle = narrow_f32(ext_f32(angle) + ext_f32(GP4_GLOBAL(float, 0x5f084c)));
        sw = fcom(ext_f32(angle), ext_f32(GP4_GLOBAL(float, 0x5f042c)));
        if (!(sw & 0x4100))
            angle = narrow_f32(fchs(ext_f32(GP4_GLOBAL(float, 0x5f084c)) - ext_f32(angle)));
        sw = fcom(ext_f32(angle), ext_f32(GP4_GLOBAL(float, 0x5f04bc)));
        if (!(sw & 0x4100)) {
            const uint32_t k = 0x3fc90fdb;
            angle = *reinterpret_cast<const float*>(&k);
        } else {
            sw = fcom(ext_f32(angle), ext_f32(GP4_GLOBAL(float, 0x5f09a0)));
            if ((sw & 0x500) == 0x100) {
                const uint32_t k = 0xbfc90fdb;
                angle = *reinterpret_cast<const float*>(&k);
            }
        }

        gp4::stdcall_<0x0055cf02, void>(S + 0x1a4, angle);

        {
            int32_t team = car->Team20;
            float toff0 = GP4_ARRAY(float, 0x6449f0)[team * 2];
            float toff1 = GP4_ARRAY(float, 0x6449f4)[team * 2];
            gp4::stdcall_<0x0055cd4b, void>(S + 0x234, 0, toff0, toff1);
        }
        gp4::stdcall_<0x0055c3ee, void>(S + 0x274, S + 0x1a4, S + 0x234);
        gp4::stdcall_<0x0055c3ee, void>(S + 0x274, S + 0x274, &car->Matrix334[0]);
        gp4::stdcall_<0x0055c3ee, void>(S + 0x1a4, S + 0x1a4, S + 0x234);

        uint32_t vbase;
        uint8_t* vp;
        uint16_t* ip;
        if (car->TextureD0 != -1) {
            SU(0x374 + numA * 4) = static_cast<uint32_t>(car->TextureD0);
            const uint32_t* msrc = reinterpret_cast<const uint32_t*>(car->Matrix334);
            uint32_t* mdst = reinterpret_cast<uint32_t*>(S + 0x3cc + numA * 0x40);
            for (int k = 0; k < 16; ++k) mdst[k] = msrc[k];
            vp = reinterpret_cast<uint8_t*>(vptrA); vptrA -= 0x2a0;
            ip = reinterpret_cast<uint16_t*>(iptrA); iptrA -= 0x54;
            vbase = 0x24c - numA * 0x1c;
            ++numA;
        } else {
            vp = reinterpret_cast<uint8_t*>(vptrB); vptrB += 0x2a0;
            ip = reinterpret_cast<uint16_t*>(iptrB); iptrB += 0x54;
            vbase = vbaseB; vbaseB += 0x1c;
            primB += 0xe;
        }
        GP4_GLOBAL(int32_t, 0xa4d6a0) += 1;

        // ---- vertex source block + uv writes ----
        const float c_bec  = GP4_GLOBAL(float, 0x644bec);
        const float c_bf0  = GP4_GLOBAL(float, 0x644bf0);
        const uint32_t b_bf4 = GP4_GLOBAL(uint32_t, 0x644bf4);
        const float c_bf8  = GP4_GLOBAL(float, 0x644bf8);
        const uint32_t b_c00 = GP4_GLOBAL(uint32_t, 0x644c00);
        const float c_c00  = GP4_GLOBAL(float, 0x644c00);
        const float c_c04  = GP4_GLOBAL(float, 0x644c04);
        const float c_bfc  = GP4_GLOBAL(float, 0x644bfc);
        const float c_cbf8 = GP4_GLOBAL(float, 0xa4cbf8);
        const uint32_t b_d448 = GP4_GLOBAL(uint32_t, 0xa4d448);
        const float c_d448 = GP4_GLOBAL(float, 0xa4d448);

#define VO(off) (*reinterpret_cast<float*>(vp + (off)))
#define VU(off) (*reinterpret_cast<uint32_t*>(vp + (off)))

        float fS58 = narrow_f32(ext_f32(c_bf0) * ext_f32(GP4_GLOBAL(float, 0x5f0424)) +
                                ext_f32(c_bf8));

        SF(0x54) = narrow_f32(ext_f32(c_bec) * ext_f32(GP4_GLOBAL(float, 0x5f0794)));
        SF(0x58) = fS58;
        SU(0x5c) = b_bf4;
        VU(0x10) = b_c00; VU(0x14) = b_c00;
        SF(0x60) = narrow_f32(ext_f32(c_bec) * ext_f32(GP4_GLOBAL(float, 0x5f0424)));
        SF(0x64) = narrow_f32(ext_f32(c_bf0) * ext_f32(GP4_GLOBAL(float, 0x5f0424)) +
                              ext_f32(c_bf8));
        SU(0x68) = b_bf4;
        VO(0x28) = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x5f0424)) - ext_f32(c_c00));
        VU(0x2c) = b_c00;
        SF(0x6c) = narrow_f32(ext_f32(c_bec) * ext_f32(GP4_GLOBAL(float, 0x5f0424)));
        SF(0x70) = narrow_f32(ext_f32(c_bf8) -
                              ext_f32(c_bf0) * ext_f32(GP4_GLOBAL(float, 0x5f0424)));
        SU(0x74) = b_bf4;
        VO(0x40) = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x5f0424)) - ext_f32(c_c00));
        VO(0x44) = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x5f099c)) - ext_f32(c_c00));
        SF(0x78) = narrow_f32(ext_f32(c_bec) * ext_f32(GP4_GLOBAL(float, 0x5f0794)));
        SF(0x7c) = narrow_f32(ext_f32(c_bf8) -
                              ext_f32(c_bf0) * ext_f32(GP4_GLOBAL(float, 0x5f0424)));
        SU(0x80) = b_bf4;
        VU(0x58) = b_c00;
        VO(0x5c) = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x5f099c)) - ext_f32(c_c00));
        SF(0x84) = narrow_f32(ext_f32(c_bec) * ext_f32(GP4_GLOBAL(float, 0x5f0424)) -
                              ext_f32(c_c04));
        SF(0x88) = narrow_f32(ext_f32(c_bf0) * ext_f32(GP4_GLOBAL(float, 0x5f0424)) +
                              ext_f32(c_bf8) - ext_f32(c_c04));
        SU(0x8c) = b_bf4;
        VO(0x70) = narrow_f32(ext_f32(c_c00) + ext_f32(GP4_GLOBAL(float, 0x5f0998)));
        VO(0x74) = narrow_f32(ext_f32(c_c00) + ext_f32(GP4_GLOBAL(float, 0x5f0994)));
        SF(0x90) = narrow_f32(ext_f32(c_c04) -
                              ext_f32(c_bec) * ext_f32(GP4_GLOBAL(float, 0x5f0424)));
        SF(0x94) = narrow_f32(ext_f32(c_bf0) * ext_f32(GP4_GLOBAL(float, 0x5f0424)) +
                              ext_f32(c_bf8) - ext_f32(c_c04));
        SU(0x98) = b_bf4;
        VO(0x88) = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x5f0428)) - ext_f32(c_c00) -
                              ext_f32(GP4_GLOBAL(float, 0x5f06e0)));
        VO(0x8c) = narrow_f32(ext_f32(c_c00) + ext_f32(GP4_GLOBAL(float, 0x5f0994)));
        SF(0x9c) = narrow_f32(ext_f32(c_c04) -
                              ext_f32(c_bec) * ext_f32(GP4_GLOBAL(float, 0x5f0424)));
        SF(0xa0) = narrow_f32(ext_f32(c_c04) -
                              ext_f32(c_bf0) * ext_f32(GP4_GLOBAL(float, 0x5f0424)) +
                              ext_f32(c_bf8));
        SU(0xa4) = b_bf4;
        VO(0xa0) = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x5f0428)) - ext_f32(c_c00) -
                              ext_f32(GP4_GLOBAL(float, 0x5f06e0)));
        VO(0xa4) = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x5f099c)) - ext_f32(c_c00) -
                              ext_f32(GP4_GLOBAL(float, 0x5f0994)));
        SF(0xa8) = narrow_f32(ext_f32(c_bec) * ext_f32(GP4_GLOBAL(float, 0x5f0424)) -
                              ext_f32(c_c04));
        SF(0xac) = narrow_f32(ext_f32(c_c04) -
                              ext_f32(c_bf0) * ext_f32(GP4_GLOBAL(float, 0x5f0424)) +
                              ext_f32(c_bf8));
        SU(0xb0) = b_bf4;
        VO(0xb8) = narrow_f32(ext_f32(c_c00) + ext_f32(GP4_GLOBAL(float, 0x5f0998)));
        VO(0xbc) = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x5f099c)) - ext_f32(c_c00) -
                              ext_f32(GP4_GLOBAL(float, 0x5f0994)));

        Ext eS18p = ext_f32(fS18) + ext_f32(GP4_GLOBAL(float, 0x5f0424));
        SF(0xb4) = narrow_f32(ext_f32(c_cbf8) * ext_f32(GP4_GLOBAL(float, 0x5f0794)));
        SF(0xb8) = fS58;
        SU(0xbc) = b_d448;
        VO(0xd0) = narrow_f32(ext_f32(c_c00) + ext_f32(fS18));
        VO(0xd4) = narrow_f32(ext_f32(c_c00) + ext_f32(fS14));
        SF(0xc0) = narrow_f32(ext_f32(c_cbf8) * ext_f32(GP4_GLOBAL(float, 0x5f0424)));
        SF(0xc4) = fS58;
        SU(0xc8) = b_d448;
        VO(0xe8) = narrow_f32(eS18p - ext_f32(c_c00));
        VO(0xec) = narrow_f32(ext_f32(c_c00) + ext_f32(fS14));
        SF(0xcc) = narrow_f32(ext_f32(c_cbf8) * ext_f32(GP4_GLOBAL(float, 0x5f0424)));
        SF(0xd0) = narrow_f32(ext_f32(fS58) - ext_f32(c_bfc));
        SU(0xd4) = b_d448;
        VO(0x100) = narrow_f32(eS18p - ext_f32(c_c00));
        Ext eS14p = ext_f32(fS14) + ext_f32(GP4_GLOBAL(float, 0x5f06e0));
        VO(0x104) = narrow_f32(eS14p - ext_f32(c_c00));
        SF(0xd8) = narrow_f32(ext_f32(c_cbf8) * ext_f32(GP4_GLOBAL(float, 0x5f0794)));
        SF(0xdc) = narrow_f32(ext_f32(fS58) - ext_f32(c_bfc));
        SU(0xe0) = b_d448;
        VO(0x118) = narrow_f32(ext_f32(c_c00) + ext_f32(fS18));
        VO(0x11c) = narrow_f32(eS14p - ext_f32(c_c00));

        float fC006b4 = narrow_f32(ext_f32(c_c00) + ext_f32(GP4_GLOBAL(float, 0x5f06b4)));
        float f428c00 = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x5f0428)) - ext_f32(c_c00));
        float fSe4 = narrow_f32(ext_f32(c_bec) * ext_f32(GP4_GLOBAL(float, 0x5f0990)));
        float fSe8 = narrow_f32(ext_f32(c_bf0) * ext_f32(GP4_GLOBAL(float, 0x5f098c)) +
                                ext_f32(c_bf8));
        float fSec = narrow_f32(ext_f32(c_d448) - ext_f32(GP4_GLOBAL(float, 0x5f0988)));
        float fC00518 = narrow_f32(ext_f32(c_c00) + ext_f32(GP4_GLOBAL(float, 0x5f0518)));

        SF(0xe4) = fSe4; SF(0xe8) = fSe8; SF(0xec) = fSec;
        VU(0x130) = b_c00;
        VO(0x134) = fC00518;
        float fSf0 = narrow_f32(ext_f32(c_bec) * ext_f32(GP4_GLOBAL(float, 0x5f0984)));
        SF(0xf0) = fSf0; SF(0xf4) = fSe8; SF(0xf8) = fSec;
        VO(0x148) = fC006b4;
        VO(0x14c) = fC00518;
        float fS100 = narrow_f32(ext_f32(c_bf8) -
                                 ext_f32(c_bf0) * ext_f32(GP4_GLOBAL(float, 0x5f098c)));
        SF(0xfc) = fSf0; SF(0x100) = fS100; SF(0x104) = fSec;
        VO(0x160) = fC006b4;
        VO(0x164) = f428c00;
        SF(0x108) = fSe4; SF(0x10c) = fS100; SF(0x110) = fSec;
        VU(0x178) = b_c00;
        VO(0x17c) = f428c00;
        float fS114 = narrow_f32(fchs(ext_f32(fSf0)));
        SF(0x114) = fS114; SF(0x118) = fSe8; SF(0x11c) = fSec;
        VO(0x190) = fC006b4;
        VO(0x194) = fC00518;
        float fS120 = narrow_f32(fchs(ext_f32(fSe4)));
        SF(0x120) = fS120; SF(0x124) = fSe8; SF(0x128) = fSec;
        VU(0x1a8) = b_c00;
        VO(0x1ac) = fC00518;
        SF(0x12c) = fS120; SF(0x130) = fS100; SF(0x134) = fSec;
        VU(0x1c0) = b_c00;
        VO(0x1c4) = f428c00;
        SF(0x138) = fS114; SF(0x13c) = fS100; SF(0x140) = fSec;
        VO(0x1d8) = fC006b4;
        VO(0x1dc) = f428c00;

        // steering-angle driven blends (FPU stack juggling transcribed)
        Ext eP    = fabs(ext_f32(angle) * ext_f32(GP4_GLOBAL(float, 0x5f0980)));
        float fS14v = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x5f0424)) -
                                 ext_f32(GP4_GLOBAL(float, 0x5f0784)) * eP);
        Ext eA    = eP * ext_f32(GP4_GLOBAL(float, 0x5f0628)) +
                    ext_f32(GP4_GLOBAL(float, 0x5f0780));
        Ext eB    = ext_f32(GP4_GLOBAL(float, 0x5f0428)) - ext_f32(fS14v);
        Ext eX1   = ext_f32(fS14v) * ext_f32(fSf0);
        SF(0x144) = narrow_f32(eB + eB * ext_f32(fSe4));
        float fS24 = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x5f0428)) - eA);
        SF(0x148) = narrow_f32(eA * ext_f32(fS100) + ext_f32(fS24) * ext_f32(fSe8));
        SF(0x14c) = fSec;
        VO(0x1f0) = fC006b4;
        VO(0x1f4) = f428c00;
        VO(0x208) = fC006b4;
        VO(0x20c) = fC00518;
        SF(0x150) = SF(0x144); SF(0x154) = SF(0x148); SF(0x158) = fSec;
        VO(0x220) = f428c00;
        VO(0x224) = fC00518;
        SU(0x15c) = 0xbd4ccccd; SU(0x160) = 0xbe19999a; SU(0x164) = 0xbf000000;
        VO(0x238) = f428c00;
        VO(0x23c) = f428c00;
        SU(0x168) = 0xbe2e147b; SU(0x16c) = 0xbe19999a; SU(0x170) = 0xbf000000;
        SF(0x17c) = fSec;
        Ext eT2   = ext_f32(GP4_GLOBAL(float, 0x5f0428)) - eX1;
        SF(0x174) = narrow_f32(eT2 * ext_f32(fS114) + eX1 * ext_f32(fS120));
        SF(0x178) = narrow_f32(eA * ext_f32(fS100) + ext_f32(fS24) * ext_f32(fSe8));
        VO(0x250) = fC006b4;
        VO(0x254) = fC00518;
        SF(0x180) = SF(0x174); SF(0x184) = SF(0x178); SF(0x188) = fSec;
        VO(0x268) = fC006b4;
        VO(0x26c) = f428c00;
        SU(0x18c) = 0x3e2e147b; SU(0x190) = 0xbe19999a; SU(0x194) = 0xbf000000;
        VO(0x280) = f428c00;
        VO(0x284) = f428c00;
        SU(0x198) = 0x3d4ccccd; SU(0x19c) = 0xbe19999a; SU(0x1a0) = 0xbf000000;
        VO(0x298) = f428c00;
        VO(0x29c) = fC00518;

        // ---- transforms into the locked vertex region ----
        for (int k = 0; k < 20; ++k) {
            gp4::stdcall_<0x0055bdef, void>(S + 0x54 + k * 0xc, S + 0x54 + k * 0xc, S + 0x274);
            uint32_t* dst = reinterpret_cast<uint32_t*>(vp + k * 0x18);
            dst[0] = SU(0x54 + k * 0xc);
            dst[1] = SU(0x54 + k * 0xc + 4);
            dst[2] = SU(0x54 + k * 0xc + 8);
            dst[3] = 0xffffffff;
        }
        gp4::stdcall_<0x0055bdef, void>(S + 0x144, S + 0x144, S + 0x1a4);
        gp4::stdcall_<0x0055bdef, void>(S + 0x150, S + 0x150, S + 0x1a4);
        SF(0x144) = narrow_f32(ext_f32(SF(0x144)) - ext_f32(GP4_GLOBAL(float, 0x5f097c)));
        SF(0x150) = narrow_f32(ext_f32(SF(0x150)) + ext_f32(GP4_GLOBAL(float, 0x5f0978)));
        uint8_t* carM = reinterpret_cast<uint8_t*>(car->Matrix334);
        gp4::stdcall_<0x0055bdef, void>(S + 0x144, S + 0x144, carM);
        gp4::stdcall_<0x0055bdef, void>(S + 0x150, S + 0x150, carM);
        gp4::stdcall_<0x0055bdef, void>(S + 0x15c, S + 0x15c, carM);
        gp4::stdcall_<0x0055bdef, void>(S + 0x168, S + 0x168, carM);
        gp4::stdcall_<0x0055bdef, void>(S + 0x174, S + 0x174, S + 0x1a4);
        gp4::stdcall_<0x0055bdef, void>(S + 0x180, S + 0x180, S + 0x1a4);
        SF(0x174) = narrow_f32(ext_f32(SF(0x174)) - ext_f32(GP4_GLOBAL(float, 0x5f0978)));
        SF(0x180) = narrow_f32(ext_f32(SF(0x180)) + ext_f32(GP4_GLOBAL(float, 0x5f097c)));
        gp4::stdcall_<0x0055bdef, void>(S + 0x174, S + 0x174, carM);
        gp4::stdcall_<0x0055bdef, void>(S + 0x180, S + 0x180, carM);
        gp4::stdcall_<0x0055bdef, void>(S + 0x18c, S + 0x18c, carM);
        gp4::stdcall_<0x0055bdef, void>(S + 0x198, S + 0x198, carM);
        {
            uint32_t color = GP4_ARRAY(uint32_t, 0x644bc0)[car->Team20];
            for (int k = 0; k < 8; ++k) {
                uint32_t* dst = reinterpret_cast<uint32_t*>(vp + (20 + k) * 0x18);
                dst[0] = SU(0x144 + k * 0xc);
                dst[1] = SU(0x144 + k * 0xc + 4);
                dst[2] = SU(0x144 + k * 0xc + 8);
                dst[3] = color;
            }
        }

        // ---- 42 index words: seven quads {n,n+1,n+2, n,n+2,n+3} ----
        for (int q = 0; q < 7; ++q) {
            uint16_t n = static_cast<uint16_t>(vbase + q * 4);
            ip[q * 6 + 0] = n;
            ip[q * 6 + 1] = static_cast<uint16_t>(n + 1);
            ip[q * 6 + 2] = static_cast<uint16_t>(n + 2);
            ip[q * 6 + 3] = n;
            ip[q * 6 + 4] = static_cast<uint16_t>(n + 2);
            ip[q * 6 + 5] = static_cast<uint16_t>(n + 3);
        }
    }

    if (GP4_GLOBAL(int32_t, 0xa4d6a0) == 0) return;
    vb->Unlock();
    GP4_GLOBAL(IDirect3DIndexBuffer8*, 0xa4d69c)->Unlock();

    // draw pass 1: flat quads for untextured wheels
    for (int k = 0; k < 16; ++k) SU(0x2b4 + k * 4) =
        reinterpret_cast<uint32_t*>(dev->Mat2018)[k];
    SU(0x1f4) = 0x3f800000; SU(0x1f8) = 0; SU(0x1fc) = 0; SU(0x200) = 0;
    SU(0x204) = 0; SU(0x208) = 0x3f800000; SU(0x20c) = 0; SU(0x210) = 0;
    SU(0x214) = 0; SU(0x218) = 0; SU(0x21c) = 0x3f800000; SU(0x220) = 0;
    SU(0x224) = 0; SU(0x228) = 0; SU(0x22c) = 0; SU(0x230) = 0x3f800000;
    {
        uint32_t* dst = reinterpret_cast<uint32_t*>(dev->Mat2018);
        for (int k = 0; k < 16; ++k) dst[k] = SU(0x1f4 + k * 4);
    }
    dev->Dev08->SetTransform(0x100, reinterpret_cast<const D3DMATRIX*>(S + 0x1f4));
    if (dev->Dev08->LightEnable(0, 1) >= 0) dev->LightOk534 = 1;

    gp4::thiscall_<0x0044d3b0, int32_t>(dev, 0xe, &SU(0x28));
    queueRS(dev, 0xe, 1);
    queueRS(dev, 7, 1);
    tss(dev, 0, 0x18, 0);
    tss(dev, 1, 0x18, 0);
    queueRS(dev, 0x1b, 1);
    queueRS(dev, 0x13, 5);
    queueRS(dev, 0x14, 6);
    queueRS(dev, 0xf, 1);
    queueRS(dev, 0x18, 1);
    queueRS(dev, 0x19, 7);
    queueRS(dev, 0x16, 1);
    queueRS(dev, 0x2f, 0);
    queueRS(dev, 0x1d, 0);
    tss(dev, 0, 0xb, 0);
    queueRS(dev, 0x8d, 1);
    queueRS(dev, 0x91, 1);
    queueRS(dev, 0x93, 0);
    queueRS(dev, 0x92, 0);
    queueRS(dev, 0x94, 0);
    tss(dev, 0, 2, 2);
    tss(dev, 0, 1, 4);
    tss(dev, 0, 3, 0);
    tss(dev, 0, 5, 2);
    tss(dev, 0, 4, 2);
    tss(dev, 0, 6, 0);
    if (dev->TexDirty1f9c[1] < 0 || dev->Tex1f7c[1] != 0) {
        dev->Tex1f7c[1] = 0;
        dev->TexDirty1f9c[1] = 1;
        dev->TexAny1fa4 = 1;
    }
    tss(dev, 1, 0xb, 1);
    tss(dev, 1, 1, 1);
    tss(dev, 1, 4, 1);
    dev->Field24a0 = 0;

    {
        IDirect3DVertexBuffer8* svb = GP4_GLOBAL(IDirect3DVertexBuffer8*, 0xa4d698);
        if (dev->Stream1fb0 != reinterpret_cast<uint32_t>(svb) || dev->Stride1fc0 != 0x18) {
            dev->Stream1fb0 = reinterpret_cast<uint32_t>(svb);
            dev->Stride1fc0 = 0x18;
            dev->Dev08->SetStreamSource(0, svb, 0x18);
        }
    }
    dev->Dev08->SetVertexShader(0x142);
    dev->Dev08->SetPixelShader(0);
    {
        IDirect3DIndexBuffer8* sib = GP4_GLOBAL(IDirect3DIndexBuffer8*, 0xa4d69c);
        if (dev->Indices1fd0 != reinterpret_cast<uint32_t>(sib) || dev->IndexBase1fd4 != 0) {
            dev->Indices1fd0 = reinterpret_cast<uint32_t>(sib);
            dev->IndexBase1fd4 = 0;
            dev->Dev08->SetIndices(sib, 0);
        }
    }

    uint32_t tex0;
    {
        int32_t ti = GP4_GLOBAL(int32_t, 0x644bbc);
        tex0 = (ti == -1) ? 0 : texTableLookup(dev, ti);
    }
    if (dev->TexDirty1f9c[0] < 0 || dev->Tex1f7c[0] != tex0) {
        dev->Tex1f7c[0] = tex0;
        dev->TexDirty1f9c[0] = 1;
        dev->TexAny1fa4 = 1;
    }
    gp4::thiscall_<0x0044d3b0, int32_t>(dev, 0x89, &SU(0x40));
    for (int k = 0; k < 16; ++k) GP4_ARRAY(uint32_t, 0xa4c8f0)[k] = 0x3f800000;
    GP4_GLOBAL(uint32_t, 0xa4c930) = 0;
    if (dev->ExtraDirty1fac < 0 || dev->Extra1fa8 != 0xa4c8f0) {
        dev->Extra1fa8 = 0xa4c8f0;
        dev->ExtraDirty1fac = 1;
    }
    gp4::thiscall_<0x0044cb50, int32_t>(dev);
    queueRS(dev, 0x1d, 0);
    queueRS(dev, 0x89, 0);
    if (primB != 0) {
        flushCache(dev, 0);
        dev->Dev08->DrawIndexedPrimitive(4, 0, vbaseB, 0, primB);
    }

    if (numA != 0) {
        if (dev->TexDirty1f9c[2] < 0 || dev->Tex1f7c[2] != 0) {
            dev->Tex1f7c[2] = 0;
            dev->TexDirty1f9c[2] = 1;
            dev->TexAny1fa4 = 1;
        }
        tss(dev, 1, 3, 1);
        tss(dev, 1, 1, 4);
        tss(dev, 1, 2, 2);
        tss(dev, 1, 6, 1);
        tss(dev, 1, 4, 3);
        tss(dev, 1, 5, 2);
        tss(dev, 2, 1, 1);
        tss(dev, 2, 4, 1);

        SU(0x1a4) = 0x3e800000; SU(0x1a8) = 0; SU(0x1ac) = 0; SU(0x1b0) = 0;
        SU(0x1b4) = 0; SU(0x1b8) = 0xbe800000; SU(0x1bc) = 0; SU(0x1c0) = 0;
        SU(0x1c4) = 0; SU(0x1c8) = 0xbdcccccd; SU(0x1cc) = 0x3f800000; SU(0x1d0) = 0;
        SU(0x1d4) = 0x3f000000; SU(0x1d8) = 0x3eb33333; SU(0x1dc) = 0; SU(0x1e0) = 0x3f800000;
        {
            uint32_t* dst = reinterpret_cast<uint32_t*>(S + 0x334);
            for (int k = 0; k < 16; ++k) dst[k] = SU(0x1a4 + k * 4);
        }
        {
            // dest is [esp+0x2f4]: the lea reads +0x2f8 with a push pending.
            const uint32_t* src = reinterpret_cast<const uint32_t*>(dev->Mat2420);
            for (int k = 0; k < 16; ++k) SU(0x2f4 + k * 4) = src[k];
        }
        tss(dev, 1, 0xd, 3);
        tss(dev, 1, 0xe, 3);
        tss(dev, 1, 0x18, 2);
        tss(dev, 1, 0xb, 0x20000);

        uint32_t snapCur = 0x3cc;                       // S[0x1c]
        uint32_t minIdx = 0x24c, startIdx = 0x372;
        for (uint32_t i2 = 0; i2 < numA; ++i2) {
            gp4::stdcall_<0x0055c8fa, void>(S + 0x234, 0, S + snapCur);
            gp4::stdcall_<0x0055c3ee, void>(S + 0x234, S + 0x2f4, S + 0x234);
            gp4::stdcall_<0x0055c3ee, void>(S + 0x234, S + 0x234, S + 0x334);
            dev->Dev08->SetTransform(0x11, reinterpret_cast<const D3DMATRIX*>(S + 0x234));
            int32_t ti = static_cast<int32_t>(SU(0x374 + i2 * 4));
            uint32_t tex = (ti == -1) ? 0 : texTableLookup(dev, ti);
            if (dev->TexDirty1f9c[1] < 0 || dev->Tex1f7c[1] != tex) {
                dev->Tex1f7c[1] = tex;
                dev->TexDirty1f9c[1] = 1;
                dev->TexAny1fa4 = 1;
            }
            flushCache(dev, tex);
            dev->Dev08->DrawIndexedPrimitive(4, minIdx, 0x1c, startIdx, 0xe);
            startIdx -= 0x2a;
            minIdx -= 0x1c;
            snapCur += 0x40;
        }
        tss(dev, 1, 0xb, 0);
        tss(dev, 1, 0x18, 0);
    }

    queueRS(dev, 0x89, static_cast<int32_t>(SU(0x40)));
    queueRS(dev, 0xe, static_cast<int32_t>(SU(0x28)));
    {
        uint32_t* dst = reinterpret_cast<uint32_t*>(dev->Mat2018);
        for (int k = 0; k < 16; ++k) dst[k] = SU(0x2b4 + k * 4);
    }
    dev->Dev08->SetTransform(0x100, reinterpret_cast<const D3DMATRIX*>(S + 0x2b4));
    gp4::thiscall_<0x0044cb50, int32_t>(dev);

#undef SU
#undef SF
#undef VO
#undef VU
}
GP4_IMPL(0x0048b390, RenderCarSteeringWheels,
    "cdecl(ptr[0x2500]:{*bytes, 4:nptr[0x40]:{0x24:nptr[0x800]:{0x38*8/0x4c:u32{=0,0x40,0x80}}}, 8:ptr[16]:com=IDirect3DDevice8, 0x434*256/1:i8[-1..1], 0x574*256/1:u8{0xff,0xff,0,1,2}, 0xe74:u8[0..40], 0x1278*256/1:i8[-1..1], 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f78:u8[0..40], 0x1f7c*8/4:u32{=0,0x40,0x80}, 0x1f9c*8/1:i8[-1..1], 0x1fa4:u8{=0,1}, 0x1fa8:u32{=0xa4c8f0,0x111}, 0x1fac:i8[-1..1], 0x1fb0*8/4:u32{=0,0x40,0x80}, 0x1fc0:u32{=0,0x18}, 0x1fd0*2/4:u32{=0,0x40,0x80}, 0x2018*16/4:f32{=0.0,1.0,0.5}, 0x2420*16/4:f32{=0.0,1.0,0.5}}, i32{=-1,0,1,2,3}) -> void; globals=fuzz:i32; gfields={0xa4f55c:ptr[0x4000]:{*bytes, 0x3c48:u32{=1,2,3,4}, 0x3c4c*4/0x78:i32[0..3], 0x3c50*4/0x78:f32{=0.5,50.0}, 0x3cc0*4/0x78:u8{=1,0}}, 0xa51fd8*4/4:ptr[0x4a40]:{*bytes, 0x20:i32[0..3], 0xd0:i32{=-1,0,1}, 0x334*16/4:f32{=-1.0,0.0,0.5,1.0}, 0x814:u8{=1,0}, 0x4a28:f32{=-10.0,-3.0,-1.0,-0.0001,0.0,0.0001,1.0,2.0,3.0,10.0}, 0x4a2c:u8{=0,1,2,3,4}}, 0xa4d698:nptr[16]:com=IDirect3DVertexBuffer8, 0xa4d69c:ptr[16]:com=IDirect3DIndexBuffer8, 0xa4c8e8:u8{=0,1,2,3}, 0x644bbc:i32{=-1,0,1}, 0x644bc0*4/4:u32{=0,0xff00ff00,0x3f800000}, 0x6449f0*8/4:f32{=0.0,0.5,-0.5}, 0x6449f4*8/4:f32{=0.0,0.5,-0.5}, 0xa4cbf8:f32{=0.5,-0.5}, 0xa4d448:f32{=-1.0,0.5}}")

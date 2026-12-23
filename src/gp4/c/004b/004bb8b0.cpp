#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Self_004bb8b0 {
    uint8_t  Pad00[4];
    uint8_t* Parent04;             // +0x24 -> table of 0x4c-byte records (+0x38 slot, +8 count)
    IDirect3DDevice8* Dev08;
    uint8_t  Pad0c[0x528];
    int32_t  Clip0534;
    int32_t  Clip1538;
    uint8_t  Pad53c[0x1a40];
    int32_t  Slots1f7c[4];         // [0] indexed by DAT_0065e3d4; [1] and [2] fixed
    uint8_t  Pad1f8c[0x10];
    uint8_t  Flags1f9c[4];         // bit7 set = slot empty
    uint8_t  Pad1fa0[4];
    uint8_t  Dirty1fa4;
    uint8_t  Pad1fa5[3];
    uint32_t MatPtr1fa8;
    uint8_t  Flag1fac;
    uint8_t  Pad1fad[0x6b];
    uint32_t Mat2018[16];
    uint8_t  Pad2058[0x3c8];
    uint32_t Mat2420[16];
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float,    0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float,    0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float,    0x005f0428)
#define DAT_005f0518 GP4_GLOBAL(float,    0x005f0518)
#define DAT_005f0640 GP4_GLOBAL(float,    0x005f0640)
#define DAT_005f065c GP4_GLOBAL(float,    0x005f065c)
#define DAT_005f06e8 GP4_GLOBAL(float,    0x005f06e8)
#define DAT_005f07b4 GP4_GLOBAL(float,    0x005f07b4)
#define DAT_005f0b80 GP4_GLOBAL(float,    0x005f0b80)
#define DAT_0065e3d4 GP4_GLOBAL(int32_t,  0x0065e3d4)
#define DAT_009fa968 GP4_GLOBAL(int32_t,  0x009fa968)
#define DAT_009fa96c GP4_GLOBAL(uint32_t, 0x009fa96c)
#define DAT_009fa9ec GP4_GLOBAL(uint32_t, 0x009fa9ec)
#define DAT_00a4df50 GP4_GLOBAL(int32_t,  0x00a4df50)
#define DAT_00a51fd8 GP4_ARRAY(uint8_t*,  0x00a51fd8)  // arrCars
#define DAT_00a53294 GP4_GLOBAL(float,    0x00a53294)
#define DAT_00a53298 GP4_GLOBAL(float,    0x00a53298)
#define DAT_00a5329c GP4_GLOBAL(float,    0x00a5329c)
#define DAT_00a53348 GP4_GLOBAL(uint32_t, 0x00a53348)
#define DAT_00a53a70 GP4_GLOBAL(float,    0x00a53a70)
#define DAT_00a66af4 GP4_ARRAY(float,     0x00a66af4)
#define DAT_00a66d10 GP4_ARRAY(float,     0x00a66d10)
#define DAT_00a66cf8 GP4_GLOBAL(float,    0x00a66cf8)
#define DAT_00a66cfc GP4_GLOBAL(float,    0x00a66cfc)
#define DAT_00a66d00 GP4_GLOBAL(float,    0x00a66d00)
#define DAT_00a66d04 GP4_GLOBAL(float,    0x00a66d04)
#define DAT_00a66d40 GP4_GLOBAL(int32_t,  0x00a66d40)
#define DAT_00a66d78 GP4_GLOBAL(float,    0x00a66d78)
#define DAT_00a66d7c GP4_GLOBAL(float,    0x00a66d7c)
#define DAT_00a66d80 GP4_GLOBAL(float,    0x00a66d80)
#define DAT_00a66d84 GP4_GLOBAL(float,    0x00a66d84)
#define DAT_00a66d88 GP4_GLOBAL(float,    0x00a66d88)
#define DAT_00a66d8c GP4_GLOBAL(float,    0x00a66d8c)
#define DAT_00a66d90 GP4_GLOBAL(float,    0x00a66d90)
#define DAT_00a66d94 GP4_GLOBAL(float,    0x00a66d94)
#define DAT_00a66d98 GP4_GLOBAL(float,    0x00a66d98)
#define DAT_00a66d9c GP4_GLOBAL(float,    0x00a66d9c)
#define DAT_00a66da0 GP4_GLOBAL(float,    0x00a66da0)
#define DAT_00a66da4 GP4_GLOBAL(float,    0x00a66da4)
#define DAT_00a66da8 GP4_GLOBAL(uint32_t, 0x00a66da8)
#define DAT_00a66dac GP4_GLOBAL(uint32_t, 0x00a66dac)
#define DAT_00a66db0 GP4_GLOBAL(uint32_t, 0x00a66db0)
#define DAT_00a66db4 GP4_GLOBAL(uint32_t, 0x00a66db4)
#define DAT_00a66db8 GP4_GLOBAL(uint32_t, 0x00a66db8)
#define DAT_00a66dc0 GP4_GLOBAL(uint8_t,  0x00a66dc0)
#define DAT_00a6763c GP4_GLOBAL(int32_t,  0x00a6763c)
#define DAT_00a67644 GP4_GLOBAL(uint8_t,  0x00a67644)
#define DAT_00a67645 GP4_GLOBAL(uint8_t,  0x00a67645)
#define DAT_00a6e21c GP4_GLOBAL(uint8_t,  0x00a6e21c)

static void QRS_004bb8b0(gp4::Regs& c, uint32_t self, uint32_t idx, uint32_t val) {
    uint32_t a[2] = { idx, val };
    c.ecx = self;
    gp4_call_regs_stdcall(0x0044d290, &c, a, 2);
}
static void TSS_004bb8b0(gp4::Regs& c, uint32_t self, uint32_t grp, uint32_t idx, uint32_t val) {
    uint32_t a[3] = { grp, idx, val };
    c.ecx = self;
    gp4_call_regs_stdcall(0x0044d310, &c, a, 3);
}
static void TSP_004bb8b0(gp4::Regs& c, uint32_t self, uint32_t grp, uint32_t idx, uint32_t ptr) {
    uint32_t a[3] = { grp, idx, ptr };
    c.ecx = self;
    gp4_call_regs_stdcall(0x0044d3f0, &c, a, 3);
}
static uint32_t VCALL_004bb8b0(gp4::Regs& c, uint32_t slot, const uint32_t* args, uint32_t n) {
    gp4_call_regs_stdcall(*reinterpret_cast<uint32_t*>(*reinterpret_cast<uint32_t*>(args[0]) + slot),
                          &c, args, n);
    return c.eax;
}
static int32_t Ftol_004bb8b0(const gp4::x87::Ext& v) {
    gp4::Regs f = {};
    f.st_in = 1;
    gp4::x87::set_in_st(f, 0, v);
    gp4::call_regs(0x005daabc, f);
    return static_cast<int32_t>(f.eax);
}
static gp4::x87::Ext FpThunk_004bb8b0(uint32_t addr, const gp4::x87::Ext& v) {
    gp4::Regs f = {};
    f.st_in = 1;
    f.st_out = 1;
    gp4::x87::set_in_st(f, 0, v);
    gp4::call_regs(addr, f);
    return gp4::x87::out_st(f, 0);
}
static uint32_t U32_004bb8b0(float f) { return *reinterpret_cast<uint32_t*>(&f); }
// `test ah,5; jnp/jp` after fnstsw: C0|C2 mask is 0x500; odd parity = exactly one set.
static inline bool ParityOdd5_004bb8b0(uint16_t sw) {
    const uint32_t b = (sw >> 8) & 5;
    return b == 1 || b == 4;
}

struct Args_004bb8b0 {
    Self_004bb8b0* self;
    int32_t allCars;
    int32_t mode;
};

static __declspec(noinline) void Body_004bb8b0(const Args_004bb8b0& in) {
    Self_004bb8b0* const self = in.self;
    const int32_t allCars = in.allCars;
    const int32_t mode = in.mode;
    using namespace gp4::x87;
    gp4::Regs c = {};
    c.eflags = 0x202;
    const uint32_t selfp = reinterpret_cast<uint32_t>(self);
    const uint32_t devp = reinterpret_cast<uint32_t>(self->Dev08);

    if ((DAT_00a66dc0 & 1) == 0) {
        DAT_00a66dc0 = static_cast<uint8_t>(DAT_00a66dc0 | 1);
        uint32_t aa[1] = { 0x004bc8b0u };
        gp4::call_regs_cdecl(0x005daa79, c, aa);
    }
    if (mode == 0) {
        int32_t idx = DAT_00a67645 != 0 ? DAT_00a6763c : DAT_00a66d40;
        uint32_t val = 0;
        if (idx != -1) {
            val = *reinterpret_cast<uint32_t*>(
                *reinterpret_cast<uint32_t*>(self->Parent04 + 0x24) + 0x38 +
                static_cast<uint32_t>(idx) * 0x4c);
        }
        const int32_t k = DAT_0065e3d4;
        if ((self->Flags1f9c[k] & 0x80) != 0 || self->Slots1f7c[k] != static_cast<int32_t>(val)) {
            self->Slots1f7c[k] = static_cast<int32_t>(val);
            self->Flags1f9c[k] = 1;
            self->Dirty1fa4 = 1;
        }
        QRS_004bb8b0(c, selfp, 7, 1);
        QRS_004bb8b0(c, selfp, 0xe, 1);
        QRS_004bb8b0(c, selfp, 0x17, 4);
        QRS_004bb8b0(c, selfp, 0x8d, 1);
        QRS_004bb8b0(c, selfp, 0x91, 1);
        QRS_004bb8b0(c, selfp, 0x93, 0);
        QRS_004bb8b0(c, selfp, 0x92, 0);
        QRS_004bb8b0(c, selfp, 0x94, 1);
        QRS_004bb8b0(c, selfp, 0xf, 0);
        QRS_004bb8b0(c, selfp, 0x1b, 1);
        if (DAT_009fa968 == 1) {
            QRS_004bb8b0(c, selfp, 0x13, 2);
            QRS_004bb8b0(c, selfp, 0x14, 5);
        } else {
            QRS_004bb8b0(c, selfp, 0x13, 5);
            QRS_004bb8b0(c, selfp, 0x14, 6);
        }
        c.ecx = selfp;
        gp4::call_regs(0x0044cb50, c);
        {
            uint32_t a[1] = { 1 };
            c.ecx = DAT_00a53348;
            gp4_call_regs_stdcall(0x004c86d0, &c, a, 1);
        }
        QRS_004bb8b0(c, selfp, 0x8e, DAT_00a6e21c == 0x80 ? 1u : 0u);
        DAT_00a66d78 = 1.0f;
        DAT_00a66d7c = 1.0f;
        DAT_00a66d80 = 1.0f;
        DAT_00a66d84 = 1.0f;
        DAT_00a66d88 = 1.0f;
        DAT_00a66d8c = 1.0f;
        DAT_00a66d90 = 1.0f;
        DAT_00a66d94 = 1.0f;
        DAT_00a66da8 = 0;
        DAT_00a66dac = 0;
        DAT_00a66db0 = 0;
        DAT_00a66db4 = 0;
        {
            uint8_t* cam8 = reinterpret_cast<uint8_t*>(DAT_00a53348);
            const Ext a = ext_f32(GP4_FIELD(float, cam8, 0x1c));
            const Ext b = ext_f32(GP4_FIELD(float, cam8, 0x18));
            Ext x = ext_f32(DAT_005f0640) * b + ext_f32(DAT_005f0424);
            if (ParityOdd5_004bb8b0(fcom(ext_f32(DAT_005f0428), x))) {
                x = ext_f32(DAT_005f0428);
            } else if ((fcom(ext_f32(DAT_005f0420), x) & 0x4100) == 0) {
                x = ext_f32(DAT_005f0420);
            }
            DAT_00a66d04 = narrow_f32(x * ext_f32(DAT_005f0518));
            Ext y = ext_f32(DAT_00a53a70) + ext_f32(GP4_FIELD(float, cam8, 0x20));
            if (ParityOdd5_004bb8b0(fcom(ext_f32(DAT_005f0428), y))) {
                y = ext_f32(DAT_005f0428);
            }
            DAT_00a66d04 = narrow_f32((ext_f32(DAT_005f0428) - y) * ext_f32(DAT_00a66d04));
            const Ext q = (b + b) + ext_f32(DAT_005f0b80) - a * ext_f32(DAT_005f06e8);
            float fvar10;
            if ((fcom(ext_f32(DAT_005f0420), q) & 0x4100) != 0) {
                fvar10 = narrow_f32(q);
            } else {
                fvar10 = 0.0f;
            }
            if (DAT_00a67644 != 0) {
                QRS_004bb8b0(c, selfp, 0x1d, 1);
                const uint32_t bits = U32_004bb8b0(DAT_00a66d04);
                *reinterpret_cast<uint32_t*>(&DAT_00a66d98) = bits;
                *reinterpret_cast<uint32_t*>(&DAT_00a66d9c) = bits;
                *reinterpret_cast<uint32_t*>(&DAT_00a66da0) = bits;
                *reinterpret_cast<uint32_t*>(&DAT_00a66da4) = bits;
                *reinterpret_cast<uint32_t*>(&DAT_00a66db8) = U32_004bb8b0(fvar10);
            } else {
                QRS_004bb8b0(c, selfp, 0x1d, 0);
                DAT_00a66d98 = 0.0f;
                DAT_00a66d9c = 0.0f;
                DAT_00a66da0 = 0.0f;
                DAT_00a66da4 = 0.0f;
                DAT_00a66db8 = 0;
            }
        }
        if (static_cast<int8_t>(self->Flag1fac) < 0 || self->MatPtr1fa8 != 0x00a66d78u) {
            self->MatPtr1fa8 = 0x00a66d78u;
            self->Flag1fac = 1;
        }
        float m[16];
        for (int i = 0; i < 16; i++) {
            reinterpret_cast<uint32_t*>(m)[i] = 0;
        }
        m[0] = 1.0f;
        m[5] = 1.0f;
        m[10] = 1.0f;
        m[15] = 1.0f;
        for (int i = 0; i < 16; i++) {
            self->Mat2018[i] = reinterpret_cast<uint32_t*>(m)[i];
        }
        {
            uint32_t a[3] = { devp, 0x100, reinterpret_cast<uint32_t>(m) };
            VCALL_004bb8b0(c, 0x94, a, 3);
            uint32_t a2[2] = { devp, 0x212 };
            VCALL_004bb8b0(c, 0x130, a2, 2);
        }
    }
    if (DAT_00a67645 == 0) {
        {
            uint32_t a[3] = { devp, 0, 0 };
            if (static_cast<int32_t>(VCALL_004bb8b0(c, 0xb8, a, 3)) >= 0) {
                self->Clip0534 = 0;
            }
            uint32_t a1[3] = { devp, 1, 1 };
            if (static_cast<int32_t>(VCALL_004bb8b0(c, 0xb8, a1, 3)) >= 0) {
                self->Clip1538 = 1;
            }
        }
        TSS_004bb8b0(c, selfp, 0, 0xb, 0);
        TSS_004bb8b0(c, selfp, 0, 1, 4);
        TSS_004bb8b0(c, selfp, 0, 2, 2);
        TSS_004bb8b0(c, selfp, 0, 3, 0);
        TSS_004bb8b0(c, selfp, 0, 4, 2);
        TSS_004bb8b0(c, selfp, 0, 5, 2);
        TSS_004bb8b0(c, selfp, 0, 6, 1);
        TSS_004bb8b0(c, selfp, 0, 0xd, 1);
        TSS_004bb8b0(c, selfp, 0, 0xe, 1);
        QRS_004bb8b0(c, selfp, 0x80, 0);
        QRS_004bb8b0(c, selfp, 0x81, 0);
        TSS_004bb8b0(c, selfp, 1, 0xb, 1);
        TSS_004bb8b0(c, selfp, 1, 2, 2);
        TSS_004bb8b0(c, selfp, 1, 1, DAT_009fa96c == 0 ? 7u : 5u);
        TSS_004bb8b0(c, selfp, 1, 3, 1);
        TSS_004bb8b0(c, selfp, 1, 5, 2);
        TSS_004bb8b0(c, selfp, 1, 4, 3);
        TSS_004bb8b0(c, selfp, 1, 6, 1);
        TSS_004bb8b0(c, selfp, 1, 0xd, 1);
        TSS_004bb8b0(c, selfp, 1, 0xe, 1);
        TSS_004bb8b0(c, selfp, 2, 1, 1);
        TSS_004bb8b0(c, selfp, 2, 4, 1);
        TSS_004bb8b0(c, selfp, 0, 0x18, 0);
        TSS_004bb8b0(c, selfp, 1, 0x18, 0);
        return;
    }
    if (mode == 0) {
        TSP_004bb8b0(c, selfp, 0, 0x12, 0x00a66d08);
        TSP_004bb8b0(c, selfp, 1, 0x12, 0x00a66dbc);
        TSS_004bb8b0(c, selfp, 0, 0x12, 2);
        TSS_004bb8b0(c, selfp, 1, 0x12, 2);
        QRS_004bb8b0(c, selfp, 0x1c, 1);
        if ((DAT_00a66dc0 & 2) == 0) {
            DAT_00a66dc0 = static_cast<uint8_t>(DAT_00a66dc0 | 2);
            uint32_t aa[1] = { 0x004bc8a0u };
            gp4::call_regs_cdecl(0x005daa79, c, aa);
        }
        if ((DAT_00a66dc0 & 4) == 0) {
            DAT_00a66dc0 = static_cast<uint8_t>(DAT_00a66dc0 | 4);
            uint32_t aa[1] = { 0x004bc890u };
            gp4::call_regs_cdecl(0x005daa79, c, aa);
        }
        const int32_t cam = DAT_00a4df50;
        float* camRec = DAT_00a66d10 + cam * 3;
        float slotv = 1.0f;
        camRec[0] = 0.0f;
        camRec[1] = 0.0f;
        camRec[2] = 0.0f;
        if (allCars == 0) {
            uint8_t** cars = DAT_00a51fd8;
            float* rec = GP4_ARRAY(float, 0x00a66af0);
            for (int i = 0; i < 22; i++) {
                uint8_t* car = cars[i];
                const float px = GP4_FIELD(float, car, 0x364);
                const float py = GP4_FIELD(float, car, 0x368);
                const float pz = GP4_FIELD(float, car, 0x36c);
                const float dx = px - rec[-2];
                const float dy = py - rec[-1];
                const float dz = pz - rec[0];
                rec[1] = dx;
                rec[2] = dy;
                rec[3] = dz;
                rec[-2] = px;
                rec[-1] = py;
                rec[0] = pz;
                rec += 6;
            }
        }
        if (DAT_00a6e21c != 0x80) {
            const uint32_t view = GP4_ARRAY(uint32_t, 0x00a5110c)[cam];
            const float* diff = DAT_00a66af4 + view * 6;
            camRec[0] = diff[0];
            camRec[1] = diff[1];
            camRec[2] = diff[2];
            const Ext dx = ext_f32(camRec[0]);
            const Ext dy = ext_f32(camRec[1]);
            const Ext dz = ext_f32(camRec[2]);
            const Ext sum = dx * dx + dy * dy + dz * dz;
            slotv = narrow_f32(ext_f32(DAT_005f065c) * sum + ext_f32(DAT_005f0428));
            Ext scale;
            if ((fcom(sum, ext_f32(DAT_005f0420)) & 0x4100) != 0) {
                scale = ext_f32(DAT_005f0428);
            } else {
                scale = ext_f32(DAT_005f0428) / fsqrt(sum);
            }
            camRec[0] = narrow_f32(scale * dx);
            camRec[1] = narrow_f32(scale * dy);
            camRec[2] = narrow_f32(scale * dz);
        }
        {
            uint8_t* cam8 = reinterpret_cast<uint8_t*>(DAT_00a53348);
            DAT_00a66cf8 = -GP4_FIELD(float, cam8, 0x54);
            DAT_00a66cfc = -GP4_FIELD(float, cam8, 0x58);
            DAT_00a66d00 = -GP4_FIELD(float, cam8, 0x5c);
            uint32_t a[2] = { 0x00a66cf8u, 0x00a66cf8u };
            gp4_call_regs_stdcall(0x0055bad9, &c, a, 2);
        }
        if (DAT_009fa9ec != 0) {
            TSP_004bb8b0(c, selfp, 0, 0x13, 0x00a67640);
        }
        const Ext d = ext_f32(slotv) - ext_f32(DAT_005f0428);
        const uint16_t sw = fcom(ext_f32(DAT_005f065c), d);
        const uint32_t mb = (sw >> 8) & 5;
        const Ext w = (mb == 0 || mb == 5) ? d : ext_f32(DAT_005f065c);
        const float fvar10 = narrow_f32(w - ext_f32(DAT_005f0428));
        uint8_t* rec = nullptr;
        if (DAT_00a6763c != -1) {
            rec = *reinterpret_cast<uint8_t**>(self->Parent04 + 0x24) +
                  static_cast<uint32_t>(DAT_00a6763c) * 0x4c;
        }
        const uint32_t cnt = rec[8];
        uint32_t sel = static_cast<uint32_t>(
            Ftol_004bb8b0(ext_i64(static_cast<int64_t>(cnt)) * d * ext_f32(DAT_005f07b4)));
        if (cnt - 1 < sel) {
            sel = cnt - 1;
        }
        TSS_004bb8b0(c, selfp, 0, 0x14, sel);
        if (DAT_009fa9ec != 0) {
            TSS_004bb8b0(c, selfp, 0, 0x13, U32_004bb8b0(fvar10));
        }
        float M[16];
        for (int i = 0; i < 16; i++) {
            reinterpret_cast<uint32_t*>(M)[i] = self->Mat2420[i];
        }
        float Amat[16];
        {
            uint32_t a[4] = { reinterpret_cast<uint32_t>(Amat), 0x3f000000, 0x3f000000, 0xbf000000 };
            gp4_call_regs_stdcall(0x0055ccbb, &c, a, 4);
        }
        {
            uint32_t a[3] = { reinterpret_cast<uint32_t>(M), reinterpret_cast<uint32_t>(M),
                              reinterpret_cast<uint32_t>(Amat) };
            gp4_call_regs_stdcall(0x0055c3ee, &c, a, 3);
        }
        const float angle = narrow_f32(fpatan(ext_f32(camRec[0]), ext_f32(camRec[2])));
        float R1[16];
        {
            uint32_t a[2] = { reinterpret_cast<uint32_t>(R1), U32_004bb8b0(angle) };
            gp4_call_regs_stdcall(0x0055ce65, &c, a, 2);
        }
        float R2[16];
        const float nangle = -angle;
        {
            uint32_t a[2] = { reinterpret_cast<uint32_t>(R2), U32_004bb8b0(nangle) };
            gp4_call_regs_stdcall(0x0055ce65, &c, a, 2);
        }
        float Tn[16];
        const float nm12 = -M[12];
        const float nm13 = -M[13];
        const float nm14 = -M[14];
        {
            uint32_t a[4] = { reinterpret_cast<uint32_t>(Tn), U32_004bb8b0(nm12),
                              U32_004bb8b0(nm13), U32_004bb8b0(nm14) };
            gp4_call_regs_stdcall(0x0055cd4b, &c, a, 4);
        }
        float Tp[16];
        {
            uint32_t a[4] = { reinterpret_cast<uint32_t>(Tp), U32_004bb8b0(M[12]),
                              U32_004bb8b0(M[13]), U32_004bb8b0(M[14]) };
            gp4_call_regs_stdcall(0x0055cd4b, &c, a, 4);
        }
        float S[16];
        const float inv = narrow_f32(ext_f32(DAT_005f0428) / ext_f32(slotv));
        {
            uint32_t a[4] = { reinterpret_cast<uint32_t>(S), 0x3f800000, 0x3f800000,
                              U32_004bb8b0(inv) };
            gp4_call_regs_stdcall(0x0055ccbb, &c, a, 4);
        }
        {
            uint32_t a[3] = { reinterpret_cast<uint32_t>(Tn), reinterpret_cast<uint32_t>(Tn),
                              reinterpret_cast<uint32_t>(R1) };
            gp4_call_regs_stdcall(0x0055c3ee, &c, a, 3);
        }
        {
            uint32_t a[3] = { reinterpret_cast<uint32_t>(S), reinterpret_cast<uint32_t>(Tn),
                              reinterpret_cast<uint32_t>(S) };
            gp4_call_regs_stdcall(0x0055c3ee, &c, a, 3);
        }
        {
            uint32_t a[3] = { reinterpret_cast<uint32_t>(S), reinterpret_cast<uint32_t>(S),
                              reinterpret_cast<uint32_t>(R2) };
            gp4_call_regs_stdcall(0x0055c3ee, &c, a, 3);
        }
        {
            uint32_t a[3] = { reinterpret_cast<uint32_t>(S), reinterpret_cast<uint32_t>(S),
                              reinterpret_cast<uint32_t>(Tp) };
            gp4_call_regs_stdcall(0x0055c3ee, &c, a, 3);
        }
        {
            uint32_t a[3] = { reinterpret_cast<uint32_t>(M), reinterpret_cast<uint32_t>(M),
                              reinterpret_cast<uint32_t>(S) };
            gp4_call_regs_stdcall(0x0055c3ee, &c, a, 3);
        }
        float D[16];
        D[0] = M[0];   D[1] = M[2];   D[2] = M[1];   D[3] = M[3];
        D[4] = M[4];   D[5] = M[6];   D[6] = M[5];   D[7] = M[7];
        D[8] = M[8];   D[9] = M[10];  D[10] = M[9];  D[11] = M[11];
        D[12] = M[12]; D[13] = M[14]; D[14] = M[13]; D[15] = M[15];
        {
            uint32_t a[3] = { devp, 0x10, reinterpret_cast<uint32_t>(D) };
            VCALL_004bb8b0(c, 0x94, a, 3);
        }
        TSS_004bb8b0(c, selfp, 0, 0xb, 0x20000);
        TSS_004bb8b0(c, selfp, 0, 0x18, 2);
        {
            uint32_t vec[3] = { U32_004bb8b0(DAT_00a66cf8), U32_004bb8b0(DAT_00a66cfc),
                                U32_004bb8b0(DAT_00a66d00) };
            uint32_t a[2] = { reinterpret_cast<uint32_t>(vec), 0x3f800000 };
            c.ecx = reinterpret_cast<uint32_t>(self->Parent04);
            gp4_call_regs_stdcall(0x00451580, &c, a, 2);
            QRS_004bb8b0(c, selfp, 0x3c, c.eax);
        }
        QRS_004bb8b0(c, selfp, 0x8f, 1);
        TSS_004bb8b0(c, selfp, 0, 1, 0x18);
        TSS_004bb8b0(c, selfp, 0, 2, 2);
        TSS_004bb8b0(c, selfp, 0, 3, 3);
        TSS_004bb8b0(c, selfp, 0, 4, 3);
        TSS_004bb8b0(c, selfp, 0, 6, 3);
        TSS_004bb8b0(c, selfp, 0, 5, 2);
        TSS_004bb8b0(c, selfp, 1, 0xb, 0);
        TSS_004bb8b0(c, selfp, 1, 1, 4);
        TSS_004bb8b0(c, selfp, 1, 2, 2);
        TSS_004bb8b0(c, selfp, 1, 3, 1);
        TSS_004bb8b0(c, selfp, 1, 4, 2);
        TSS_004bb8b0(c, selfp, 1, 5, 2);
        TSS_004bb8b0(c, selfp, 1, 6, 1);
        TSS_004bb8b0(c, selfp, 0, 0xd, 1);
        TSS_004bb8b0(c, selfp, 0, 0xe, 1);
        QRS_004bb8b0(c, selfp, 0x80, 0);
        TSS_004bb8b0(c, selfp, 1, 0xd, 1);
        TSS_004bb8b0(c, selfp, 1, 0xe, 1);
        QRS_004bb8b0(c, selfp, 0x81, 0);
        TSS_004bb8b0(c, selfp, 2, 1, 1);
        TSS_004bb8b0(c, selfp, 2, 4, 1);
        return;
    }
    if (mode == 1) {
        QRS_004bb8b0(c, selfp, 7, 1);
        QRS_004bb8b0(c, selfp, 0xe, 0);
        QRS_004bb8b0(c, selfp, 0x17, 4);
        QRS_004bb8b0(c, selfp, 0x1c, 0);
        QRS_004bb8b0(c, selfp, 0x1b, 1);
        QRS_004bb8b0(c, selfp, 0x13, 2);
        QRS_004bb8b0(c, selfp, 0x14, 2);
        DAT_00a66cf8 = (DAT_00a66cf8 - DAT_00a53294) * DAT_005f0424;
        DAT_00a66d00 = (DAT_00a66d00 - DAT_00a5329c) * DAT_005f0424;
        DAT_00a66cfc = (DAT_00a66cfc - DAT_00a53298) * DAT_005f0424;
        {
            uint32_t a[2] = { 0x00a66cf8u, 0x00a66cf8u };
            gp4_call_regs_stdcall(0x0055bad9, &c, a, 2);
        }
        const Ext g = FpThunk_004bb8b0(0x005da930, ext_f32(DAT_00a66cfc));
        const float gf = narrow_f32(fchs(fchs(g)));
        const Ext h = FpThunk_004bb8b0(0x005ddab0, ext_f32(DAT_00a66cf8));
        const float hf = narrow_f32(fchs(fchs(h)));
        float D2[16];
        {
            uint32_t a[4] = { reinterpret_cast<uint32_t>(D2), U32_004bb8b0(hf),
                              U32_004bb8b0(gf), 0 };
            gp4_call_regs_stdcall(0x0055d1c9, &c, a, 4);
        }
        float M2[16];
        for (int i = 0; i < 16; i++) {
            reinterpret_cast<uint32_t*>(M2)[i] = self->Mat2420[i];
        }
        reinterpret_cast<uint32_t*>(M2)[12] = 0;
        reinterpret_cast<uint32_t*>(M2)[13] = 0;
        reinterpret_cast<uint32_t*>(M2)[14] = 0;
        {
            uint32_t a[3] = { reinterpret_cast<uint32_t>(M2), reinterpret_cast<uint32_t>(M2),
                              reinterpret_cast<uint32_t>(D2) };
            gp4_call_regs_stdcall(0x0055c3ee, &c, a, 3);
        }
        TSS_004bb8b0(c, selfp, 1, 0xb, 0x10001);
        gp4::call_regs(0x004a19c0, c);
        uint32_t v2 = 0;
        if (static_cast<int32_t>(c.eax) != -1) {
            v2 = *reinterpret_cast<uint32_t*>(
                *reinterpret_cast<uint32_t*>(self->Parent04 + 0x24) + 0x38 +
                c.eax * 0x4c);
        }
        if (static_cast<int8_t>(self->Flags1f9c[1]) < 0 ||
            self->Slots1f7c[1] != static_cast<int32_t>(v2)) {
            self->Slots1f7c[1] = static_cast<int32_t>(v2);
            self->Flags1f9c[1] = 1;
            self->Dirty1fa4 = 1;
        }
        float N[16];
        for (int i = 0; i < 16; i++) {
            reinterpret_cast<uint32_t*>(N)[i] = 0;
        }
        N[0] = 0.5f;
        N[9] = -0.5f;
        N[10] = 1.0f;
        N[12] = 0.5f;
        N[13] = 0.5f;
        N[15] = 1.0f;
        {
            uint32_t a[3] = { reinterpret_cast<uint32_t>(N), reinterpret_cast<uint32_t>(M2),
                              reinterpret_cast<uint32_t>(N) };
            gp4_call_regs_stdcall(0x0055c3ee, &c, a, 3);
        }
        {
            uint32_t a[3] = { devp, 0x11, reinterpret_cast<uint32_t>(N) };
            VCALL_004bb8b0(c, 0x94, a, 3);
        }
        QRS_004bb8b0(c, selfp, 0x8e, 1);
        TSS_004bb8b0(c, selfp, 1, 0x18, 2);
        QRS_004bb8b0(c, selfp, 0x81, 0);
        TSS_004bb8b0(c, selfp, 1, 0xd, 3);
        TSS_004bb8b0(c, selfp, 1, 0xe, 3);
        TSS_004bb8b0(c, selfp, 1, 0x19, 3);
        QRS_004bb8b0(c, selfp, 0x3c, 0);
        TSS_004bb8b0(c, selfp, 0, 1, 2);
        TSS_004bb8b0(c, selfp, 0, 2, 2);
        TSS_004bb8b0(c, selfp, 0, 3, 3);
        TSS_004bb8b0(c, selfp, 0, 4, 3);
        TSS_004bb8b0(c, selfp, 0, 6, 3);
        TSS_004bb8b0(c, selfp, 0, 5, 2);
        TSS_004bb8b0(c, selfp, 1, 2, 2);
        TSS_004bb8b0(c, selfp, 1, 1, 0x18);
        TSS_004bb8b0(c, selfp, 1, 3, 1);
        TSS_004bb8b0(c, selfp, 1, 6, 1);
        TSS_004bb8b0(c, selfp, 1, 4, 3);
        TSS_004bb8b0(c, selfp, 1, 5, 2);
        if (static_cast<int8_t>(self->Flags1f9c[2]) < 0 || self->Slots1f7c[2] != 0) {
            self->Slots1f7c[2] = 0;
            self->Flags1f9c[2] = 1;
            self->Dirty1fa4 = 1;
        }
        TSS_004bb8b0(c, selfp, 2, 1, 1);
        TSS_004bb8b0(c, selfp, 2, 4, 1);
    }
}
// FUNCTION: GP4 0x004bb8b0
void __cdecl FUN_004bb8b0(Self_004bb8b0* self, int32_t allCars, int32_t mode) {
    Args_004bb8b0 in = { self, allCars, mode };
    Body_004bb8b0(in);
}
GP4_IMPL(0x004bb8b0, FUN_004bb8b0,
         "cdecl(ptr[0x2468]:{0x4:ptr[0x28]:{0x24:ptr[0x6c0]:{0x8*22/0x4c:u8, 0x38*22/0x4c:i32[0..3]}}, 0x8:ptr[16]:com=IDirect3DDevice8, 0x1f7c*4/4:i32[0..3], 0x1f9c*4/1:u8{0x80,0,1}, 0x1fa8:u32{=0x00a66d78,0}, 0x1fac:u8{0x80,0,1}, 0x2420*16/4:f32}, i32{=0,1}, i32{=0,1,2}) -> void; gfields={0x0065e3d4:i32[0..3], 0x00a4df50:i32[0..3], 0x00a5110c*4/4:u32[0..21], 0x00a6763c:i32[0..21], 0x00a66d40:i32[-1..21], 0x00a67645:u8{=0,1}, 0x00a67644:u8{=0,1}, 0x00a6e21c:u8{=0x80,0}, 0x009fa968:i32{0,1}, 0x009fa9ec:u32{0,1}, 0x009fa96c:u32{0,1}, 0x00a66dc0:u8{0,1,2,4,7}, 0x00a53348:ptr[0x100]:{*bytes, 0x4:ptr[0x2200]:{*bytes, 0x8:ptr[16]:com=IDirect3DDevice8}, 0x18:f32, 0x1c:f32, 0x20:f32, 0x54:f32, 0x58:f32, 0x5c:f32}, 0x00a53a70:f32, 0x00a53294:f32, 0x00a53298:f32, 0x00a5329c:f32, 0x00a66ae8*132/4:f32, 0x00a66cf8:f32, 0x00a66cfc:f32, 0x00a66d00:f32, 0x00a51fd8*22/4:ptr[0x374]:{0x364:f32, 0x368:f32, 0x36c:f32}}")

// Retried with deterministic callee-frame residue and the current COM import trace.

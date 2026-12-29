#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct FlagPostRecord {
    uint8_t Active00;
    uint8_t Unknown01;
    uint8_t Field02;
    uint8_t Field03;
    uint8_t Flag04;
    uint8_t Flag05;
    uint8_t Unknown06[6];
    float Field0c;
    float Field10;
    uint32_t Segment14;
    float Field18;
    float Field1c;
    float Field20;
    float Field24;
};
#pragma pack(pop)

#define g_aFlagPostRecords GP4_ARRAY(FlagPostRecord, 0x00a96288)

#define DAT_005f0a38 GP4_GLOBAL(float, 0x005f0a38)
#define DAT_005f0f90 GP4_GLOBAL(float, 0x005f0f90)
#define DAT_005f0f8c GP4_GLOBAL(float, 0x005f0f8c)
#define DAT_005f082c GP4_GLOBAL(float, 0x005f082c)

static __forceinline bool AboveLimit(gp4::x87::Ext v) {
    return (gp4::x87::fcom(v, gp4::x87::ext_f32(DAT_005f0f90)) & 0x4100) == 0;
}

static __declspec(noinline) void Body_004e7b00(int index, uint32_t packed, uint32_t angleA,
                                               uint32_t angleB, uint32_t segment,
                                               float* outV1, float* outW) {
    using gp4::x87::Ext;
    FlagPostRecord* rec = &g_aFlagPostRecords[index];

    rec->Field03 = static_cast<uint8_t>(packed >> 8);
    rec->Field02 = static_cast<uint8_t>(packed);
    rec->Flag04 = static_cast<int8_t>(packed >> 16) < 0;
    rec->Flag05 = static_cast<int8_t>(packed >> 24) < 0;

    Ext a = gp4::x87::ext_i64(static_cast<int64_t>(static_cast<uint64_t>(angleA))) * gp4::x87::ext_f32(DAT_005f0a38);
    Ext b = gp4::x87::ext_i64(static_cast<int64_t>(static_cast<uint64_t>(angleB))) * gp4::x87::ext_f32(DAT_005f0a38);
    if (AboveLimit(a)) a = a - gp4::x87::ext_f32(DAT_005f0f8c);
    if (AboveLimit(b)) b = b - gp4::x87::ext_f32(DAT_005f0f8c);
    a = a * gp4::x87::ext_f32(DAT_005f082c);
    rec->Segment14 = segment;
    GP4_GLOBAL(uint32_t, 0x00a69878) = segment;
    rec->Field0c = gp4::x87::narrow_f32(a);
    rec->Field10 = gp4::x87::narrow_f32(b * gp4::x87::ext_f32(DAT_005f082c));

    gp4::cdecl_<0x0051fa3b, void>();

    Ext c = gp4::x87::ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a6987c)))) * gp4::x87::ext_f32(DAT_005f0a38);
    Ext d = gp4::x87::ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a69880)))) * gp4::x87::ext_f32(DAT_005f0a38);
    if (AboveLimit(c)) c = c - gp4::x87::ext_f32(DAT_005f0f8c);
    if (AboveLimit(d)) d = d - gp4::x87::ext_f32(DAT_005f0f8c);
    const Ext x = c * gp4::x87::ext_f32(DAT_005f082c);
    const float v1 = gp4::x87::narrow_f32(d * gp4::x87::ext_f32(DAT_005f082c));

    Ext e = gp4::x87::ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a69884)))) * gp4::x87::ext_f32(DAT_005f0a38);
    float f = gp4::x87::narrow_f32(gp4::x87::ext_i64(static_cast<int64_t>(static_cast<uint64_t>(GP4_GLOBAL(uint32_t, 0x00a69888)))) * gp4::x87::ext_f32(DAT_005f0a38));
    if (AboveLimit(e)) e = e - gp4::x87::ext_f32(DAT_005f0f8c);
    if (AboveLimit(gp4::x87::ext_f32(f))) f = gp4::x87::narrow_f32(gp4::x87::ext_f32(f) - gp4::x87::ext_f32(DAT_005f0f8c));
    e = e * gp4::x87::ext_f32(DAT_005f082c);
    const float w = gp4::x87::narrow_f32(gp4::x87::ext_f32(f) * gp4::x87::ext_f32(DAT_005f082c));

    const float eFinal = gp4::x87::narrow_f32(e);
    rec->Active00 = 1;
    if (rec->Flag04 != 0) {
        rec->Field20 = eFinal;
        rec->Field18 = gp4::x87::narrow_f32(x);
        rec->Field1c = v1;
        rec->Field24 = w;
    } else {
        rec->Field18 = eFinal;
        rec->Field20 = gp4::x87::narrow_f32(x);
        rec->Field24 = v1;
        rec->Field1c = w;
    }
    *outV1 = v1;
    *outW = w;
}

// FUNCTION: GP4 0x004e7b00
void __cdecl MarshalCrew_ConvertFlagPostRecord(gp4::Regs* r) {
    (void)r;
    const int index = GP4_REGS_ARG(0, int);
    const uint32_t packed = GP4_REGS_ARG(1, uint32_t);
    const uint32_t angleA = GP4_REGS_ARG(2, uint32_t);
    const uint32_t angleB = GP4_REGS_ARG(3, uint32_t);
    const uint32_t segment = GP4_REGS_ARG(4, uint32_t);
    float v1 = 0.0f;
    float w = 0.0f;
    Body_004e7b00(index, packed, angleA, angleB, segment, &v1, &w);
    GP4_WRITE_REGS_ARG(1, float, v1);
    GP4_WRITE_REGS_ARG(2, float, w);
}
GP4_IMPL(0x004e7b00, MarshalCrew_ConvertFlagPostRecord,
         "regs(arg0:i32[0..15], arg1:u32, arg2:u32, arg3:u32, "
         "arg4:ptr[0x130]:{*bytes, 0x118:u32, 0x11c:u32, 0x120:u32, 0x124:u32}) -> ()")

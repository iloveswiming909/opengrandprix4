#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005c3730 {
    int32_t  Tag00;          // record kind 1..11, selects which fields the stream carries
    int32_t  Value04;        // trunc(Float0c * scale + bias)
    int32_t  Value08;        // trunc((Float10 + Float0c) * scale + bias)
    float    Float0c;
    float    Float10;
    uint8_t  Unknown14[0xc];
    uint8_t  Byte20;         // only in file version >= 0x452
    uint8_t  Unknown21[3];
    int32_t  Value24;
    int32_t  Value28;
    int32_t  Value2c;        // Value28 byte 2
    int32_t  Value30;        // Value28 byte 1
    int32_t  Value34;        // Value28 byte 0
    int32_t  Value38;        // Value28 byte 3
    uint8_t  Unknown3c[0x1c];
    int32_t  Value58;
    int32_t  Value5c;
    uint8_t  Unknown60[0x10];
    int32_t  Value70;
    int32_t  Value74;
    uint8_t  Unknown78[0x10];
    int32_t  Value88;
    uint8_t  Unknown8c[4];
    int32_t  Value90;
    uint8_t  Unknown94[4];
    int32_t  Value98;
    int32_t  Value9c;
    int32_t  Valuea0;
    uint8_t  Unknowna4[8];
    int32_t  Valueac;
    int32_t  Valueb0;
    uint8_t  Unknownb4[8];
    int32_t  Valuebc;
    int32_t  Valuec0;
    int32_t  Valuec4;
    int32_t  Valuec8;
    uint8_t  Unknowncc[8];
    int32_t  Valued4;
    int32_t  Valued8;
    float    Floatdc;
};
#pragma pack(pop)

#define DAT_005fa12c GP4_GLOBAL(float, 0x005fa12c)
#define DAT_005fa1f0 GP4_GLOBAL(float, 0x005fa1f0)
#define DAT_005fa1f4 GP4_GLOBAL(float, 0x005fa1f4)
#define DAT_005fa1fc GP4_GLOBAL(float, 0x005fa1fc)
#define DAT_005fa200 GP4_GLOBAL(float, 0x005fa200)
#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)

static void ReadField(void* dest, int32_t size, int32_t count, int32_t handle) {
    gp4::Regs r{};
    gp4::call_regs_cdecl(0x005c2890, r,
        {reinterpret_cast<uint32_t>(dest), static_cast<uint32_t>(size),
         static_cast<uint32_t>(count), static_cast<uint32_t>(handle)});
}

static int32_t StreamFtol(const gp4::x87::Ext& v) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_nMenuGpm_FileVersion.
// FUNCTION: GP4 0x005c3730
void __fastcall Menu_ReadElementRecord(Unknown_005c3730* self, void* /*edx*/, int32_t handle) {
    ReadField(&self->Tag00, 4, 1, handle);
    ReadField(&self->Float0c, 4, 1, handle);
    ReadField(&self->Float10, 4, 1, handle);
    if (g_nMenuGpm_FileVersion >= 0x452)
        ReadField(&self->Byte20, 1, 1, handle);
    self->Value04 = StreamFtol(gp4::x87::ext_f32(self->Float0c) * gp4::x87::ext_f32(DAT_005fa200)
                               + gp4::x87::ext_f32(DAT_005fa1fc));
    self->Value08 = StreamFtol((gp4::x87::ext_f32(self->Float10) + gp4::x87::ext_f32(self->Float0c))
                               * gp4::x87::ext_f32(DAT_005fa200) + gp4::x87::ext_f32(DAT_005fa1fc));
    switch (self->Tag00) {
    case 1: {
        ReadField(&self->Value28, 4, 1, handle);
        if (g_nMenuGpm_FileVersion >= 0x3f3)
            ReadField(&self->Value24, 4, 1, handle);
        const uint32_t packed = static_cast<uint32_t>(self->Value28);
        self->Value2c = (packed >> 16) & 0xff;
        self->Value30 = (packed >> 8) & 0xff;
        self->Value34 = packed & 0xff;
        self->Value38 = packed >> 24;
        break;
    }
    case 2:
        ReadField(&self->Value58, 4, 1, handle);
        ReadField(&self->Value5c, 4, 1, handle);
        if (g_nMenuGpm_FileVersion >= 0x3eb && g_nMenuGpm_FileVersion < 0x3f5) {
            uint32_t skip1, skip2;
            ReadField(&skip1, 4, 1, handle);
            ReadField(&skip2, 4, 1, handle);
        }
        break;
    case 3:
        ReadField(&self->Value98, 4, 1, handle);
        ReadField(&self->Value88, 4, 1, handle);
        break;
    case 4:
    case 5:
        ReadField(&self->Value98, 4, 1, handle);
        ReadField(&self->Value90, 4, 1, handle);
        break;
    case 6:
        ReadField(&self->Value70, 4, 1, handle);
        ReadField(&self->Value74, 4, 1, handle);
        break;
    case 7:
        ReadField(&self->Value9c, 4, 1, handle);
        break;
    case 8:
        ReadField(&self->Valuea0, 4, 1, handle);
        break;
    case 9:
        ReadField(&self->Valueac, 4, 1, handle);
        ReadField(&self->Valueb0, 4, 1, handle);
        break;
    case 10:
        ReadField(&self->Valuec0, 4, 1, handle);
        ReadField(&self->Valuebc, 4, 1, handle);
        if (g_nMenuGpm_FileVersion >= 0x428)
            ReadField(&self->Valuec4, 4, 1, handle);
        if (g_nMenuGpm_FileVersion >= 0x429)
            ReadField(&self->Valuec8, 4, 1, handle);
        break;
    case 11:
        ReadField(&self->Valued4, 4, 1, handle);
        ReadField(&self->Valued8, 4, 1, handle);
        if (self->Tag00 == 11) {
            const gp4::x87::Ext f = gp4::x87::ext_i32(self->Valued8);
            self->Floatdc = gp4::x87::narrow_f32(
                self->Valued4 == 8
                    ? f * gp4::x87::ext_f32(DAT_005fa12c)
                    : f * gp4::x87::ext_f32(DAT_005fa1f4) * gp4::x87::ext_f32(DAT_005fa1f0));
        }
        break;
    }
}
GP4_IMPL(0x005c3730, Menu_ReadElementRecord, "thiscall(ptr[0x100]:bytes, i32[0..3]) -> void; gfields={0x00b4771b*4/1:u8{=0,0,1}, 0x00b476b0*4/4:i32[0x40..0x100], 0x00b476d0*4/4:i32[0..0x40], 0x00b47670*4/4:ptr[0x1000]:{*bytes,0:i32{=0,1,2,3,4,5,6,7,8,9,10,11,12},4:f32,8:f32,12:i32{=0,8,9}}, 0x00b2ec24:i32{=0,0x3ea,0x3eb,0x3f2,0x3f3,0x3f4,0x3f5,0x427,0x428,0x429,0x451,0x452,0x500}}")

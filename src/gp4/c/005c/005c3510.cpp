#include <gp4/gp4.h>

#pragma pack(push, 1)
// Stream record; +0x00 is the record kind (1..11) that selects the fields carried.
struct Unknown_005c3510 {
    int32_t Tag00;
    uint8_t Unknown04[8];
    int32_t Value0c;
    int32_t Value10;
    uint8_t Unknown14[0xc];
    uint8_t Byte20;
    uint8_t Unknown21[3];
    int32_t Value24;
    int32_t Value28;
    uint8_t Unknown2c[0x2c];
    int32_t Value58;
    int32_t Value5c;
    uint8_t Unknown60[0x10];
    int32_t Value70;
    int32_t Value74;
    uint8_t Unknown78[0x10];
    int32_t Value88;
    uint8_t Unknown8c[4];
    int32_t Value90;
    uint8_t Unknown94[4];
    int32_t Value98;
    int32_t Value9c;
    int32_t Valuea0;
    uint8_t Unknowna4[8];
    int32_t Valueac;
    int32_t Valueb0;
    uint8_t Unknownb4[8];
    int32_t Valuebc;
    int32_t Valuec0;
    int32_t Valuec4;
    int32_t Valuec8;
    uint8_t Unknowncc[8];
    int32_t Valued4;
    int32_t Valued8;
};
#pragma pack(pop)

static __forceinline void Field(void* field, int size, int stream)
{
    gp4::cdecl_<0x005c2910, int>(field, size, 1, stream);
}

// FUNCTION: GP4 0x005c3510
void __fastcall FUN_005c3510(Unknown_005c3510* self, void* /*edx*/, int stream)
{
    Field(&self->Tag00, 4, stream);
    Field(&self->Value0c, 4, stream);
    Field(&self->Value10, 4, stream);
    Field(&self->Byte20, 1, stream);
    switch (self->Tag00) {
    case 1:
        Field(&self->Value28, 4, stream);
        Field(&self->Value24, 4, stream);
        break;
    case 2:
        Field(&self->Value58, 4, stream);
        Field(&self->Value5c, 4, stream);
        break;
    case 6:
        Field(&self->Value70, 4, stream);
        Field(&self->Value74, 4, stream);
        break;
    case 3:
        Field(&self->Value98, 4, stream);
        Field(&self->Value88, 4, stream);
        break;
    case 4:
    case 5:
        Field(&self->Value98, 4, stream);
        Field(&self->Value90, 4, stream);
        break;
    case 7:
        Field(&self->Value9c, 4, stream);
        break;
    case 8:
        Field(&self->Valuea0, 4, stream);
        break;
    case 9:
        Field(&self->Valueac, 4, stream);
        Field(&self->Valueb0, 4, stream);
        break;
    case 10:
        Field(&self->Valuec0, 4, stream);
        Field(&self->Valuebc, 4, stream);
        Field(&self->Valuec4, 4, stream);
        Field(&self->Valuec8, 4, stream);
        break;
    case 11:
        Field(&self->Valued4, 4, stream);
        Field(&self->Valued8, 4, stream);
        break;
    }
}
GP4_IMPL(0x005c3510, FUN_005c3510, "thiscall(ptr[0x100]:{*bytes, 0:u32[0..12]}, i32{=0,1}) -> void; gfields={0x00b476f8*2/4:ptr[0x40]:{0:ptr[0x100]:bytes, 4:i32{=0x100}, 0xc:u32{=0x10a}, 0x18:i32{=0x1000}}}")

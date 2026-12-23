#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d18a0 {
    uint8_t Unknown00[0x10];
    int32_t Type10;
    int32_t Value14;
    int32_t SubType18;
    int32_t Value1c;
    int32_t Value20;
    int32_t Value24;
    int32_t Value28;
    int32_t Value2c;
    int32_t Value30;
    uint8_t* Data34;
    int32_t Value38;
    int32_t Value3c;
    int32_t Value40;
    int32_t Value44;
    uint8_t Flag48; uint8_t Unknown49[3];
    int32_t Value4c;
    int32_t Value50;
    uint8_t Flag54; uint8_t Unknown55[3];
    int32_t Value58;
    int32_t Value5c;
    int32_t Value60;
    int32_t Value64;
    int32_t Value68;
    int32_t Value6c;
    uint8_t Flag70; uint8_t Unknown71[3];
    int32_t Value74;
    uint8_t Flag78; uint8_t Unknown79[7];
};
#pragma pack(pop)

static inline void Write(void* src, int32_t size, int32_t count, int32_t handle) {
    gp4::cdecl_<0x005c2910, int32_t>(src, size, count, handle);
}

// Writes a record to stream `handle`: the header fields, then the type-specific fields,
// then the trailing flag. Counterpart of the reader at 0x005d1ae0.
// FUNCTION: GP4 0x005d18a0
void __fastcall FUN_005d18a0(Unknown_005d18a0* self, void* /*edx*/, int32_t handle) {
    Write(&self->Type10, 4, 1, handle);
    Write(&self->Value14, 4, 1, handle);
    Write(&self->SubType18, 4, 1, handle);
    Write(&self->Value1c, 4, 1, handle);
    Write(&self->Value20, 4, 1, handle);
    switch (self->Type10) {
    case 9:
        Write(&self->Value24, 4, 1, handle);
        break;
    case 10:
        Write(&self->Value28, 4, 1, handle);
        break;
    case 0xb:
        Write(&self->Value2c, 4, 1, handle);
        Write(&self->Value30, 4, 1, handle);
        break;
    case 0xc:
    case 0x21:
        Write(self->Data34, 1, 0x40, handle);
        break;
    case 0xd:
        Write(&self->Value38, 4, 1, handle);
        Write(&self->Value3c, 4, 1, handle);
        break;
    case 0xe:
    case 0xf:
        Write(&self->Value40, 4, 1, handle);
        Write(&self->Value44, 4, 1, handle);
        Write(&self->Flag48, 1, 1, handle);
        Write(&self->Value4c, 4, 1, handle);
        break;
    case 0x10:
    case 0x13:
        Write(&self->Value60, 4, 1, handle);
        Write(&self->Value64, 4, 1, handle);
        Write(&self->Value68, 4, 1, handle);
        Write(&self->Value6c, 4, 1, handle);
        Write(&self->Flag70, 1, 1, handle);
        Write(&self->Flag78, 1, 1, handle);
        Write(&self->Value74, 4, 1, handle);
        break;
    case 0x14:
        Write(&self->Value64, 4, 1, handle);
        Write(&self->Value50, 4, 1, handle);
        break;
    case 0x20:
        switch (self->SubType18) {
        case 3:
            Write(&self->Value58, 4, 1, handle);
            break;
        case 0xd:
            Write(&self->Value5c, 4, 1, handle);
            break;
        }
        break;
    }
    Write(&self->Flag54, 1, 1, handle);
}
GP4_IMPL(0x005d18a0, FUN_005d18a0, "thiscall(ptr[0x80]:{0*0x80/1:u8, 0x10:u32{=8,9,10,0xb,0xc,0xd,0xe,0xf,0x10,0x11,0x13,0x14,0x20,0x21,0x22}, 0x18:u32{=3,0xd,0}, 0x34:ptr[0x48]:bytes}, i32[0..7]) -> void; globals=layout=crt_stream_table_00b476f8")

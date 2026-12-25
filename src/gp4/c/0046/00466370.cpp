#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00466370_Stream {
    int32_t OutType00;
    int32_t OutSize04;
    int32_t InType08;
    int32_t InStride0c;
};
struct Unknown_00466370 {
    uint8_t Unknown00[0x2c];
    Unknown_00466370_Stream Streams2c[16];
};
#pragma pack(pop)

// Converts 16 vertex streams: decodes each active element to four floats, divides them by the stream's
// four scales and encodes the result into the destination buffer.
// FUNCTION: GP4 0x00466370
void __fastcall FUN_00466370(Unknown_00466370* self, void* /*edx*/, uint8_t* src, int32_t /*unused2*/, uint8_t* dst,
                             int32_t /*unused4*/, const float* scales) {
    Unknown_00466370_Stream* s = self->Streams2c;
    const float* k = scales;
    for (int32_t n = 16; n != 0; --n, ++s, k += 4) {
        if (s->OutSize04 != 0) {
            float v[4];
            gp4::cdecl_<0x00466000, void>(v, src, s->InType08);
            v[0] = v[0] / k[0];
            v[1] = v[1] / k[1];
            v[2] = v[2] / k[2];
            v[3] = v[3] / k[3];
            gp4::cdecl_<0x00466200, void>(dst, s->OutType00, v);
            dst += s->OutSize04;
            src += s->InStride0c;
        }
    }
}
GP4_IMPL(0x00466370, FUN_00466370,
         "thiscall(ptr[0x12c]:{0x2c*16/16:u32[0..8], 0x30*16/16:u32{=0,4,8,16}, 0x34*16/16:u32[0..8], 0x38*16/16:u32{=0,4,8,16}}, ptr[0x220]:bytes, i32, ptr[0x220]:bytes, i32, ptr[0x110]:f32) -> void")

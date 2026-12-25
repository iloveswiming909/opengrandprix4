#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct LineVertex_005bc4a0 { float X; float Y; float Z; uint32_t Color; };

struct Unknown_005bc4a0 {
    int32_t Index00;
    float OriginX04;
    float OriginY08;
    uint8_t Unknown0c[0x14];
    IDirect3DVertexBuffer8* VertexBuffer;   // +0x20
    int32_t Mode24;
};
#pragma pack(pop)

// Writes the two vertices of line number Index00 into the line vertex buffer.
// FUNCTION: GP4 0x005bc4a0
int32_t __fastcall FUN_005bc4a0(Unknown_005bc4a0* self, void* /*edx*/, float x, float y, uint32_t color) {
    using namespace gp4::x87;
    uint8_t* data;
    if (self->VertexBuffer->Lock(self->Index00 << 6, 0x20, &data, 0) < 0)
        return (int32_t)0x80004005;
    LineVertex_005bc4a0 v[2];
    Ext px = ext_f32(x) - ext_f32(self->OriginX04);
    float k = narrow_f32(ext_i32(self->Mode24) * ext_f32(GP4_GLOBAL(float, 0x005fa0cc)));
    v[0].Z = 0.5f;
    v[0].Color = color;
    v[1].Z = 0.5f;
    v[1].Color = color;
    v[0].X = narrow_f32(px - ext_f32(k) / ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)));
    Ext py = ext_f32(y) - ext_f32(self->OriginY08);
    float fy = narrow_f32(py);
    v[0].Y = narrow_f32(py);
    v[1].X = narrow_f32(px);
    v[1].Y = narrow_f32(ext_f32(fy) - ext_f32(k) / ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc)));
    *reinterpret_cast<LineVertex_005bc4a0(*)[2]>(data)[0] = v[0];
    reinterpret_cast<LineVertex_005bc4a0*>(data)[1] = v[1];
    return self->VertexBuffer->Unlock();
}
GP4_IMPL(0x005bc4a0, FUN_005bc4a0,
         "thiscall(ptr[0x40]:{0:i32{=0}, 4:f32[-100..100], 8:f32[-100..100], 0x20:ptr[16]:com=IDirect3DVertexBuffer8, 0x24:i32[-10..10]}, f32[-100..100], f32[-100..100], u32) -> i32; gfields={0x009ed5b8:i32[1..2000], 0x009ed5bc:i32[1..2000]}")

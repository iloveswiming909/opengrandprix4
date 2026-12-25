#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005bc560 {
    int32_t Count00;
    float OriginX04;
    float OriginY08;
    uint8_t Unknown0c[8];
    float MaxX14;
    float MaxY18;
    uint8_t Unknown1c[4];
    IDirect3DVertexBuffer8* Buffer20;
    int32_t Width24;
};
struct Vertex_005bc560 { float X; float Y; float Z; uint32_t Color; };
#pragma pack(pop)

// Appends a point to the object's vertex buffer: one vertex for a width of 1 or less,
// otherwise a pair offset by half the width, scaled to the screen size.
// FUNCTION: GP4 0x005bc560
int32_t __fastcall FUN_005bc560(Unknown_005bc560* self, void* /*edx*/, float x, float y, uint32_t color) {
    namespace fx = gp4::x87;
    if (x > self->MaxX14) self->MaxX14 = x;
    if (y > self->MaxY18) self->MaxY18 = y;
    int32_t width = self->Width24;
    if (width > 1) {
        Vertex_005bc560 pair[2];
        fx::Ext dx = fx::ext_f32(x) - fx::ext_f32(self->OriginX04);
        float half = fx::narrow_f32(fx::ext_i32(width) * fx::ext_f32(GP4_GLOBAL(float, 0x005fa0cc)));
        pair[0].Color = color;
        pair[1].Color = color;
        pair[0].Z = 0.5f;
        pair[1].Z = 0.5f;
        pair[1].X = fx::narrow_f32(fx::ext_f32(half) / fx::ext_i32(GP4_GLOBAL(int32_t, 0x009ed5b8)) + dx);
        float dy = fx::narrow_f32(fx::ext_f32(y) - fx::ext_f32(self->OriginY08));
        pair[1].Y = dy;
        pair[0].X = fx::narrow_f32(dx);
        pair[0].Y = fx::narrow_f32(fx::ext_f32(half) / fx::ext_i32(GP4_GLOBAL(int32_t, 0x009ed5bc)) + fx::ext_f32(dy));
        Vertex_005bc560* out;
        if (self->Buffer20->Lock(self->Count00 * 0x40 + 0x20, 0x20, reinterpret_cast<uint8_t**>(&out), 0) < 0)
            return 0x80004005;
        out[0] = pair[0];
        out[1] = pair[1];
        self->Buffer20->Unlock();
        self->Count00 = self->Count00 + 1;
        return 0;
    }
    Vertex_005bc560 point;
    int32_t next = self->Count00 + 1;
    point.X = x;
    self->Count00 = next;
    point.Y = y;
    point.Z = 0.5f;
    point.Color = color;
    Vertex_005bc560* out;
    if (self->Buffer20->Lock(next * 0x10, 0x10, reinterpret_cast<uint8_t**>(&out), 0) < 0)
        return 0x80004005;
    *out = point;
    self->Buffer20->Unlock();
    return 0;
}
GP4_IMPL(0x005bc560, FUN_005bc560, "thiscall(ptr[0x40]:{0:u32{=0,1,2}, 4:f32, 8:f32, 0x14:f32, 0x18:f32, 0x20:ptr[16]:com=IDirect3DVertexBuffer8, 0x24:u32[0..5]}, f32[-1000..1000], f32[-1000..1000], u32) -> i32; gfields={0x009ed5b8:i32{=640,800,1024,3}, 0x009ed5bc:i32{=480,600,768,7}}")

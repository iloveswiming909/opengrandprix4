#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005bc720 {
    int Last00;
    uint8_t Unknown04[0x10];
    float Width14;
    float Height18;
    uint8_t Unknown1c[4];
    IDirect3DVertexBuffer8* Buffer20;
};
#pragma pack(pop)

// Stores a new size and rescales the x/y of the vertices (16 bytes each, Last00 + 1 of them)
// in the vertex buffer by new/old.
// FUNCTION: GP4 0x005bc720
void __fastcall FUN_005bc720(Unknown_005bc720* self, void* /*edx*/, float width, float height) {
    float* vertex = 0;
    float sx;
    float sy;
    if (gp4::x87::fcom(gp4::x87::ext_f32(self->Width14),
                       gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x4000)
        sx = 1.0f;
    else
        sx = width / self->Width14;
    if (gp4::x87::fcom(gp4::x87::ext_f32(self->Height18),
                       gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0c4))) & 0x4000)
        sy = 1.0f;
    else
        sy = height / self->Height18;
    self->Width14 = width;
    self->Height18 = height;
    if (self->Buffer20->Lock(0, (self->Last00 + 1) << 4, reinterpret_cast<unsigned char**>(&vertex), 0) >= 0 &&
        vertex != 0) {
        for (int i = 0; i <= self->Last00; i++) {
            vertex[0] = sx * vertex[0];
            vertex[1] = sy * vertex[1];
            vertex += 4;
        }
        self->Buffer20->Unlock();
    }
}
GP4_IMPL(0x005bc720, FUN_005bc720, "thiscall(ptr[0x40]:{0:i32[-1..3], 0x14:f32{=0.0,1.0,3.0,-7.0}, 0x18:f32{=0.0,1.0,3.0,-7.0}, 0x20:ptr[16]:com=IDirect3DVertexBuffer8}, f32[-1000..1000], f32[-1000..1000]) -> void")

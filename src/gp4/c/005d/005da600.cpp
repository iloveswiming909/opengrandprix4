#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/x87.h>

typedef void(__stdcall* OutputDebugStringA_fn)(const char*);
extern "C" void* __cdecl memcpy(void*, const void*, size_t);

#pragma pack(push, 1)
// Video overlay object: a vertex buffer at +4, quad extents, colour and UV scale.
struct VideoQuad_005da600 {
    uint8_t Unknown00[4];
    IDirect3DVertexBuffer8* Vertices04;  // +0x04
    uint8_t Unknown08[4];
    float Width0c;                      // +0x0c
    float Height10;                     // +0x10
    uint8_t Unknown14[0xc];
    uint32_t Colour20;                  // +0x20
    uint8_t Unknown24[4];
    int32_t UScaleNum28;                // +0x28
    int32_t VScaleNum2c;                // +0x2c
    int32_t UScaleDen30;                // +0x30
    int32_t VScaleDen34;                // +0x34
};
struct Vertex_005da600 {               // FVF 0x142 = XYZ|DIFFUSE|TEX1
    float x, y, z;
    uint32_t diffuse;
    float u, v;
};
#pragma pack(pop)

// Releases the old vertex buffer, creates a fresh 4-vertex quad buffer and fills it:
// a Width0c x Height10 quad in Colour20, UV scaled by the two source-size ratios.
// FUNCTION: GP4 0x005da600
int32_t __fastcall Video_RebuildQuadVertices(VideoQuad_005da600* self, void* /*edx*/) {
    if (self->Vertices04 != nullptr) {
        GP4_D3D_DEVICE->SetStreamSource(0, nullptr, 0);
        if (self->Vertices04->Release() != 0) {
            GP4_IAT(OutputDebugStringA_fn, 0x5f0290)(GP4_ARRAY(const char, 0x009edc0c));
        }
        self->Vertices04 = nullptr;
    }
    const int32_t created = GP4_D3D_DEVICE->CreateVertexBuffer(0x60, 8, 0x142, 1, &self->Vertices04);
    IDirect3DVertexBuffer8* const vb = self->Vertices04;
    if (vb == nullptr) {
        return created;
    }
    const float vScale = gp4::x87::narrow_f32(gp4::x87::ext_i32(self->VScaleNum2c) /
                                             gp4::x87::ext_i32(self->VScaleDen34));
    const float uScale = gp4::x87::narrow_f32(gp4::x87::ext_i32(self->UScaleNum28) /
                                             gp4::x87::ext_i32(self->UScaleDen30));
    const float w = self->Width0c;
    const float h = self->Height10;
    const uint32_t colour = self->Colour20;
    const Vertex_005da600 v[4] = {
        {0.0f, h,    0.5f, colour, 0.0f,   vScale},
        {0.0f, 0.0f, 0.5f, colour, 0.0f,   0.0f},
        {w,    h,    0.5f, colour, uScale, vScale},
        {w,    0.0f, 0.5f, colour, uScale, 0.0f},
    };
    uint8_t* locked;
    vb->Lock(0, 0x60, &locked, 0);
    memcpy(locked, v, 0x60);
    return vb->Unlock();
}
GP4_IMPL(0x005da600, Video_RebuildQuadVertices,
         "thiscall(ptr[0x100]:{4:nptr[16]:com=IDirect3DVertexBuffer8, 0x28:i32[1..100], "
         "0x2c:i32[1..100], 0x30:i32[1..100], 0x34:i32[1..100]}) -> i32; "
         "globals=layout=d3ddev_00b2e808; comfail=off:IDirect3DVertexBuffer8::Lock")

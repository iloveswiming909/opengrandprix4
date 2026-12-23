#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005ccc50 {
    IDirect3DVertexBuffer8* VertexBuffer0;
    uint8_t Unknown04[0x10];
    int32_t Value14;
    int32_t Value18;
    uint8_t Unknown1c[0xe4];
};
#pragma pack(pop)

// FUNCTION: GP4 0x005ccc50
int __fastcall FUN_005ccc50(Unknown_005ccc50* self, void* /*edx*/) {
    GP4_GLOBAL(int32_t, 0x009ed5bc) = self->Value14;
    GP4_GLOBAL(int32_t, 0x009ed5b8) = self->Value18;

    if (self->VertexBuffer0 != 0) {
        GP4_D3D_DEVICE->SetStreamSource(0, 0, 0);
        self->VertexBuffer0->Release();
        self->VertexBuffer0 = 0;
    }

    GP4_D3D_DEVICE->CreateVertexBuffer(0x60, 0, 0x142, 1, &self->VertexBuffer0);
    if (self->VertexBuffer0 != 0) {
        uint32_t vertices[24];
        vertices[0] = 0x00000000;
        vertices[1] = 0x3f800000;
        vertices[2] = 0x3f000000;
        vertices[3] = 0xff000000;
        vertices[4] = 0x00000000;
        vertices[5] = 0x3f800000;
        vertices[6] = 0x00000000;
        vertices[7] = 0x00000000;
        vertices[8] = 0x3f000000;
        vertices[9] = 0xff000000;
        vertices[10] = 0x00000000;
        vertices[11] = 0x00000000;
        vertices[12] = 0x3f800000;
        vertices[13] = 0x3f800000;
        vertices[14] = 0x3f000000;
        vertices[15] = 0xff000000;
        vertices[16] = 0x3f800000;
        vertices[17] = 0x3f800000;
        vertices[18] = 0x3f800000;
        vertices[19] = 0x00000000;
        vertices[20] = 0x3f000000;
        vertices[21] = 0xff000000;
        vertices[22] = 0x3f800000;
        vertices[23] = 0x00000000;

        uint8_t* locked = 0;
        self->VertexBuffer0->Lock(0, 0x60, &locked, 0);
        uint32_t* out = reinterpret_cast<uint32_t*>(locked);
        for (int i = 0; i < 24; ++i) {
            out[i] = vertices[i];
        }
        self->VertexBuffer0->Unlock();
    }
    return 0;
}
GP4_IMPL(0x005ccc50, FUN_005ccc50, "thiscall(ptr[0x100]:{0:nptr[16]:com=IDirect3DVertexBuffer8}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")

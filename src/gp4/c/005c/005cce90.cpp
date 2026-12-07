#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005cce90 {
    IUnknown_* Resource;
    uint8_t Unknown04[0x18];
    uint8_t Flag1c;
};
#pragma pack(pop)

// Unbinds textures 0 and 1 and stream 0, then releases the held resource.
// FUNCTION: GP4 0x005cce90
void __fastcall FUN_005cce90(Unknown_005cce90* self, void* /*edx*/) {
    if (self->Flag1c != 0) {
        GP4_D3D_DEVICE->SetTexture(0, nullptr);
        GP4_D3D_DEVICE->SetTexture(1, nullptr);
        GP4_D3D_DEVICE->SetStreamSource(0, nullptr, 0);
        if (self->Resource != nullptr) {
            self->Resource->Release();
            self->Resource = nullptr;
        }
    }
}
GP4_IMPL(0x005cce90, FUN_005cce90, "thiscall(ptr[0x40]:{0:nptr[16]:com=IDirect3DVertexBuffer8, 0x1c:u8}) -> void; globals=layout=d3ddev_00b2e808; comfail=off")

#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005da520 {
    int32_t BinkHandle00;
    IDirect3DVertexBuffer8* VertexBuffer04;
    IDirect3DTexture8* Texture08;
};
#pragma pack(pop)

typedef void (__stdcall *BinkClose_t)(int32_t bink);
typedef void (__stdcall *OutputDebugStringA_t)(const char* text);

// Closes the video objects: the Bink handle, the stream vertex buffer and the video texture.
// FUNCTION: GP4 0x005da520
void __fastcall FUN_005da520(Unknown_005da520* self, void* /*edx*/) {
    GP4_D3D_DEVICE->SetTexture(0, nullptr);
    if (self->BinkHandle00 != 0) {
        GP4_IAT(BinkClose_t, 0x5f03c8)(self->BinkHandle00);
    }
    self->BinkHandle00 = 0;
    if (self->VertexBuffer04 != nullptr) {
        GP4_D3D_DEVICE->SetStreamSource(0, nullptr, 0);
        if (self->VertexBuffer04->Release() != 0) {
            GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x009edc0c));
        }
    }
    self->VertexBuffer04 = nullptr;
    if (self->Texture08 != nullptr) {
        GP4_D3D_DEVICE->SetTexture(0, nullptr);
        GP4_D3D_DEVICE->SetTexture(1, nullptr);
        self->Texture08->Release();
    }
    self->Texture08 = nullptr;
}
GP4_IMPL(0x005da520, FUN_005da520, "thiscall(ptr[0x100]:{0:u32{=0,1}, 4:nptr[16]:com=IDirect3DVertexBuffer8, 8:nptr[16]:com=IDirect3DTexture8}) -> void; globals=layout=d3ddev_00b2e808; emu=skip:win32 _BinkClose@4")

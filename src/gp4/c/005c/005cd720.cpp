#include <gp4/gp4.h>
#include <gp4/d3d8.h>

struct Unknown_005cd720;
typedef int32_t(__fastcall* ReleaseFn)(void* self, void* edx);

#pragma pack(push, 1)
struct Unknown_005cd720 {
    IDirect3DVertexBuffer8* Vertices00;
    int32_t Unknown04;
    uint8_t Unknown08[0xc];
    int32_t Texture14;
    uint8_t Unknown18[4];
    void* Buffer1c;
    uint8_t Unknown20[0xe0];
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_fn)(const char*);

// Releases an image's vertex buffer and its owned buffer.
// FUNCTION: GP4 0x005cd720
int32_t __fastcall ImageBuffer_Release(Unknown_005cd720* self, void* /*edx*/) {
    gp4::thiscall_<0x005b7f30, int32_t>((void*)0x00b2e5b0, self->Texture14);
    GP4_D3D_DEVICE->SetStreamSource(0, nullptr, 0);
    if (self->Vertices00 != nullptr) {
        if (self->Vertices00->Release() != 0) {
            GP4_IAT(OutputDebugStringA_fn, 0x5f0290)("Failed To Release Image VB!\n");
        }
        self->Vertices00 = nullptr;
    }
    self->Unknown04 = 0;
    int32_t result = self->Texture14;
    if (result == 0) {
        result = (int32_t)(intptr_t)self->Buffer1c;
        if (result != 0) {
            result = gp4::cdecl_<0x00446a60, int32_t>(self->Buffer1c);
        }
    }
    self->Buffer1c = nullptr;
    return result;
}
GP4_IMPL(0x005cd720, ImageBuffer_Release, "thiscall(ptr[0x100]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:u32{=0,1,2}, 0x1c:nptr[0x40]:bytes}) -> i32; globals=layout=d3ddev_00b2e808; comfail=off")

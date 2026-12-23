#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005bc7f0 {
    int32_t LastQuad00;
    uint8_t Unknown04[0x18];
    uint32_t Colour1c;
    IDirect3DVertexBuffer8* Buffer20;
};
#pragma pack(pop)

// Stores the dword argument at +0x1c and writes it into the fourth dword of each of the
// (+0 count + 1) 16-byte vertices of the vertex buffer at +0x20.
// FUNCTION: GP4 0x005bc7f0
void __fastcall FUN_005bc7f0(Unknown_005bc7f0* self, void* /*edx*/, uint32_t colour) {
    if (self->Buffer20 == nullptr) {
        return;
    }
    uint8_t* data = nullptr;
    self->Colour1c = colour;
    if (self->Buffer20->Lock(0, (self->LastQuad00 + 1) << 4, &data, 0) < 0) {
        self->Buffer20->Unlock();
        return;
    }
    if (data != nullptr) {
        for (int32_t i = 0; i <= self->LastQuad00; ++i) {
            *reinterpret_cast<uint32_t*>(data + 0xc) = colour;
            data += 0x10;
        }
    }
    self->Buffer20->Unlock();
}
GP4_IMPL(0x005bc7f0, FUN_005bc7f0, "thiscall(ptr[0x100]:{*bytes, 0:i32[-1..1], 0x20:nptr[16]:com=IDirect3DVertexBuffer8}, u32) -> void")

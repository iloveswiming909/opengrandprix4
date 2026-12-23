#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct VideoObject_005da4d0 {
    uint8_t Pad00[4];
    IDirect3DVertexBuffer8* VertexBuffer04;
    uint8_t Pad08[0x18];
    uint32_t Value20;
};
#pragma pack(pop)

// Copies the new frame-position dword into object +0x20 and into the fourth dword of
// each of the four 0x18-byte vertices in the stream buffer. The original passes the
// address of its only stack argument as Lock's output pointer, so Lock overwrites that
// caller-owned slot; taking the address of the fastcall stack parameter reproduces it.
// FUNCTION: GP4 0x005da4d0
void __fastcall FUN_005da4d0(VideoObject_005da4d0* self, void* /*edx*/, uint32_t value) {
    IDirect3DVertexBuffer8* vb = self->VertexBuffer04;
    const uint32_t stored = value;
    self->Value20 = value;
    if (vb == nullptr) {
        return;
    }
    vb->Lock(0, 0x60, reinterpret_cast<uint8_t**>(&value), 0);
    uint8_t* vertices = reinterpret_cast<uint8_t*>(value);
    for (int i = 0; i < 4; i++) {
        *reinterpret_cast<uint32_t*>(vertices + 0xc + i * 0x18) = stored;
    }
    self->VertexBuffer04->Unlock();
}
GP4_IMPL(0x005da4d0, FUN_005da4d0,
         "thiscall(ptr[0x100]:{4:nptr[16]:com=IDirect3DVertexBuffer8{length=96}}, u32) -> void; comfail=off:IDirect3DVertexBuffer8::Lock")

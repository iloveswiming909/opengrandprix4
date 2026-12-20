#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005ccda0 {
    IDirect3DVertexBuffer8* VertexBuffer;
    uint8_t Unknown04[0x18];
    uint8_t Flag1c;
};
#pragma pack(pop)

// Draws the object's vertex buffer as a triangle strip of two triangles (0x18-byte vertices, FVF 0x142)
// with an identity-like world transform. eax on exit: the DrawPrimitive result, or the entry eax with
// its low byte replaced by the flag.
// FUNCTION: GP4 0x005ccda0
void __cdecl FUN_005ccda0(gp4::Regs* r) {
    Unknown_005ccda0* self = (Unknown_005ccda0*)r->ecx;
    if (self->Flag1c != 0 && self->VertexBuffer != nullptr) {
        uint8_t matrix[0x40];
        gp4::stdcall_<0x0055cd4b, int>((int)matrix, 0, 0, 0);
        GP4_D3D_DEVICE->SetTransform(0x100, (const D3DMATRIX*)matrix);
        gp4::thiscall_<0x005b8290, int>((void*)0x00b2dd20, 1);
        gp4::thiscall_<0x005b8490, int>((void*)0x00b2dd20, 1);
        GP4_D3D_DEVICE->SetStreamSource(0, self->VertexBuffer, 0x18);
        GP4_D3D_DEVICE->SetVertexShader(0x142);
        r->eax = GP4_D3D_DEVICE->DrawPrimitive(5, 0, 2);
        return;
    }
    r->eax = (r->eax & 0xffffff00u) | self->Flag1c;
}
GP4_IMPL(0x005ccda0, FUN_005ccda0, "regs(eax:u32, ecx:ptr[0x40]:{0:nptr[16]:com=IDirect3DVertexBuffer8, 0x1c:u8}) -> (eax); globals=layout=d3ddev_00b2e808; comfail=off")

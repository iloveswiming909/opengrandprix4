#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005d9eb0 {
    void* Mesh00;
    uint8_t Unknown04[0x20];
    int32_t Angle24;
    int32_t Angle28;
    int32_t Angle2c;
    uint8_t Flag30;
};
#pragma pack(pop)

typedef uint64_t(__stdcall* SetTransform_t)(IDirect3DDevice8* device, uint32_t state, const D3DMATRIX* matrix);
typedef uint64_t(__fastcall* MeshSet_t)(void* mesh, uint32_t edx, const D3DMATRIX* matrix, int32_t index);

// Stores three angle arguments at +0x24..+0x2c, builds a matrix from them (0x0055d1c9) and applies it:
// as the device's world transform when the byte +0x30 is set, else to the mesh at +0x00 if any.
// Callers read eax and edx: whatever the last call left (al cleared by the flag load when nothing is
// applied), so the outputs are those registers.
// FUNCTION: GP4 0x005d9eb0
void __cdecl FUN_005d9eb0(gp4::Regs* r, int32_t a, int32_t b, int32_t c) {
    Unknown_005d9eb0* self = reinterpret_cast<Unknown_005d9eb0*>(r->ecx);
    D3DMATRIX matrix;
    self->Angle24 = a;
    self->Angle2c = c;
    self->Angle28 = b;
    uint64_t left = gp4::stdcall_<0x0055d1c9, uint64_t>(&matrix, a, b, c);
    if (self->Flag30 != 0) {
        IDirect3DDevice8* device = GP4_D3D_DEVICE;
        const SetTransform_t set = (*reinterpret_cast<SetTransform_t**>(device))[0x94 / 4];
        left = set(device, 0x100u, &matrix);
    } else if (self->Mesh00 == nullptr) {
        left &= ~static_cast<uint64_t>(0xff);
    } else {
        // MeshSetTransform leaves edx as the builder returned it when it applies nothing: pass it on.
        left = reinterpret_cast<MeshSet_t>(0x004578c0)(self->Mesh00, static_cast<uint32_t>(left >> 32), &matrix, -1);
    }
    r->eax = static_cast<uint32_t>(left);
    r->edx = static_cast<uint32_t>(left >> 32);
}
GP4_IMPL(0x005d9eb0, FUN_005d9eb0, "regs(ecx:ptr[0x100]:{0:nptr[0x2a0]:{0x1b0:u32[0..3], 0x1b4:ptr[0xd8]:{8*3/0x34:ptr[0x10]:{4:ptr[0x200]:bytes, 8:ptr[0x400]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..2]}, 0x30:u8{=0,1}}, arg0:i32, arg1:i32, arg2:i32) -> (eax, edx); pop=12; globals=layout=d3ddev_00b2e808")

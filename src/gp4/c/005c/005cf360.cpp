#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Node_005cf360 {
    int32_t First00;
    int32_t Last04;
    uint8_t Unknown08[4];
    D3DMATERIAL8 Material0c;
    Node_005cf360* Next50;
    void* Context54;
};
struct Unknown_005cf360 {
    IDirect3DVertexBuffer8* Vertices00;
    IDirect3DBaseTexture8* Texture04;
    Node_005cf360* List08;
    Node_005cf360* Cursor0c;
    int32_t PosX10;
    int32_t PosY14;
    uint8_t Unknown18[4];
    void* Fallback1c;
    uint8_t Unknown20[0x14];
    uint8_t Flag34;
    uint8_t Unknown35[0xb];
    float Scale40;
    uint8_t Unknown44[0xbc];
};
#pragma pack(pop)

#define DAT_005fa0c4 GP4_GLOBAL(float, 0x005fa0c4)

// Draws the list of primitive batches at +0x08 (nodes linked through +0x50). The material's float
// at +0x48 (Emissive.a) equal to the constant 0x005fa0c4 marks a skipped node. The first drawn
// node does the one-time setup: world transform from the +0x10/+0x14 args (scaled by +0x40 unless
// that is the sentinel too), stream source, vertex shader 0x102 and the render states. Per node it
// resolves a texture through 0x005cc420 (context +0x54, or +0x1c when null), sets the material at
// node +0xc and draws (Last04-First00) 2-primitive triangle strips stepping 4 vertices.
// FUNCTION: GP4 0x005cf360
void __fastcall Render_DrawBatchList(Unknown_005cf360* self, void* /*edx*/) {
    if (self->Vertices00 == nullptr) {
        return;
    }
    bool first = true;
    self->Cursor0c = self->List08;
    for (Node_005cf360* node = self->List08; node != nullptr; node = self->Cursor0c) {
        if (!(gp4::x87::fcom(gp4::x87::ext_f32(node->Material0c.Emissive.a),
                             gp4::x87::ext_f32(DAT_005fa0c4)) & 0x4000)) {
            if (first) {
                float world[16];
                gp4::stdcall_<0x0055cd4b, int32_t>(world, self->PosX10, self->PosY14, 0);
                float mat[16];
                float scale = self->Scale40;
                if (gp4::x87::fcom(gp4::x87::ext_f32(scale),
                                   gp4::x87::ext_f32(DAT_005fa0c4)) & 0x4000) {
                    gp4::stdcall_<0x0055c3ee, int32_t>(mat, world, 0x00b2e7c8);
                } else {
                    gp4::stdcall_<0x0055cf02, int32_t>(mat, scale);
                    gp4::stdcall_<0x0055c3ee, int32_t>(mat, mat, world);
                    gp4::stdcall_<0x0055c3ee, int32_t>(mat, mat, 0x00b2e7c8);
                }
                GP4_D3D_DEVICE->SetTransform(0x100, (const D3DMATRIX*)mat);
                gp4::thiscall_<0x005b8290, void>((void*)0x00b2dd20, 2);
                gp4::thiscall_<0x005b8490, int32_t>((void*)0x00b2dd20, self->Flag34 != 0 ? 3 : 0);
                GP4_D3D_DEVICE->SetStreamSource(0, self->Vertices00, 0x14);
                GP4_D3D_DEVICE->SetVertexShader(0x102);
                GP4_D3D_DEVICE->SetRenderState(0x8b, 0xffffffff);
                GP4_D3D_DEVICE->SetRenderState(0x94, 0);
                GP4_D3D_DEVICE->SetRenderState(0x89, 1);
                first = false;
            }
            void* ctx = node->Context54 != nullptr ? node->Context54 : self->Fallback1c;
            self->Texture04 = (IDirect3DBaseTexture8*)gp4::thiscall_<0x005cc420, int32_t>(ctx);
            GP4_D3D_DEVICE->SetTexture(0, self->Texture04);
            GP4_D3D_DEVICE->SetMaterial(&node->Material0c);
            for (int32_t i = node->First00; i < node->Last04; i++) {
                GP4_D3D_DEVICE->DrawPrimitive(5, (uint32_t)(i * 4), 2);
            }
        }
        self->Cursor0c = node->Next50;
    }
    GP4_D3D_DEVICE->SetRenderState(0x89, 0);
    GP4_D3D_DEVICE->SetTexture(0, nullptr);
}
GP4_IMPL(0x005cf360, Render_DrawBatchList,
    "thiscall(ptr[0x100]:{0:nptr[16]:com=IDirect3DVertexBuffer8, 8:nptr[0x58]:{0:i32{=0,1,2}, 4:i32{=0,1,2,3}, 0x48:f32{=-1.0,0.0,0.5,1.0,2.0}, 0x50:nptr[0x58]:{0:i32{=0,1}, 4:i32{=0,1,3}, 0x48:f32{=-1.0,0.0,0.5,1.0,2.0}, 0x50:nptr[0x58]:{0:i32{=0,1}, 4:i32{=0,2}, 0x48:f32{=-1.0,0.5,1.0,2.0}, 0x50:u32{=0}, 0x54:nptr[0x21498]:bytes}, 0x54:nptr[0x21498]:bytes}, 0x54:nptr[0x21498]:bytes}, 0x10:f32[-10..10], 0x14:f32[-10..10], 0x1c:ptr[0x21498]:bytes, 0x34:u8{=0,1}, 0x40:f32{=-1.0,0.0,0.5,1.0,2.0}}) -> void; globals=layout=d3ddev_00b2e808")

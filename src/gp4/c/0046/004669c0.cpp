#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <string.h>

#pragma pack(push, 1)
struct Mgr_004669c0 {
    uint8_t Unknown00[4];
    void* Pool04;
    IDirect3DDevice8* Device08;
};
struct Owner_004669c0 {
    uint8_t Unknown00[0x1ac];
    Mgr_004669c0* Mgr1ac;
};
struct Obj_004669c0 {
    uint8_t Unknown00[4];
    Owner_004669c0* Owner04;
    uint8_t Unknown08[0x1c];
    int32_t Stride24;
    uint32_t* Declaration28;
    uint8_t Unknown2c[0x100];
    uint32_t Options12c;
    ID3DXMesh* Mesh130;
    uint8_t Unknown134[8];
    IDirect3DVertexBuffer8* VertexBuffer13c;
    IDirect3DIndexBuffer8* IndexBuffer140;
    uint32_t Shader144;
    uint8_t Unknown148[0x14];
    uint8_t Explicit15c;
    uint8_t Unknown15d[0x1b];
    uint32_t VertexCount178;
    uint8_t Unknown17c[4];
    uint32_t FaceCount180;
    uint8_t Unknown184[0x14];
    uint32_t Flags198;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004669c0
void __cdecl GP4VB_FinaliseD3DXObjects(gp4::Regs* r) {
    Obj_004669c0* const self = (Obj_004669c0*)r->ecx;
    // With no mesh the caller's eax is left as it was.
    int32_t result = r->eax;
    if (self->Mesh130 != nullptr) {
        if (self->Explicit15c != 0) {
            if (self->Declaration28 != nullptr) {
                int32_t stride;
                uint32_t fvf;
                IDirect3DVertexBuffer8* meshVb;
                IDirect3DIndexBuffer8* meshIb;
                uint8_t* ibDst;
                uint8_t* vbDst;
                uint8_t* ibSrc;
                uint8_t* vbSrc;
                gp4::thiscall_<0x00465e60, int>(self, self->Declaration28, &fvf, &stride);
                self->Mesh130->GetVertexBuffer(&meshVb);
                self->Mesh130->GetIndexBuffer(&meshIb);
                const uint32_t vertices = self->Mesh130->GetNumVertices();
                const uint32_t faces = self->Mesh130->GetNumFaces();
                const uint32_t indexBytes = faces * 6;
                gp4::thiscall_<0x0044f220, int>(self->Owner04->Mgr1ac->Pool04, indexBytes, 8, 0x65, 1,
                                                &self->IndexBuffer140,
                                                GP4_ARRAY(const char, 0x0063f65c));
                gp4::thiscall_<0x0044f0a0, int>(self->Owner04->Mgr1ac->Pool04, vertices * stride, 8, fvf, 1,
                                                &self->VertexBuffer13c,
                                                GP4_ARRAY(const char, 0x0063f630));
                self->IndexBuffer140->Lock(0, 0, &ibDst, 0);
                self->VertexBuffer13c->Lock(0, 0, &vbDst, 0);
                meshIb->Lock(0, 0, &ibSrc, 0);
                meshVb->Lock(0, 0, &vbSrc, 0);
                memcpy(ibDst, ibSrc, indexBytes);
                for (uint32_t i = 0; i < vertices; ++i) {
                    gp4::thiscall_<0x00466370, int>(self, vbSrc, self->Stride24, vbDst, stride,
                                                    self->Declaration28 + 0x20);
                    vbSrc += self->Stride24;
                    vbDst += stride;
                }
                meshIb->Unlock();
                meshVb->Unlock();
                self->IndexBuffer140->Unlock();
                self->VertexBuffer13c->Unlock();
                meshVb->Release();
                meshIb->Release();
                gp4::thiscall_<0x0044f050, void>(self->Owner04->Mgr1ac->Pool04, self->Mesh130);
                self->Mesh130->Release();
                self->Mesh130 = nullptr;
                self->Stride24 = stride;
                self->VertexCount178 = vertices;
                self->FaceCount180 = faces;
                result = self->Owner04->Mgr1ac->Device08->CreateVertexShader(self->Declaration28, nullptr,
                                                                            &self->Shader144, 0);
            } else {
                // Not exercised by the emulator: it does not model ID3DXMesh clones, so the spec
                // keeps Declaration28 non-null.
                ID3DXMesh* mesh;
                self->Mesh130->CloneMeshFVF(self->Options12c, self->Mesh130->GetFVF(),
                                            self->Owner04->Mgr1ac->Device08, &mesh);
                gp4::thiscall_<0x0044f050, void>(self->Owner04->Mgr1ac->Pool04, self->Mesh130);
                self->Mesh130->Release();
                self->Mesh130 = mesh;
                result = gp4::thiscall_<0x0044ef50, int>(self->Owner04->Mgr1ac->Pool04, mesh, self,
                                                         GP4_ARRAY(const char, 0x0063f624));
            }
        } else {
            const uint32_t flags = self->Flags198;
            if (flags & 0x10) {
                result = gp4::thiscall_<0x004685a0, int>(self, 1);
            } else if (flags & 0x20) {
                result = gp4::thiscall_<0x004685a0, int>(self, 2);
            } else {
                result = flags;
            }
        }
    }
    r->eax = result;
}
GP4_IMPL(0x004669c0, GP4VB_FinaliseD3DXObjects, "regs(ecx:ptr[0x1a0]:{4:ptr[0x1b0]:{0x1ac:ptr[0x10]:{4:ptr[0xbc0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb80:u32{=2}, 0xb90:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98:i32{=-1,0,1}, 0xb84:u32{=2}, 0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb9c:i32{=-1,0,1}, 0xba0:u32{=2}, 0xba8:ptr[0x18]:{4:u32{=0,1}, 0x10:u32{=0,1}}@heap, 0xbac:i32{=-1,0,1}}, 8:ptr[0x10]:com=IDirect3DDevice8}}, 0x24:u32{=12,32}, 0x28:ptr[0x200]:{0:u32{=0x20000000}, 4:u32{=0x40020000}, 8:u32{=0xffffffff}}, 0x12c:u32, 0x130:nptr[0x10]:com=ID3DXMesh, 0x15c:u8{=0,1,1}, 0x198:u32{=0,0x10,0x20}}, eax:u32) -> (eax); comfail=off")

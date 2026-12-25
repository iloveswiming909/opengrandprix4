#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_004ed390_Dev { uint8_t Unknown00[4]; void* Manager04; };
struct Unknown_004ed390 {
    uint8_t Unknown00[4];
    int32_t Segments04;
    uint8_t Unknown08[0x18];
    Unknown_004ed390_Dev* Dev20;
    uint8_t Unknown24[0x8944];
    int32_t* VtxCount8968;
    int32_t* IdxCount896c;
    uint8_t Unknown8970[0x58];
    uint8_t** SrcVertices89c8;
    uint16_t** SrcIndices89cc;
    int32_t* VtxPrefix89d0;
    int32_t* IdxPrefix89d4;
    int32_t VtxTotal89d8;
    int32_t IdxTotal89dc;
    IDirect3DVertexBuffer8* VertexBuffer89e0;
    IDirect3DIndexBuffer8* IndexBuffer89e4;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004ed390
int __fastcall FUN_004ed390(Unknown_004ed390* self, void* /*edx*/) {
    int n = self->Segments04;
    self->IdxPrefix89d4[0] = 0;
    self->VtxPrefix89d0[0] = 0;
    for (int i = 1; i < n; i++) {
        self->IdxPrefix89d4[i] = self->IdxCount896c[i - 1] * 3 + self->IdxPrefix89d4[i - 1];
        self->VtxPrefix89d0[i] = self->VtxCount8968[i - 1] + self->VtxPrefix89d0[i - 1];
    }
    self->VtxTotal89d8 = self->VtxCount8968[n - 1] + self->VtxPrefix89d0[n - 1];
    self->IdxTotal89dc = self->IdxCount896c[n - 1] * 3 + self->IdxPrefix89d4[n - 1];
    void* mgr = self->Dev20->Manager04;
    const char* file = GP4_ARRAY(const char, 0x0066496c);
    if (gp4::thiscall_<0x0044f0a0, int>(mgr, self->VtxTotal89d8 << 5, 8, 0x112, 0,
                                      &self->VertexBuffer89e0, file) != 0)
        return 0x80004005;
    if (gp4::thiscall_<0x0044f220, int>(mgr, self->IdxTotal89dc * 2, 8, 0x65, 0,
                                      &self->IndexBuffer89e4, file) != 0)
        return 0x80004005;
    uint8_t* vbData;
    if (self->VertexBuffer89e0->Lock(0, 0, &vbData, 0) != 0)
        return 0x80004005;
    uint8_t* ibData;
    if (self->IndexBuffer89e4->Lock(0, 0, &ibData, 0) != 0)
        return 0x80004005;
    int vtxCopied = 0;
    int idxCopied = 0;
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < self->VtxCount8968[k]; i++) {
            uint32_t* dst = reinterpret_cast<uint32_t*>(vbData + vtxCopied * 0x20);
            const uint32_t* src = reinterpret_cast<const uint32_t*>(self->SrcVertices89c8[k] + i * 0x20);
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
            dst[4] = src[4];
            dst[5] = src[5];
            dst[6] = src[6];
            dst[7] = src[7];
            vtxCopied++;
        }
        for (int j = 0; j < self->IdxCount896c[k] * 3; j++) {
            reinterpret_cast<uint16_t*>(ibData)[idxCopied] = self->SrcIndices89cc[k][j];
            idxCopied++;
        }
    }
    self->VertexBuffer89e0->Unlock();
    self->IndexBuffer89e4->Unlock();
    return 0;
}
GP4_IMPL(0x004ed390, FUN_004ed390, "thiscall(ptr[0x89e8]:{4:i32{=1,2,3}, 0x20:ptr[8]:{4:ptr[0xbc0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb84:u32{=2}, 0xb94:ptr[0x18]:{8:u32{=0,1},0x14:u32{=0,1}}@heap, 0xb98:i32{=-1}, 0xb9c:i32{=-1,0,1}}}, 0x8968:ptr[0x10]:i32[0..1], 0x896c:ptr[0x10]:i32[0..4], 0x89c8:ptr[0x10]:{0*4/4:ptr[0x40]:bytes}, 0x89cc:ptr[0x10]:{0*4/4:ptr[0x40]:bytes}, 0x89d0:ptr[0x10]:bytes, 0x89d4:ptr[0x10]:bytes}) -> i32")

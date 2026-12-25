#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct QueuedState_0044d5e0 { uint32_t Value; uint8_t Index; uint8_t Sub; uint8_t Pad[2]; };
struct Unknown_0044d5e0 {
    uint8_t Unknown00[4];
    void* Owner;
    IDirect3DDevice8* Device;
    uint8_t Unknown0C[0xc];
    uint32_t* Size;
    uint8_t Unknown1C[0x18];
    uint32_t StateValue[0x100];
    int8_t StateFlags[0x100];
    uint8_t Unknown534[0x40];
    uint8_t StateSlot[0x100];
    QueuedState_0044d5e0 StateQueue[0x100];
    uint8_t StateQueued;
    uint8_t Pad0E75[3];
    uint32_t StageValue[0x100];
    int8_t StageFlags[0x100];
    int32_t StageSlot[0x100];
    QueuedState_0044d5e0 StageQueue[0x100];
    uint8_t StageQueued;
    uint8_t Pad1F79[3];
    void* Tex[8];
    int8_t TexDirty[8];
    uint8_t TexAny;
    uint8_t Pad1FA5[3];
    void* Material;
    int8_t MaterialDirty;
    uint8_t Pad1FAD[3];
    void* Stream;
    uint8_t Unknown1FB4[0xc];
    uint32_t StreamStride;
    uint8_t Unknown1FC4[0xc];
    uint32_t Indices;
    uint32_t IndicesBase;
    uint8_t Unknown1FD8[0x4cc];
    uint8_t Rebuild;
    uint8_t Pad24A5[3];
    uint32_t Counter;
    uint8_t Unknown24AC[0xc];
    uint8_t InScene;
    uint8_t Flag24B9;
    uint8_t Flag24BA;
    uint8_t Unknown24BB[0x60d];
    IDirect3DVertexBuffer8* Vertices;
};
struct Vertex_0044d5e0 { float x, y, z, rhw; uint32_t color; uint32_t u, v; };
#pragma pack(pop)

static __forceinline void QueueState(Unknown_0044d5e0* self, uint32_t state, uint32_t value) {
    uint8_t slot = self->StateSlot[state];
    if (slot == 0xff) {
        if (self->StateFlags[state] < 0 || self->StateValue[state] != value) {
            self->StateSlot[state] = self->StateQueued;
            self->StateQueue[self->StateQueued].Index = (uint8_t)state;
            self->StateQueue[self->StateQueued].Value = value;
            self->StateQueued++;
        }
    } else {
        self->StateQueue[slot].Value = value;
    }
}

// FUNCTION: GP4 0x0044d5e0
void __fastcall FUN_0044d5e0(Unknown_0044d5e0* self, void* /*edx*/, void* texture, float u0, float v0,
                             float u1, float v1, float left, float top, float right, float bottom,
                             uint32_t color, int blend) {
    if (self->Vertices == 0) return;
    uint8_t* data;
    float width = (float)self->Size[0];
    float height = (float)self->Size[1];
    if (self->Vertices->Lock(0, 0, &data, 0) < 0) return;
    Vertex_0044d5e0* p = (Vertex_0044d5e0*)data;
    float x0 = width * left;
    float y0 = height * top;
    float x1 = width * right;
    float y1 = height * bottom;
#define VERTEX(px, py, pu, pv) \
    p->x = px; p->y = py; p->z = 1.0f; p->rhw = 1.0f; p->color = color; \
    p->u = *(uint32_t*)&pu; p->v = *(uint32_t*)&pv; p++;
    VERTEX(x0, y0, u0, v0)
    VERTEX(x1, y0, u1, v0)
    VERTEX(x1, y1, u1, v1)
    VERTEX(x0, y0, u0, v0)
    VERTEX(x1, y1, u1, v1)
    VERTEX(x0, y1, u0, v1)
    self->Vertices->Unlock();

    uint8_t wasDrawing = self->Flag24B9;
    uint8_t wasInScene = self->InScene;
    if (!wasDrawing) self->Flag24B9 = 1;
    if (!wasInScene) {
        if (self->Rebuild) {
            gp4::thiscall_<0x00450fa0, int>(self->Owner);
            gp4::thiscall_<0x0044a980, int>(self);
            self->Rebuild = 0;
        }
        gp4::thiscall_<0x0044a980, int>(self);
        self->Counter = 0;
        self->InScene = 1;
        self->Flag24BA = 0;
        self->Device->BeginScene();
    }
    if (self->TexDirty[0] < 0 || self->Tex[0] != texture) {
        self->Tex[0] = texture;
        self->TexDirty[0] = 1;
        self->TexAny = 1;
    }
    if (self->TexDirty[1] < 0 || self->Tex[1] != 0) {
        self->Tex[1] = 0;
        self->TexDirty[1] = 1;
        self->TexAny = 1;
    }
    gp4::thiscall_<0x0044d290, int>(self, 0x89, 0);
    gp4::thiscall_<0x0044d290, int>(self, 0x1c, 0);
    gp4::thiscall_<0x0044d290, int>(self, 7, 0);
    self->Device->SetPixelShader(0);
    if (self->Indices != 0 || self->IndicesBase != 0) {
        self->Indices = 0;
        self->IndicesBase = 0;
        self->Device->SetIndices(0, 0);
    }
    if (self->Vertices != self->Stream || self->StreamStride != 0x1c) {
        IDirect3DVertexBuffer8* vb = self->Vertices;
        self->Stream = vb;
        self->StreamStride = 0x1c;
        self->Device->SetStreamSource(0, vb, 0x1c);
    }
    self->Device->SetVertexShader(0x144);
    gp4::thiscall_<0x0044d290, int>(self, 0x8d, 1);
    gp4::thiscall_<0x0044d290, int>(self, 0x91, 1);
    gp4::thiscall_<0x0044d290, int>(self, 0x93, 0);
    gp4::thiscall_<0x0044d290, int>(self, 0x92, 0);
    gp4::thiscall_<0x0044d290, int>(self, 0x94, 0);
    gp4::thiscall_<0x0044d310, int>(self, 0, 0xd, 3);
    gp4::thiscall_<0x0044d310, int>(self, 0, 0xe, 3);
    gp4::thiscall_<0x0044d310, int>(self, 0, 0x18, 0);
    gp4::thiscall_<0x0044d310, int>(self, 0, 0xb, 0);
    gp4::thiscall_<0x0044d310, int>(self, 0, 2, 2);
    gp4::thiscall_<0x0044d310, int>(self, 0, 1, 4);
    gp4::thiscall_<0x0044d310, int>(self, 0, 3, 0);
    gp4::thiscall_<0x0044d310, int>(self, 0, 5, 2);
    gp4::thiscall_<0x0044d310, int>(self, 0, 4, 4);
    gp4::thiscall_<0x0044d310, int>(self, 0, 6, 0);
    gp4::thiscall_<0x0044d310, int>(self, 1, 1, 1);
    gp4::thiscall_<0x0044d310, int>(self, 1, 4, 1);

    if ((uint8_t)blend) {
        QueueState(self, 0x1b, 1);
        QueueState(self, 0xf, 1);
        QueueState(self, 0x19, 7);
        QueueState(self, 0x18, 1);
    } else {
        QueueState(self, 0x1b, 0);
        QueueState(self, 0xf, 0);
    }
    QueueState(self, 0x1d, 0);
    QueueState(self, 0x13, 5);
    QueueState(self, 0x14, 6);

    float* material = GP4_ARRAY(float, 0x009fa9f8);
    material[3] = 1.0f;
    material[2] = 1.0f;
    material[1] = 1.0f;
    material[0] = 1.0f;
    material[7] = 1.0f;
    material[6] = 1.0f;
    material[5] = 1.0f;
    material[4] = 1.0f;
    material[11] = 0.0f;
    material[10] = 0.0f;
    material[9] = 0.0f;
    material[8] = 0.0f;
    material[15] = 0.0f;
    material[14] = 0.0f;
    material[13] = 0.0f;
    material[12] = 0.0f;
    material[16] = 0.0f;
    if (self->MaterialDirty < 0 || self->Material != material) {
        self->Material = material;
        self->MaterialDirty = 1;
    }

    for (int i = 0; i < self->StateQueued; i++) {
        QueuedState_0044d5e0* q = &self->StateQueue[i];
        uint32_t state = q->Index;
        if (self->StateFlags[state] < 0 || q->Value != self->StateValue[state]) {
            self->StateValue[state] = q->Value;
            self->Device->SetRenderState(q->Index,q->Value);
        }
        self->StateSlot[q->Index] = 0xff;
        self->StateFlags[q->Index] = 0;
    }
    self->StateQueued = 0;
    if (self->TexAny) {
        self->TexAny = 0;
        for (uint32_t s = 0; s < 8; s++) {
            if (self->TexDirty[s] & 1) {
                self->TexDirty[s] = 0;
                self->Device->SetTexture(s, (IDirect3DBaseTexture8*)self->Tex[s]);
            }
        }
    }
    if (self->MaterialDirty & 1) {
        self->MaterialDirty = 0;
        self->Device->SetMaterial((D3DMATERIAL8*)self->Material);
    }
    for (int j = 0; j < self->StageQueued; j++) {
        QueuedState_0044d5e0* q = &self->StageQueue[j];
        uint32_t index = q->Index * 32 + q->Sub;
        if (self->StageFlags[index] < 0 || q->Value != self->StageValue[index]) {
            self->StageValue[index] = q->Value;
            self->Device->SetTextureStageState(q->Index, q->Sub,q->Value);
        }
        self->StageSlot[q->Index * 32 + q->Sub] = -1;
        self->StageFlags[q->Index * 32 + q->Sub] = 0;
    }
    self->StageQueued = 0;
    self->Device->DrawPrimitive(4, 0, 2);
    if (!wasInScene) gp4::thiscall_<0x0044c4c0, int>(self, 1);
    if (!wasDrawing) self->Flag24B9 = 0;
    QueueState(self, 7, 1);
}
GP4_IMPL(0x0044d5e0, FUN_0044d5e0, "thiscall(ptr[0x2ad0]:{4:ptr[0x2ad0]:{0x24a4:u8{=0},0x24b8:u8{=1}}, 0x1378*256/4:u32{=0xffffffff}, 8:ptr[16]:com=IDirect3DDevice8, 0x18:ptr[8]:u32{=640,800,1024}, 0x34*30/4:u32{=0,1,5,6,7}, 0x434*30/1:u8{=0,0x80}, 0x574*30/1:u8{=0xff,0xff,0,1,2}, 0xe74:u8{=0,1,2,3}, 0x678*4/8:u8{=1,7,15,27}, 0x674*4/8:u32{=0,1}, 0x1278*64/1:u8{=0,0x80}, 0xe78*64/4:u32{=0,1,2}, 0x1f78:u8{=0,1,2}, 0x1778*4/8:u32{=0,1,2}, 0x177c*4/8:u8{=0,1}, 0x177d*4/8:u8{=1,2,3}, 0x1f7c*2/4:u32{=0,1}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:u32{=0x009fa9f8,0}, 0x1fac:u8{=0,1,0x80}, 0x1fb0:u32{=0}, 0x1fc0:u32{=0,28}, 0x1fd0:u32{=0,0,1}, 0x1fd4:u32{=0,0,1}, 0x24a4:u8{=0,1}, 0x24b8:u8{=0,1}, 0x24b9:u8{=0,1}, 0x2ac8:nptr[16]:com=IDirect3DVertexBuffer8}, i32{=0,1}, i32{0x3d4ccccd}, i32{0x3d4ccccd}, i32{=0x3f733333,0x3f800000}, i32{=0x3f733333,0x3f800000}, i32{0x3d75c28f}, i32{0x3f6147ae}, i32{0x3f800000}, i32{=0x3f68f5c3,0x3f800000}, i32{0xffffffff}, i32{=0,1}) -> void")

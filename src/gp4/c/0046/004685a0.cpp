#include <gp4/gp4.h>

struct ID3DXMesh_;
struct ID3DXPMesh_;

struct MeshMethods {
    void* Unknown00[2];
    uint32_t(__stdcall* Release)(ID3DXMesh_*);
    void* Unknown0c[19];
    int32_t(__stdcall* LockAttributeBuffer)(ID3DXMesh_*, uint32_t flags, uint32_t** data);
    int32_t(__stdcall* UnlockAttributeBuffer)(ID3DXMesh_*);
};
struct PMeshMethods {
    void* Unknown00[24];
    int32_t(__stdcall* SetNumFaces)(ID3DXPMesh_*, uint32_t faces);
    int32_t(__stdcall* SetNumVertices)(ID3DXPMesh_*, uint32_t vertices);
    uint32_t(__stdcall* GetMaxFaces)(ID3DXPMesh_*);
    uint32_t(__stdcall* GetMinFaces)(ID3DXPMesh_*);
    uint32_t(__stdcall* GetMaxVertices)(ID3DXPMesh_*);
    uint32_t(__stdcall* GetMinVertices)(ID3DXPMesh_*);
    void* Unknown78[2];
    int32_t(__stdcall* OptimizeBaseLOD)(ID3DXPMesh_*, uint32_t flags, uint32_t* faceRemap);
};
struct ID3DXMesh_ { const MeshMethods* methods; };
struct ID3DXPMesh_ { const PMeshMethods* methods; };

#pragma pack(push, 1)
struct AttributeRange_004685a0 {  // D3DXATTRIBUTERANGE and more
    uint8_t Unknown00[0x2c];
    uint32_t faceStart2c;
    uint32_t faceCount30;
    uint8_t Unknown34[0xc];
};
struct Owner_004685a0 {
    uint8_t Unknown00[0x1ac];
    void** resources1ac;  // [1] is the list
};
struct MeshObject_004685a0 {
    uint8_t Unknown00[4];
    Owner_004685a0* owner04;
    uint8_t Unknown08[0x128];
    ID3DXMesh_* mesh130;
    uint8_t Unknown134[0x18];
    uint32_t detailBy14c;  // 1: vertices, 2: faces
    float detail150;
    uint32_t detailMax154;
    uint32_t detailMin158;
    uint8_t Unknown15c[4];
    const uint32_t* adjacency160;
    uint8_t Unknown164[0x10];
    AttributeRange_004685a0* ranges174;
    uint8_t Unknown178[8];
    uint32_t faceCount180;
};
#pragma pack(pop)
static_assert(sizeof(AttributeRange_004685a0) == 0x40 && sizeof(MeshObject_004685a0) == 0x184, "layout");

enum { kDetailByVertices = 1, kSimplifyVertices = 1, kSimplifyFaces = 2, kOptimizeAll = 0x07000000 };
static const char* const kFile = reinterpret_cast<const char*>(0x0063f624);  // "GP4VB.CPP"

static void Unregister(MeshObject_004685a0* self)
{
    gp4::thiscall_<0x0044f050, void>(self->owner04->resources1ac[1], self->mesh130);
}
static void Register(MeshObject_004685a0* self)
{
    gp4::thiscall_<0x0044ef50, void>(self->owner04->resources1ac[1], self->mesh130, self, kFile);
}

// Turns the mesh of the object into a progressive mesh, whose detail goes by vertices (1) or by faces.
// FUNCTION: GP4 0x004685a0
void __fastcall FUN_004685a0(MeshObject_004685a0* self, void* /*edx*/, uint32_t detailBy)
{
    if (self->mesh130 == nullptr) return;
    ID3DXMesh_* clean;
    if (gp4::stdcall_<0x005785cd, int32_t>(self->mesh130, self->adjacency160, &clean, 0, 0) < 0) return;  // D3DXCleanMesh
    if (clean != self->mesh130) {
        Unregister(self);
        self->mesh130->methods->Release(self->mesh130);
        self->mesh130 = clean;
        Register(self);
        uint32_t* attributes;
        self->mesh130->methods->LockAttributeBuffer(self->mesh130, 0, &attributes);
        uint32_t range = 0;
        for (uint32_t face = 0; face < self->faceCount180; ++face) {
            const AttributeRange_004685a0& r = self->ranges174[range];
            if (face == r.faceStart2c + r.faceCount30) ++range;
            attributes[face] = range;
        }
        self->mesh130->methods->UnlockAttributeBuffer(self->mesh130);
    }
    ID3DXPMesh_* progressive;
    if (gp4::stdcall_<0x0057484f, int32_t>(self->mesh130, self->adjacency160, 0, 0, 1,
                                           detailBy != 0 ? kSimplifyVertices : kSimplifyFaces, &progressive) < 0) return;  // D3DXGeneratePMesh
    progressive->methods->OptimizeBaseLOD(progressive, kOptimizeAll, nullptr);
    gp4::thiscall_<0x00466ca0, int32_t>(self);
    Unregister(self);
    self->mesh130->methods->Release(self->mesh130);
    self->mesh130 = reinterpret_cast<ID3DXMesh_*>(progressive);
    Register(self);
#define PMESH reinterpret_cast<ID3DXPMesh_*>(self->mesh130)
    if (detailBy == kDetailByVertices) {
        PMESH->methods->SetNumVertices(PMESH, 0xffffffff);
        self->detailMax154 = PMESH->methods->GetMaxVertices(PMESH);
        self->detailMin158 = PMESH->methods->GetMinVertices(PMESH);
    } else {
        PMESH->methods->SetNumFaces(PMESH, 0xffffffff);
        self->detailMax154 = PMESH->methods->GetMaxFaces(PMESH);
        self->detailMin158 = PMESH->methods->GetMinFaces(PMESH);
    }
#undef PMESH
    self->detailBy14c = detailBy;
    self->detail150 = 1.0f;
}
GP4_IMPL(0x004685a0, FUN_004685a0, "thiscall(ptr[0x184]:{4:ptr[0x1b0]:{0x1ac:ptr[8]:{4:u32{=0x00a30400}}}, 0x130:u32{=0,0x00a30000,0x00a30000,0x00a30000,0x00a30000}, 0x160:u32, 0x174:ptr[0x1000]:{0x2c*64/0x40:u32[0..6], 0x30*64/0x40:u32[0..6]}, 0x180:u32[0..40]}, u32{=0,1,1,2}) -> void; gfields={0x00a30000:u32{=0x005f1aa8}, 0x00a30040:u32{=0x005f1aa8}, 0x00a30080:u32{=0x005f1ba0}}; model=0x5785cd+0x57484f+0x568dc2+0x560fdc+0x5610ea+0x5738ff+0x56e479+0x56f132+0x56a83a+0x56a847+0x56a854+0x56b236+0x44f050+0x44ef50+0x466ca0")

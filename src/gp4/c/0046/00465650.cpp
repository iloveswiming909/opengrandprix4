#include <gp4/gp4.h>

typedef int32_t(__stdcall* LockBuffer_t)(void* mesh, uint32_t flags, void** data);
typedef int32_t(__stdcall* UnlockBuffer_t)(void* mesh);

#pragma pack(push, 1)
struct MeshFace {
    uint32_t vertex[3];
    float values[6][8];  // for each set of texture coordinates: u and v of the three corners
    uint32_t texture[8];
    uint32_t unknownEc;
    uint8_t unknownF0[0x1c];
    uint32_t unknown10c;
    uint8_t unknown110[4];
};
struct MeshOwner {
    void** vtable;
    uint8_t unknown04[0x10];
    uint32_t version;
};
struct MeshPart {
    uint8_t unknown00[4];
    MeshOwner* owner;
    uint32_t number;
    uint8_t unknown0c[0x10];
    uint32_t textureSets;
    uint8_t unknown20[0x110];
    void* mesh;  // ID3DXMesh
    uint8_t unknown134[0x4c];
    uint32_t faceCount;
    MeshFace* faces;
    uint8_t unknown188[0x3c];
    void* file;
    uint8_t indicesOnly;
};
#pragma pack(pop)
typedef void(__fastcall* NoteFace_t)(MeshOwner*, void*, uint32_t number, uint32_t face, uint32_t faceCount, const uint32_t* vertex, uint32_t fourth);
enum { kLockIndexBuffer = 0x40 / 4, kUnlockIndexBuffer = 0x44 / 4 };

static uint32_t ReadNumber(void* file) { return gp4::thiscall_<0x0045a230, uint32_t>(file); }
static float ReadFloat(void* file) { return gp4::thiscall_<0x0045a3f0, float>(file); }
static void NextLine(void* file) { gp4::thiscall_<0x0045a2c0, void>(file); }
static void SkipKeyword(void* file) { gp4::thiscall_<0x0045a330, int32_t>(file); }

// Reads the faces of a mesh part from its file: only their corners, into the index buffer, or everything.
// FUNCTION: GP4 0x00465650
bool __fastcall FUN_00465650(MeshPart* self)
{
    if (self->indicesOnly != 0) {
        uint16_t* index;
        if (self->mesh == 0) return false;
        if (reinterpret_cast<LockBuffer_t>((*reinterpret_cast<void***>(self->mesh))[kLockIndexBuffer])(
                self->mesh, 0, reinterpret_cast<void**>(&index)) < 0) return false;
        for (uint32_t i = 0; i < self->faceCount; i++) {
            uint32_t vertex[3];
            vertex[0] = ReadNumber(self->file);
            vertex[1] = ReadNumber(self->file);
            vertex[2] = ReadNumber(self->file);
            uint32_t fourth = 0;
            if (self->owner->version >= 2) fourth = ReadNumber(self->file);
            NextLine(self->file);
            if (self->mesh != 0) {
                *index++ = static_cast<uint16_t>(vertex[0]);
                *index++ = static_cast<uint16_t>(vertex[1]);
                *index++ = static_cast<uint16_t>(vertex[2]);
            }
            reinterpret_cast<NoteFace_t>(self->owner->vtable[1])(self->owner, 0, self->number, i, self->faceCount, vertex, fourth);
        }
        if (self->mesh != 0) {
            reinterpret_cast<UnlockBuffer_t>((*reinterpret_cast<void***>(self->mesh))[kUnlockIndexBuffer])(self->mesh);
        }
    } else {
        MeshFace* face = self->faces;
        for (uint32_t i = 0; i < self->faceCount; i++, face++) {
            face->vertex[0] = ReadNumber(self->file);
            face->vertex[1] = ReadNumber(self->file);
            face->vertex[2] = ReadNumber(self->file);
            face->unknown10c = ReadNumber(self->file);
            face->unknownEc = ReadNumber(self->file);
            for (uint32_t set = 0; set < self->textureSets; set++) {
                face->texture[set] = ReadNumber(self->file);
                for (int k = 0; k < 6; k++) face->values[k][set] = ReadFloat(self->file);
            }
            NextLine(self->file);
        }
    }
    SkipKeyword(self->file);
    NextLine(self->file);
    return true;
}
GP4_IMPL(0x00465650, FUN_00465650, "thiscall(ptr[0x1d0]:{*bytes, 4:ptr[0x20]:{0:u32{=0x005f0548}, 0x14:u32[0..3]}, 0x1c:u32[0..8], 0x130:nptr[16]:com=ID3DXMesh{faces=2}, 0x180:u32[0..2], 0x184:ptr[0x240]:bytes, 0x1c4:ptr[0x20]:{*bytes, 8:ptr[0x400]:f32, 0x10:u8{=1}, 0x11:u8{=0}}, 0x1c8:u8{=0,1,0xff}}) -> u8; model=0x448f80")

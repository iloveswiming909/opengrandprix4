#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct MenuMeshVertex_005d9720 {  // vertex format 0x142: position, colour, one texture coordinate pair
    float X00;
    float Y04;
    float Z08;
    uint32_t Colour0c;
    float U10;
    float V14;
};
struct MenuMesh_005d9720 {
    uint8_t Unknown00[8];
    IDirect3DVertexBuffer8* VertexBuffer08;
    MenuMeshVertex_005d9720* Vertices0c;  // only while the file is read
    uint8_t Unknown10[0x24];
    uint32_t TriangleCount34;
    uint32_t VertexCount38;
    uint8_t Unknown3c[0x74];
    float CentreXb0;
    float CentreYb4;
    float CentreZb8;
};
#pragma pack(pop)

static_assert(sizeof(MenuMeshVertex_005d9720) == 0x18, "vertex stride");
static_assert(sizeof(MenuMesh_005d9720) == 0xbc, "menu mesh fields");

#define DAT_005fa0cc GP4_GLOBAL(float, 0x005fa0cc)  // 0.5
#define DAT_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)  // 1.0
#define DAT_005fa1c8 GP4_GLOBAL(float, 0x005fa1c8)  // scale of the file's positions
#define DAT_005fab48 GP4_GLOBAL(float, 0x005fab48)  // -1.0

static __forceinline void Read4(void* dest, int32_t stream) {
    gp4::cdecl_<0x005c2890, uint32_t>(dest, 4, 1, stream);  // Stream_ReadBuffer
}

static __forceinline bool Greater(Ext a, Ext b) {
    return (gp4::x87::fcom(a, b) & 0x4100) == 0;
}

static __forceinline float Scaled(float value, float factor) {
    return narrow_f32(ext_f32(value) * ext_f32(factor));
}

static __forceinline float Minus(float a, float b) {
    return narrow_f32(ext_f32(a) - ext_f32(b));
}

// Loads a menu mesh from a ".bin" file: the vertices (position, normal, texture coordinates and, when the
// dword at 0x24 is 0xffffff, a colour; normal and colour are dropped), then groups of triangles. The mesh is
// centred on its bounding box, scaled so that the larger of its two half sizes is 1 and flattened to
// z = 0.11; its triangles are written to a vertex buffer without indices. The last one or two triangles are
// not written: the test for the end of the index list comes after the indices have been taken.
// Callers can read edx after the call, so it is returned as the last callee leaves it.
// FUNCTION: GP4 0x005d9720
uint64_t __fastcall FUN_005d9720(MenuMesh_005d9720* self, uint32_t edx, const char* path) {
    float maxX = 0.0f, maxY = 0.0f, maxZ = 0.0f;
    float minX = 0.0f, minY = 0.0f, minZ = 0.0f;
    bool hasColours = false;

    gp4::Regs regs = {};
    regs.edx = edx;
    const uint32_t openArgs[2] = {reinterpret_cast<uint32_t>(path), 0x0063ea60};
    gp4::call_regs_cdecl(0x005c27a0, regs, openArgs);  // MenuFile_OpenToMemory
    const int32_t stream = static_cast<int32_t>(regs.eax);
    if (stream == 0) {
        return static_cast<uint64_t>(regs.edx) << 32;
    }

    uint32_t dropped;
    gp4::cdecl_<0x005c29c0, int32_t>(stream, 0x24, 0);  // seek
    Read4(&dropped, stream);
    if (dropped == 0xffffff) {
        hasColours = true;
    }
    gp4::cdecl_<0x005c29c0, int32_t>(stream, 0, 0);

    Read4(&self->VertexCount38, stream);
    self->Vertices0c = gp4::cdecl_<0x00446a40, MenuMeshVertex_005d9720*>(self->VertexCount38 *
                                                                        sizeof(MenuMeshVertex_005d9720));
    for (uint32_t i = 0; i < self->VertexCount38; i++) {
        MenuMeshVertex_005d9720* vertex = &self->Vertices0c[i];
        Read4(&vertex->X00, stream);
        Read4(&vertex->Z08, stream);
        Read4(&vertex->Y04, stream);
        Read4(&dropped, stream);
        Read4(&dropped, stream);
        Read4(&dropped, stream);
        Read4(&vertex->U10, stream);
        Read4(&vertex->V14, stream);
        if (hasColours) {
            Read4(&dropped, stream);
        }
        vertex->Colour0c = 0x99ffffff;
        vertex->X00 = Scaled(vertex->X00, DAT_005fa1c8);
        vertex->Y04 = Scaled(vertex->Y04, DAT_005fa1c8);
        vertex->Z08 = Scaled(vertex->Z08, DAT_005fa1c8);
        if (i == 0) {
            maxX = minX = vertex->X00;
            maxY = minY = vertex->Y04;
            maxZ = minZ = vertex->Z08;
        } else {
            if (vertex->X00 > maxX) {
                maxX = vertex->X00;
            } else if (vertex->X00 < minX) {
                minX = vertex->X00;
            }
            if (vertex->Y04 > maxY) {
                maxY = vertex->Y04;
            } else if (vertex->Y04 < minY) {
                minY = vertex->Y04;
            }
            if (vertex->Z08 > maxZ) {
                maxZ = vertex->Z08;
            } else if (vertex->Z08 < minZ) {
                minZ = vertex->Z08;
            }
        }
    }

    const Ext centreX = (ext_f32(minX) + ext_f32(maxX)) * ext_f32(DAT_005fa0cc);
    self->CentreXb0 = narrow_f32(centreX);
    const float centreY = narrow_f32((ext_f32(minY) + ext_f32(maxY)) * ext_f32(DAT_005fa0cc));
    self->CentreYb4 = centreY;
    self->CentreZb8 = narrow_f32((ext_f32(minZ) + ext_f32(maxZ)) * ext_f32(DAT_005fa0cc));
    const float rightExtent = narrow_f32(ext_f32(maxX) - centreX);
    const Ext left = ext_f32(minX) - ext_f32(self->CentreXb0);
    const float topExtent = Minus(maxY, centreY);
    const float bottom = Minus(minY, self->CentreYb4);

    Ext scale;
    if (Greater(ext_f32(rightExtent), ext_f32(topExtent))) {
        const Ext leftExtent = left * ext_f32(DAT_005fab48);
        if (Greater(ext_f32(rightExtent), leftExtent)) {
            scale = ext_f32(DAT_005fa0d0) / ext_f32(rightExtent);
        } else {
            scale = ext_f32(DAT_005fa0d0) / leftExtent;
        }
    } else {
        const Ext bottomExtent = ext_f32(bottom) * ext_f32(DAT_005fab48);
        if (Greater(ext_f32(topExtent), bottomExtent)) {
            scale = ext_f32(DAT_005fa0d0) / ext_f32(topExtent);
        } else {
            scale = ext_f32(DAT_005fa0d0) / bottomExtent;
        }
    }
    for (uint32_t i = 0; i < self->VertexCount38; i++) {
        MenuMeshVertex_005d9720* vertex = &self->Vertices0c[i];
        vertex->X00 = Minus(vertex->X00, self->CentreXb0);
        vertex->Y04 = Minus(vertex->Y04, self->CentreYb4);
        vertex->X00 = narrow_f32(scale * ext_f32(vertex->X00));
        vertex->Y04 = narrow_f32(scale * ext_f32(vertex->Y04));
        vertex->Z08 = 0.11f;
    }

    uint32_t indices[24000];
    int32_t groupCount;
    Read4(&groupCount, stream);
    self->TriangleCount34 = 0;
    uint32_t used = 0;
    for (int32_t group = 0; group < groupCount; group++) {
        uint32_t triangles;
        Read4(&dropped, stream);
        Read4(&triangles, stream);
        for (uint32_t i = 0; i < triangles; i++) {
            uint32_t* corner = &indices[used];
            used += 3;
            for (int32_t j = 0; j < 3; j++) {
                Read4(&corner[j], stream);
            }
        }
        self->TriangleCount34 += triangles;
    }

    const uint32_t triangleSize = 3 * sizeof(MenuMeshVertex_005d9720);
    GP4_D3D_DEVICE->CreateVertexBuffer(self->TriangleCount34 * triangleSize, 8, 0x142, 1, &self->VertexBuffer08);
    if (self->VertexBuffer08 != nullptr) {
        uint8_t* data;
        self->VertexBuffer08->Lock(0, self->TriangleCount34 * triangleSize, &data, 0);
        MenuMeshVertex_005d9720* out = reinterpret_cast<MenuMeshVertex_005d9720*>(data);
        uint32_t next = 0;
        for (uint32_t triangle = 0; triangle < self->TriangleCount34; triangle += 2) {
            const uint32_t indexCount = self->TriangleCount34 * 3;
            uint32_t corners[6];
            for (int32_t j = 0; j < 6; j++) {
                if (next < indexCount) {
                    corners[j] = indices[next++];
                }
            }
            if (next < indexCount) {
                for (int32_t j = 0; j < 6; j++) {
                    *out++ = self->Vertices0c[corners[j]];
                }
            }
        }
        self->VertexBuffer08->Unlock();
    }

    gp4::cdecl_<0x005c2940, int32_t>(stream);
    regs.edx = reinterpret_cast<uint32_t>(self->Vertices0c);
    const uint32_t freeArgs[1] = {regs.edx};
    gp4::call_regs_cdecl(0x00446a60, regs, freeArgs);
    self->Vertices0c = nullptr;
    return static_cast<uint64_t>(regs.edx) << 32;
}
// The first letter of the path picks the file image: A three vertices with colours, B four without, C none,
// D one; Z is an empty file, so its open fails.
#define COORD "f32[-1000..1000]"
#define FILE_A "A*!:buf[0xc8]:{0:u32{=3}, 4*27/4:" COORD ", 0x24:u32{=0xffffff}, 0x70:u32{=0,1,2}, 0x74:u32, 0x78:u32{=2}, " \
    "0x7c*6/4:u32[0..2], 0x94:u32, 0x98:u32{=0,1,2,3}, 0x9c*9/4:u32[0..2]}"
#define FILE_B "B*!:buf[0xe8]:{0:u32{=4}, 4*32/4:" COORD ", 0x84:i32{=0xffffffff,1,2}, 0x88:u32, 0x8c:u32{=4}, " \
    "0x90*12/4:u32[0..3], 0xc0:u32, 0xc4:u32{=0,1,2}, 0xc8*6/4:u32[0..3]}"
#define FILE_C "C*!:buf[0x40]:{4:u32{=0,1}, 8:u32, 0xc:u32{=0,1}, 0x24:u32{=0,0xffffff}}"
#define FILE_D "D*!:buf[0x50]:{0:u32{=1}, 4*8/4:" COORD ", 0x24:u32{=0,1}, 0x28:u32, 0x2c:u32{=1,2}}"
GP4_IMPL(0x005d9720, FUN_005d9720,
    "thiscall(ptr[0xc0]:{*bytes, 8:u32{=0}}, ptr[0x10]:{0:u8{=0x41,0x41,0x42,0x42,0x43,0x44,0x5a}, 1:u8{=0x2e}, 2:u8{=0x62}}) -> void; "
    "globals=layout=d3ddev_00b2e808; comfail=off:IDirect3DVertexBuffer8::Lock; "
    "files={" FILE_A ", " FILE_B ", " FILE_C ", " FILE_D ", *!:empty}")

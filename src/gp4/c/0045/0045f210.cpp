#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f0548.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::fcom;
using gp4::x87::narrow_f32;

const int32_t kGridCells = 400;        // 20 by 20, one mesh object per cell

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct GridMesh {
    Class_005f0548 Base;
    float Header298[3];
};
struct TextureOwner { uint8_t Unknown00[4]; void* Manager04; };
struct MeshObjectState { uint32_t Flags00; uint8_t Unknown04[0x10]; };
struct MeshObjectTables { MeshObjectState* States00; };
struct MeshObject {
    uint8_t Unknown00[8];
    MeshObjectTables* Tables08;
    uint32_t Index0c;
    uint8_t Unknown10[0x24];
};
struct FileVertex { float X00, Y04, Z08, U0c, V10; };
struct FileTriangle {
    uint32_t Vertices00[3];
    uint32_t Texture0c;
    int32_t Cell10;
};
struct PartVertex {
    float X00, Y04, Z08;
    uint32_t Normal0c[3];
    uint32_t Colours18[2];
    float U20;
    uint8_t Unknown24[0x1c];
    float V40;
    uint8_t Unknown44[0x1c];
};
struct PartSubset {
    uint32_t Texture00;
    uint8_t Unknown04[0x1c];
    uint32_t Material20;
    int32_t Object24;
    uint8_t Unknown28[4];
    uint32_t FirstTriangle2c;
    uint32_t TriangleCount30;
    uint8_t Unknown34[8];
    uint32_t Index3c;
};
struct MeshPart {
    uint8_t Unknown000[0x174];
    PartSubset* Subsets174;
    uint8_t Unknown178[0x10];
    PartVertex* Vertices188;
    uint32_t (*Indices18c)[3];
    int32_t* TriangleObjects190;
    uint32_t* TriangleSubsets194;
};
#pragma pack(pop)
static_assert(sizeof(PartVertex) == 0x60 && sizeof(PartSubset) == 0x40, "part records");

static void* Allocate(uint32_t bytes) {
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, bytes);
}

static uint32_t ReadInt(void* parser) { return gp4::thiscall_<0x0045a230, uint32_t>(parser); }
static float ReadFloat(void* parser) { return gp4::thiscall_<0x0045a3f0, float>(parser); }
static void SkipLine(void* parser) { gp4::thiscall_<0x0045a2c0, void>(parser); }

static bool Greater(float a, float b) { return (fcom(ext_f32(a), ext_f32(b)) & 0x4100) == 0; }
static bool Less(float a, float b) { return (fcom(ext_f32(a), ext_f32(b)) & 0x500) == 0x100; }

static float Min3(float a, float b, float c) {
    const float least = Greater(c, b) ? b : c;
    return Less(a, least) ? a : least;
}

static int32_t Truncate(const Ext& value) {        // _ftol
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static MeshObject* ObjectAt(const Class_005f0548* mesh, uint32_t index) {
    return index < mesh->group_1b0 ? static_cast<MeshObject*>(mesh->object_1b4) + index : nullptr;
}

// Reads the vertices and keeps their extent in x and z.
struct Extent { float MinX, MaxX, MinZ, MaxZ; };
static FileVertex* ReadVertices(void* parser, uint32_t count, Extent* extent) {
    FileVertex* vertices = static_cast<FileVertex*>(Allocate(count * sizeof(FileVertex)));
    extent->MinX = 3.402823466e+38f;
    extent->MaxX = -3.402823466e+38f;
    extent->MinZ = 3.402823466e+38f;
    extent->MaxZ = -3.402823466e+38f;
    for (uint32_t i = 0; i < count; i++) {
        FileVertex* vertex = &vertices[i];
        vertex->X00 = ReadFloat(parser);
        vertex->Y04 = ReadFloat(parser);
        vertex->Z08 = ReadFloat(parser);
        vertex->U0c = ReadFloat(parser);
        vertex->V10 = ReadFloat(parser);
        SkipLine(parser);
        if (Greater(vertex->X00, extent->MaxX)) extent->MaxX = vertex->X00;
        if (Greater(vertex->Z08, extent->MaxZ)) extent->MaxZ = vertex->Z08;
        if (Less(vertex->X00, extent->MinX)) extent->MinX = vertex->X00;
        if (Less(vertex->Z08, extent->MinZ)) extent->MinZ = vertex->Z08;
    }
    return vertices;
}

// Loads a flat mesh from the parser (three header floats, counts, textures, vertices, triangles per texture) into one
// part, sorts its triangles by texture and grid cell and gives every used cell of the 20 by 20 grid a subset.
// Always returns false.
// FUNCTION: GP4 0x0045f210
uint8_t __fastcall FUN_0045f210(GridMesh* self, void* /*edx*/, void* parser, int32_t /*option*/) {
    Class_005f0548* mesh = &self->Base;
    self->Header298[0] = ReadFloat(parser);
    self->Header298[1] = ReadFloat(parser);
    self->Header298[2] = ReadFloat(parser);
    SkipLine(parser);
    const uint32_t vertexCount = ReadInt(parser);
    const uint32_t triangleCount = ReadInt(parser);
    const uint32_t textureCount = ReadInt(parser);
    SkipLine(parser);
    gp4::thiscall_<0x00456ab0, void>(mesh);                                // release the old mesh

    TextureOwner* owner = static_cast<TextureOwner*>(mesh->owner);
    uint32_t* trianglesPerTexture = static_cast<uint32_t*>(Allocate(textureCount * 4));
    for (uint32_t i = 0; i < textureCount; i++) {
        gp4::thiscall_<0x0045a490, void>(parser);                          // TextParser_ReadToken
        trianglesPerTexture[i] = ReadInt(parser);
        SkipLine(parser);
        const int32_t texture = gp4::thiscall_<0x00450710, int32_t>(       // GetTextureIndex
            owner->Manager04, static_cast<char*>(parser) + 0x12, 2, 0x7fffffff, 0x7fffffff, 0, 0, 0);
        gp4::thiscall_<0x00456e40, void>(mesh, texture, 1);
    }

    // A black material; its alphas and first dword stay as they are.
    float* material = GP4_ARRAY(float, 0x009fb450);
    GP4_GLOBAL(uint32_t, 0x009fb498) = 0;
    GP4_GLOBAL(uint32_t, 0x009fb49c) = 0;
    GP4_GLOBAL(uint8_t, 0x009fb4a0) = 0;
    GP4_GLOBAL(float, 0x009fb464) = 0.0f;
    GP4_GLOBAL(float, 0x009fb468) = 0.0f;
    GP4_GLOBAL(float, 0x009fb46c) = 0.0f;
    GP4_GLOBAL(float, 0x009fb454) = 0.0f;
    GP4_GLOBAL(float, 0x009fb458) = 0.0f;
    GP4_GLOBAL(float, 0x009fb45c) = 0.0f;
    GP4_GLOBAL(float, 0x009fb474) = 0.0f;
    GP4_GLOBAL(float, 0x009fb478) = 0.0f;
    GP4_GLOBAL(float, 0x009fb47c) = 0.0f;
    GP4_GLOBAL(float, 0x009fb484) = 0.0f;
    GP4_GLOBAL(float, 0x009fb488) = 0.0f;
    GP4_GLOBAL(float, 0x009fb48c) = 0.0f;
    GP4_GLOBAL(float, 0x009fb494) = 0.0f;
    const int32_t materialIndex = gp4::thiscall_<0x00450b20, int32_t>(owner->Manager04, material, 0);
    gp4::thiscall_<0x00456f50, int32_t>(mesh, materialIndex, 1);

    Extent extent;
    FileVertex* vertices = ReadVertices(parser, vertexCount, &extent);
    const Ext width = ext_f32(extent.MaxX) - ext_f32(extent.MinX);
    const float depth = narrow_f32(ext_f32(extent.MaxZ) - ext_f32(extent.MinZ));
    const Ext side = (fcom(width, ext_f32(depth)) & 0x4100) == 0 ? width : ext_f32(depth);
    const float cellSize = narrow_f32(side * ext_f32(GP4_GLOBAL(float, 0x005f0628)));

    int32_t cell = kGridCells;
    gp4::thiscall_<0x00456ad0, void>(mesh, kGridCells);
    gp4::cdecl_<0x00456cb0, void>(mesh, 1, 5);                             // one part with shader 5

    FileTriangle* triangles = static_cast<FileTriangle*>(Allocate(triangleCount * sizeof(FileTriangle)));
    int32_t used = 0;
    for (uint32_t texture = 0; texture < textureCount; texture++) {
        const uint32_t count = trianglesPerTexture[texture];
        if (count == 0) continue;
        const float scale = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0428)) / ext_f32(cellSize));
        FileTriangle* triangle = &triangles[used];
        used += count;
        for (uint32_t n = count; n != 0; n--, triangle++) {
            const uint32_t a = ReadInt(parser);
            const uint32_t b = ReadInt(parser);
            const uint32_t c = ReadInt(parser);
            SkipLine(parser);
            triangle->Vertices00[0] = a;
            triangle->Vertices00[1] = b;
            triangle->Vertices00[2] = c;
            const float x = Min3(vertices[a].X00, vertices[b].X00, vertices[c].X00);
            const float z = Min3(vertices[a].Z08, vertices[b].Z08, vertices[c].Z08);
            const int32_t row = Truncate((ext_f32(z) - ext_f32(extent.MinZ)) * ext_f32(scale));
            const int32_t column = Truncate((ext_f32(x) - ext_f32(extent.MinX)) * ext_f32(scale));
            cell = column + row * 20;
            if (cell > kGridCells - 1) cell = kGridCells - 1;
            else if (cell < 0) cell = 0;
            triangle->Cell10 = cell;
            triangle->Texture0c = texture;
        }
    }
    gp4::cdecl_<0x005daeba, void>(triangles, used, sizeof(FileTriangle), 0x0045f1d0);   // qsort by texture, cell

    // The first triangle of every subset (a run with one texture in one cell).
    uint32_t* subsetStarts = static_cast<uint32_t*>(Allocate(triangleCount * 4));
    uint32_t subsetCount = 0;
    uint32_t lastTexture = 0xffffffff;
    int32_t lastCell = -1;
    for (uint32_t i = 0; i < triangleCount; i++) {
        if (triangles[i].Cell10 != lastCell || triangles[i].Texture0c != lastTexture) {
            lastCell = triangles[i].Cell10;
            lastTexture = triangles[i].Texture0c;
            subsetStarts[subsetCount++] = i;
        }
    }

    gp4::thiscall_<0x004683c0, void>(mesh->records, vertexCount, triangleCount, subsetCount, 0);
    const MeshPart* part = reinterpret_cast<const MeshPart*>(mesh->records);
    PartVertex* partVertices = part->Vertices188;
    uint32_t (*indices)[3] = part->Indices18c;
    int32_t* triangleObjects = part->TriangleObjects190;
    PartSubset* subsets = part->Subsets174;
    uint32_t* triangleSubsets = part->TriangleSubsets194;
    for (uint32_t i = 0; i < vertexCount; i++) {
        PartVertex* out = &partVertices[i];
        out->X00 = vertices[i].X00;
        out->Y04 = vertices[i].Y04;
        out->Z08 = vertices[i].Z08;
        for (int k = 0; k < 3; k++) out->Normal0c[k] = 0;
        out->Colours18[0] = 0xffffffff;
        out->Colours18[1] = 0xffffffff;
        out->U20 = vertices[i].U0c;
        out->V40 = vertices[i].V10;
    }

    uint32_t subset = 0;
    subsets[0].FirstTriangle2c = 0;
    subsets[0].TriangleCount30 = 0;
    for (uint32_t i = 0; i < triangleCount; i++) {
        if (subset + 1 < subsetCount && subsetStarts[subset + 1] == i) {
            subset++;
            subsets[subset].FirstTriangle2c = i;
            subsets[subset].TriangleCount30 = 0;
        }
        subsets[subset].TriangleCount30++;
        for (int k = 0; k < 3; k++) indices[i][k] = triangles[i].Vertices00[k];
        triangleObjects[i] = triangles[i].Cell10;
        triangleSubsets[i] = subset;
    }
    for (uint32_t i = 0; i < subsetCount; i++) {
        const FileTriangle* first = &triangles[subsetStarts[i]];
        subsets[i].Index3c = i;
        subsets[i].Material20 = 0;
        subsets[i].Texture00 = first->Texture0c;
        subsets[i].Object24 = first->Cell10;
    }
    gp4::thiscall_<0x00468580, int32_t>(mesh->records);

    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    heapFree(getProcessHeap(), 0, subsetStarts);
    heapFree(getProcessHeap(), 0, triangles);
    heapFree(getProcessHeap(), 0, vertices);
    heapFree(getProcessHeap(), 0, trianglesPerTexture);
    gp4::thiscall_<0x00456df0, void>(mesh);

    // The original reuses the variable: only the objects before the last triangle's cell get the flag (all 400
    // without triangles).
    for (int32_t i = 0; i < cell; i++) {
        const MeshObject* object = ObjectAt(mesh, i);
        object->Tables08->States00[object->Index0c].Flags00 |= 4;
    }
    return 0;
}
// A binary stream of 12 vertices, three textures and 8 triangles (3, none and 5). The last vertex is the farthest in
// x and z and the last triangle has all its corners there, which gives a cell beyond the grid.
GP4_IMPL(0x0045f210, FUN_0045f210,
         "thiscall(ptr[0x2a8]:{0:u32{=0x005f060c}, 0x18:i32{=0,1,2}, 0x1ac:ptr[0x10]:{4:ptr[0xbc0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32[0..2], 0xc:u32{=0,1}, 0x18:u32{=0,8,0x10,0x20}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x2c:ptr[0x80]:{0*32/4:u32{=0}}@heap, "
         "0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, 0x38:u32{=0xffffffff}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x44:u32{=32}, "
         "0x14b*4/1:u8{=0x41,0x42}, 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}, "
         "0xb80:u32{=2}, 0xb84:u32{=2}, 0xb90*2/4:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98*2/4:i32{=-1,0,1}, "
         "0xba0:u32{=2}, 0xba8:ptr[0x18]:{4:u32{=0,1}, 0x10:u32{=0,1}}@heap, 0xbac:i32{=-1,0,1}}, "
         "8:ptr[16]:com=IDirect3DDevice8}, 0x224:f32{=1.0}, 0x22c*4/4:u32{=3}, 0x280:f32{=1.0}, 0x294:u8{=1}}, "
         "ptr[0x214]:{8:ptr[0x1a0]:{0*3/4:f32[-10..10], 0xc:u32{=12}, 0x10:u32{=8}, 0x14:u32{=3}, "
         "0x18:u32{=0x742e6722}, 0x1c:u16{=0x6167}, 0x1e:u8{=0x22}, 0x1f:u32{=3}, 0x23:u32{=0x742e6822}, 0x27:u16{=0x6167}, 0x29:u8{=0x22}, 0x2a:u32{=0}, "
         "0x2e:u32{=0x742e6922}, 0x32:u16{=0x6167}, 0x34:u8{=0x22}, 0x35:u32{=5}, "
         "0x39*60/4:f32[-100..100], 0x115:f32{=150.0,300.0}, 0x11d:f32{=200.0,400.0}, "
         "0x129*21/4:u32[0..11], 0x17d*3/4:u32{=11,11,11,11,11,2}}, 0x10:u8{=1}}, i32) -> u8; "
         "gfields={0x009fb450*21/4:u32[0..4], "
         "0x009fb3f8*20/4:ptr[0x20]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 4:u8{=1,2}, 5:u8{=1,2}, 0xc:u32{=0x112,0x212}}, "
         "0x00a05c28:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c3c:u32{=0}}; files={*!:empty}; "
         "comfail=off; maxinsn=16000000; wall=3600")

#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef void* (__stdcall *GetProcessHeapFn)();
typedef void* (__stdcall *HeapAllocFn)(void* heap, uint32_t flags, uint32_t bytes);
typedef int (__stdcall *HeapFreeFn)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
// Node of the vertex list built by 0x00459a40 (0x6c bytes).
struct VertexNode_00459be0 {
    uint32_t Pos[3];
    float Normal[3];
    uint8_t Unknown18[0x48];
    int32_t Key60;
    int32_t Refs64;
    VertexNode_00459be0* Next68;
};
struct VertexList_00459be0 {
    uint32_t Unknown00;
    VertexNode_00459be0* First04;
    int32_t Count08;
};
struct Triangle_00459be0 {
    int32_t Index[3];
    uint8_t Unknown0c[0x108];
};
struct Vec_00459be0 {
    float X, Y, Z;
};
struct RawVec_00459be0 {
    uint32_t X, Y, Z;
};
#pragma pack(pop)

// Recomputes the smoothed vertex normals of the list: vertices with the same key and
// (nearly) the same position share one accumulator, each face normal is added to its
// three corners, and every node gets the negated, renormalised average.
// FUNCTION: GP4 0x00459be0
void __fastcall FUN_00459be0(VertexList_00459be0* self, void* /*edx*/, const Triangle_00459be0* tris,
                             int triCount) {
    using namespace gp4::x87;
    const GetProcessHeapFn getHeap = GP4_IAT(GetProcessHeapFn, 0x005f02a4);
    const HeapAllocFn heapAlloc = GP4_IAT(HeapAllocFn, 0x005f02a8);

    RawVec_00459be0* positions = (RawVec_00459be0*)heapAlloc(getHeap(), 0, self->Count08 * 12);
    {
        RawVec_00459be0* out = positions;
        for (VertexNode_00459be0* node = self->First04; node != nullptr; node = node->Next68) {
            out->X = node->Pos[0];
            out->Y = node->Pos[1];
            out->Z = node->Pos[2];
            ++out;
        }
    }
    int32_t* remap = (int32_t*)heapAlloc(getHeap(), 0, self->Count08 << 2);
    int32_t* refs = (int32_t*)heapAlloc(getHeap(), 0, self->Count08 << 2);
    int count = 0;
    Vec_00459be0* normals = (Vec_00459be0*)gp4::cdecl_<0x005dbeed, void*>(self->Count08 * 12);
    int32_t* keys = (int32_t*)GP4_IAT(HeapAllocFn, 0x005f02a8)(GP4_IAT(GetProcessHeapFn, 0x005f02a4)(), 0,
                                                              self->Count08 << 2);
    {
        int32_t* slot = remap;
        for (VertexNode_00459be0* node = self->First04; node != nullptr; node = node->Next68) {
            const float* pos = (const float*)node->Pos;
            int j = 0;
            for (; j < count; ++j) {
                if (keys[j] == node->Key60) {
                    Ext z = ext_f32(normals[j].Z) - ext_f32(pos[2]);
                    Ext y = ext_f32(normals[j].Y) - ext_f32(pos[1]);
                    Ext x = ext_f32(normals[j].X) - ext_f32(pos[0]);
                    Ext dist = x * x + z * z + y * y;
                    if ((fcom(dist, ext_f32(GP4_GLOBAL(float, 0x005f057c))) & 0x500) == 0x100) {
                        *slot = j;
                        break;
                    }
                }
            }
            if (j == count) {
                *slot = j;
                keys[j] = node->Key60;
                RawVec_00459be0* dst = (RawVec_00459be0*)&normals[j];
                dst->X = node->Pos[0];
                dst->Y = node->Pos[1];
                dst->Z = node->Pos[2];
                ++count;
            }
            ++slot;
        }
    }
    for (int i = 0; i < count; ++i) {
        RawVec_00459be0* dst = (RawVec_00459be0*)&normals[i];
        dst->X = 0;
        dst->Y = 0;
        dst->Z = 0;
        refs[i] = 0;
    }
    if (triCount > 0) {
        const Triangle_00459be0* tri = tris;
        int left = triCount;
        do {
            const float* p0 = (const float*)&positions[tri->Index[0]];
            const float* p1 = (const float*)&positions[tri->Index[1]];
            Ext a = ext_f32(p0[0]) - ext_f32(p1[0]);
            Ext b = ext_f32(p0[1]) - ext_f32(p1[1]);
            Ext c = ext_f32(p0[2]) - ext_f32(p1[2]);
            const float* p2 = (const float*)&positions[tri->Index[2]];
            float dx = narrow_f32(ext_f32(p2[0]) - ext_f32(p1[0]));
            float dy = narrow_f32(ext_f32(p2[1]) - ext_f32(p1[1]));
            Ext e = ext_f32(p2[2]) - ext_f32(p1[2]);
            float nx = narrow_f32(e * b - ext_f32(dy) * c);
            float ny = narrow_f32(ext_f32(dx) * c - e * a);
            Ext nz = a * ext_f32(dy) - ext_f32(dx) * b;
            Ext len = fsqrt(nz * nz + ext_f32(ny) * ext_f32(ny) + ext_f32(nx) * ext_f32(nx));
            if ((fcom(len, ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x4100) == 0) {
                Ext inv = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / len;
                nx = narrow_f32(ext_f32(nx) * inv);
                ny = narrow_f32(ext_f32(ny) * inv);
                nz = nz * inv;
            } else {
                nz = ext_f32(GP4_GLOBAL(float, 0x005f0420));
                ny = 0.0f;
                nx = 0.0f;
            }
            for (int k = 0; k < 3; ++k) {
                normals[remap[tri->Index[k]]].X = narrow_f32(ext_f32(nx) + ext_f32(normals[remap[tri->Index[k]]].X));
                normals[remap[tri->Index[k]]].Y = narrow_f32(ext_f32(ny) + ext_f32(normals[remap[tri->Index[k]]].Y));
                normals[remap[tri->Index[k]]].Z = narrow_f32(nz + ext_f32(normals[remap[tri->Index[k]]].Z));
                ++refs[remap[tri->Index[k]]];
            }
            ++tri;
        } while (--left != 0);
    }
    for (int i = 0; i < count; ++i) {
        normals[i].X = narrow_f32(ext_f32(normals[i].X) / ext_i32(refs[i]));
        normals[i].Y = narrow_f32(ext_f32(normals[i].Y) / ext_i32(refs[i]));
        Ext z = ext_f32(normals[i].Z) / ext_i32(refs[i]);
        normals[i].Z = narrow_f32(z);
        Ext y = ext_f32(normals[i].Y);
        Ext x = ext_f32(normals[i].X);
        Ext len = fsqrt(z * z + x * x + y * y);
        Ext inv = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / len;
        normals[i].X = narrow_f32(inv * ext_f32(normals[i].X));
        normals[i].Y = narrow_f32(inv * ext_f32(normals[i].Y));
        normals[i].Z = narrow_f32(inv * ext_f32(normals[i].Z));
    }
    {
        int32_t* slot = remap;
        for (VertexNode_00459be0* node = self->First04; node != nullptr; node = node->Next68) {
            node->Normal[0] = narrow_f32(fchs(ext_f32(normals[*slot].X)));
            ++slot;
            node->Normal[1] = narrow_f32(fchs(ext_f32(normals[slot[-1]].Y)));
            node->Normal[2] = narrow_f32(fchs(ext_f32(normals[slot[-1]].Z)));
        }
    }
    GP4_IAT(HeapFreeFn, 0x005f02a0)(GP4_IAT(GetProcessHeapFn, 0x005f02a4)(), 0, keys);
    const HeapFreeFn heapFree = GP4_IAT(HeapFreeFn, 0x005f02a0);
    const GetProcessHeapFn getHeap2 = GP4_IAT(GetProcessHeapFn, 0x005f02a4);
    heapFree(getHeap2(), 0, refs);
    heapFree(getHeap2(), 0, positions);
    heapFree(getHeap2(), 0, normals);
    heapFree(getHeap2(), 0, remap);
}
GP4_IMPL(0x00459be0, FUN_00459be0,
         "thiscall(ptr[0x10]:{4:ptr[0x6c]:{0*3/4:f32{=0.0,1.0,-2.5},0x60:u32{=0,1},0x68:ptr[0x6c]:{0*3/4:f32{=0.0,1.0,-2.5},0x60:u32{=0,1},0x68:ptr[0x6c]:{0*3/4:f32{=0.0,1.0,-2.5},0x60:u32{=0,1},0x68:u32{=0}}}},8:u32{=3,4}}, ptr[0x340]:{0*3/0x114:u32[0..2],4*3/0x114:u32[0..2],8*3/0x114:u32[0..2]}, i32[0..3]) -> void")

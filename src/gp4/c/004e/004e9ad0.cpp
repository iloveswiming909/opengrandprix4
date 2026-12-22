#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004e9ad0 {
    int32_t Size0;          // +0x00 map size / Src34, Out24 record count (32-byte records)
    int32_t Count4;         // +0x04 number of rows
    int32_t Count8;         // +0x08 Idx18 holds 3*Count8 int16 indices
    int32_t* Lens0c;        // +0x0c per-row element counts
    int32_t** RowsA10;      // +0x10 per-row arrays of 12-byte triples
    int32_t** RowsB14;      // +0x14 per-row arrays of 12-byte triples (flag only)
    int16_t* Idx18;         // +0x18 indices remapped through the id map
    uint8_t Unknown1c[8];
    void* Out24;            // +0x24 out: Size0 records of 32 bytes
    uint8_t Unknown28[0xc];
    int32_t* Src34;         // +0x34 flat array of Size0 records of 32 bytes
    uint8_t Unknown38[4];
    int32_t** Rows3c;       // +0x3c per-row arrays of 8-byte pairs {key, float}
    int32_t NumEq40;        // +0x40 count of elements equal to DAT_005f0428
    int32_t* EqIds44;       // +0x44 row index per equal element
    int32_t* EqTriples48;   // +0x48 triples of equal elements (from RowsA10)
    int32_t* EqTriplesB4c;  // +0x4c triples of equal elements (from RowsB14, flag only)
    int32_t** NeqTriples50; // +0x50 per-row triples of non-equal elements (from RowsA10)
    int32_t** NeqTriplesB54;// +0x54 per-row triples of non-equal elements (from RowsB14, flag only)
    int32_t** NeqF4_58;     // +0x58 per-row float bits of non-equal elements
    int32_t** NeqIds5c;     // +0x5c per-row keys, then remapped through the id map
    int32_t* Counts60;      // +0x60 per-row counts of non-equal elements
};
#pragma pack(pop)

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)

typedef void*(__stdcall* GetHeapFn)();
typedef void*(__stdcall* AllocFn)(void*, uint32_t, uint32_t);
typedef int(__stdcall* FreeFn)(void*, uint32_t, void*);

// FUNCTION: GP4 0x004e9ad0
int32_t __fastcall Mesh_BuildVertexRemap(Unknown_004e9ad0* self, void* /*edx*/, int32_t flag) {
    const GetHeapFn getHeap = GP4_IAT(GetHeapFn, 0x5f02a4);
    const AllocFn heapAlloc = GP4_IAT(AllocFn, 0x5f02a8);
    const FreeFn heapFree = GP4_IAT(FreeFn, 0x5f02a0);
    int32_t* slot = &flag;  // the original reuses the argument slot as its next-id local

    self->NumEq40 = 0;
    int32_t* rowFill = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)self->Count4 << 2);
    for (int32_t i = 0; i < self->Count4; i++)
        for (int32_t j = 0; j < self->Lens0c[i]; j++)
            if (*(float*)((uint8_t*)self->Rows3c[i] + j * 8 + 4) == DAT_005f0428)
                self->NumEq40++;

    self->EqTriples48 = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)self->NumEq40 * 0xc);
    self->EqIds44 = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)self->NumEq40 << 2);
    int32_t* eqKeys = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)self->NumEq40 << 2);
    self->Counts60 = (int32_t*)gp4::thiscall_<0x004ea0b0, int32_t>(self);
    self->NeqTriples50 = (int32_t**)heapAlloc(getHeap(), 0, (uint32_t)self->Count4 << 2);
    self->NeqF4_58 = (int32_t**)heapAlloc(getHeap(), 0, (uint32_t)self->Count4 << 2);
    self->NeqIds5c = (int32_t**)heapAlloc(getHeap(), 0, (uint32_t)self->Count4 << 2);
    if (flag != 0) {
        self->EqTriplesB4c = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)self->NumEq40 * 0xc);
        self->NeqTriplesB54 = (int32_t**)heapAlloc(getHeap(), 0, (uint32_t)self->Count4 << 2);
    }
    for (int32_t i = 0; i < self->Count4; i++) {
        int32_t n = self->Counts60[i];
        if (n == 0) {
            self->NeqTriples50[i] = 0;
            self->NeqF4_58[i] = 0;
            self->NeqIds5c[i] = 0;
            if (flag != 0) self->NeqTriplesB54[i] = 0;
        } else {
            self->NeqTriples50[i] = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)n * 0xc);
            self->NeqF4_58[i] = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)n << 2);
            self->NeqIds5c[i] = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)n << 2);
            if (flag != 0) self->NeqTriplesB54[i] = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)n * 0xc);
        }
    }
    for (int32_t i = 0; i < self->Count4; i++) rowFill[i] = 0;

    int32_t k2 = 0;
    for (int32_t i = 0; i < self->Count4; i++) {
        for (int32_t j = 0; j < self->Lens0c[i]; j++) {
            const int32_t* a = self->RowsA10[i] + j * 3;
            const uint8_t* pair = (uint8_t*)self->Rows3c[i] + j * 8;
            if (*(float*)(pair + 4) == DAT_005f0428) {
                int32_t* dst = self->EqTriples48 + k2 * 3;
                dst[0] = a[0]; dst[1] = a[1]; dst[2] = a[2];
                if (flag != 0) {
                    const int32_t* b = self->RowsB14[i] + j * 3;
                    int32_t* db = self->EqTriplesB4c + k2 * 3;
                    db[0] = b[0]; db[1] = b[1]; db[2] = b[2];
                }
                self->EqIds44[k2] = i;
                eqKeys[k2] = *(const int32_t*)pair;
                k2++;
            } else {
                int32_t k = rowFill[i];
                int32_t* dst = self->NeqTriples50[i] + k * 3;
                dst[0] = a[0]; dst[1] = a[1]; dst[2] = a[2];
                if (flag != 0) {
                    const int32_t* b = self->RowsB14[i] + j * 3;
                    int32_t* db = self->NeqTriplesB54[i] + k * 3;
                    db[0] = b[0]; db[1] = b[1]; db[2] = b[2];
                }
                self->NeqF4_58[i][k] = *(const int32_t*)(pair + 4);
                self->NeqIds5c[i][k] = *(const int32_t*)pair;
                rowFill[i] = k + 1;
            }
        }
    }

    int32_t* map = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)self->Size0 << 2);
    for (int32_t i = 0; i < self->Size0; i++) map[i] = -1;
    *slot = self->NumEq40;
    for (int32_t k = 0; k < self->NumEq40; k++) map[eqKeys[k]] = k;
    for (int32_t i = 0; i < self->Count4; i++)
        for (int32_t j = 0; j < self->Counts60[i]; j++) {
            int32_t e = self->NeqIds5c[i][j];
            if (map[e] == -1) map[e] = (*slot)++;
        }
    for (int32_t i = 0; i < self->Count4; i++)
        for (int32_t j = 0; j < self->Counts60[i]; j++)
            self->NeqIds5c[i][j] = map[self->NeqIds5c[i][j]];
    for (int32_t i = 0; i < self->Count8 * 3; i++)
        self->Idx18[i] = (int16_t)map[self->Idx18[i]];

    self->Out24 = heapAlloc(getHeap(), 0, (uint32_t)self->Size0 << 5);
    for (int32_t i = 0; i < self->Size0; i++) {
        int32_t* rec = (int32_t*)self->Out24 + i * 8;
        rec[0] = 0; rec[1] = 0; rec[2] = 0;
        const int32_t* src = self->Src34 + i * 8;
        int32_t* dst = (int32_t*)self->Out24 + map[i] * 8;
        dst[3] = src[3]; dst[4] = src[4]; dst[5] = src[5];
        dst[6] = src[6]; dst[7] = src[7];
    }

    heapFree(getHeap(), 0, map);
    heapFree(getHeap(), 0, rowFill);
    return heapFree(getHeap(), 0, eqKeys);
}
GP4_IMPL(0x004e9ad0, Mesh_BuildVertexRemap, "thiscall(ptr[0x100]:{0:i32{=4}, 4:i32{=1}, 8:i32[0..4], 0xc:ptr[0x40]:i32{=4}, 0x10:ptr[0x40]:{0:ptr[0x40]:bytes}, 0x14:ptr[0x40]:{0:ptr[0x40]:bytes}, 0x18:ptr[0x40]:i16[0..3], 0x34:ptr[0x80]:bytes, 0x3c:ptr[0x40]:{0:ptr[0x40]:{0:i32{=0}, 8:i32{=1}, 16:i32{=2}, 24:i32{=3}, 4:f32{=0.0,1.0,-1.0}, 12:f32{=0.0,1.0,-1.0}, 20:f32{=0.0,1.0,-1.0}, 28:f32{=0.0,1.0,-1.0}}}}, i32{=0,1}) -> i32")

#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_004ea160 {
    int32_t Count0;                // 0x00: 0x20-byte record count (Buf24 init)
    int32_t Count4;                // 0x04: matrix rows / Lens entries
    int32_t Count8;                // 0x08: index count; byte size = Count8 * 6
    int32_t* Lens;                 // 0x0c: per-row vertex counts
    int32_t** Arr10;               // 0x10: per-row transformed positions
    int32_t** Arr14;               // 0x14: per-row transformed normals
    uint8_t* Src;                  // 0x18: index data source (Count8*6 bytes)
    uint8_t Unk1c[8];              // 0x1c
    uint8_t* Buf24;                // 0x24: Count0 records of 0x20 bytes
    uint8_t Unk28[0xc];            // 0x28
    float* Vecs;                   // 0x34: 0x20-byte records (vec3 at +0, vec3 at +0xc)
    float* Mats;                   // 0x38: per-row 4x4 matrices (0x40 bytes)
    int32_t** Idx;                 // 0x3c: per-row arrays of 8-byte pairs (index at +0)
    uint8_t Unk40[0x24];           // 0x40
    uint8_t Unk64[4];              // 0x64: out slot for CreateTrackedVertexBuffer
    IDirect3DIndexBuffer8* Obj68;  // 0x68: out slot for FUN_0044f220 (index buffer)
    uint8_t Unk6c[5];              // 0x6c
    uint8_t Flag71;                // 0x71
    uint8_t Unk72[0x12];           // 0x72
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Ctx_004ea160 {
    uint8_t Unk00[4];
    void* Manager04;               // 0x04: buffer-manager object (device owner)
};
#pragma pack(pop)

typedef void* (__stdcall* GetHeapFn)();
typedef void* (__stdcall* AllocFn)(void*, uint32_t, uint32_t);

// FUNCTION: GP4 0x004ea160
int32_t __fastcall FUN_004ea160(Unknown_004ea160* self, void* /*edx*/, Ctx_004ea160* ctx, int32_t flag) {
    const GetHeapFn getHeap = GP4_IAT(GetHeapFn, 0x5f02a4);
    const AllocFn heapAlloc = GP4_IAT(AllocFn, 0x5f02a8);

    self->Arr10 = (int32_t**)heapAlloc(getHeap(), 0, (uint32_t)self->Count4 << 2);
    self->Arr14 = (int32_t**)heapAlloc(getHeap(), 0, (uint32_t)self->Count4 << 2);
    for (int32_t i = 0; i < self->Count4; i++) {
        const int32_t lens = self->Lens[i];
        if (lens == 0) {
            self->Arr10[i] = 0;
            self->Arr14[i] = 0;
        } else {
            self->Arr10[i] = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)lens * 12);
            self->Arr14[i] = (int32_t*)heapAlloc(getHeap(), 0, (uint32_t)lens * 12);
        }
    }

    for (int32_t i = 0; i < self->Count4; i++) {
        const int32_t lens = self->Lens[i];
        if (lens <= 0) {
            continue;
        }
        const float* row = self->Mats + i * 0x10;
        const uint8_t* idxRow = (const uint8_t*)self->Idx[i];
        for (int32_t j = 0; j < lens; j++) {
            const int32_t idx = *(const int32_t*)(idxRow + j * 8);
            const float* rec = (const float*)((const uint8_t*)self->Vecs + idx * 0x20);
            float* outA = (float*)((uint8_t*)self->Arr10[i] + j * 12);
            float* outB = (float*)((uint8_t*)self->Arr14[i] + j * 12);
            gp4::x87::Ext acc = gp4::x87::ext_f32(row[8]) * gp4::x87::ext_f32(rec[2]);
            acc = acc + gp4::x87::ext_f32(row[4]) * gp4::x87::ext_f32(rec[1]);
            acc = acc + gp4::x87::ext_f32(rec[0]) * gp4::x87::ext_f32(row[0]);
            acc = acc + gp4::x87::ext_f32(row[12]);
            outA[0] = gp4::x87::narrow_f32(acc);
            acc = gp4::x87::ext_f32(row[9]) * gp4::x87::ext_f32(rec[2]);
            acc = acc + gp4::x87::ext_f32(row[5]) * gp4::x87::ext_f32(rec[1]);
            acc = acc + gp4::x87::ext_f32(row[1]) * gp4::x87::ext_f32(rec[0]);
            acc = acc + gp4::x87::ext_f32(row[13]);
            outA[1] = gp4::x87::narrow_f32(acc);
            acc = gp4::x87::ext_f32(row[10]) * gp4::x87::ext_f32(rec[2]);
            acc = acc + gp4::x87::ext_f32(row[6]) * gp4::x87::ext_f32(rec[1]);
            acc = acc + gp4::x87::ext_f32(row[2]) * gp4::x87::ext_f32(rec[0]);
            acc = acc + gp4::x87::ext_f32(row[14]);
            outA[2] = gp4::x87::narrow_f32(acc);
            acc = gp4::x87::ext_f32(row[8]) * gp4::x87::ext_f32(rec[5]);
            acc = acc + gp4::x87::ext_f32(row[4]) * gp4::x87::ext_f32(rec[4]);
            acc = acc + gp4::x87::ext_f32(rec[3]) * gp4::x87::ext_f32(row[0]);
            outB[0] = gp4::x87::narrow_f32(acc);
            acc = gp4::x87::ext_f32(row[9]) * gp4::x87::ext_f32(rec[5]);
            acc = acc + gp4::x87::ext_f32(row[5]) * gp4::x87::ext_f32(rec[4]);
            acc = acc + gp4::x87::ext_f32(row[1]) * gp4::x87::ext_f32(rec[3]);
            outB[1] = gp4::x87::narrow_f32(acc);
            acc = gp4::x87::ext_f32(row[10]) * gp4::x87::ext_f32(rec[5]);
            acc = acc + gp4::x87::ext_f32(row[6]) * gp4::x87::ext_f32(rec[4]);
            acc = acc + gp4::x87::ext_f32(row[2]) * gp4::x87::ext_f32(rec[3]);
            outB[2] = gp4::x87::narrow_f32(acc);
        }
    }

    if (self->Flag71 != 0) {
        gp4::thiscall_<0x004e9ad0, int32_t>(self, 1);
    }

    if ((flag & 0xff) == 0) {
        const int32_t hr = gp4::thiscall_<0x0044f0a0, int32_t>(ctx->Manager04,
            self->Count0 * 0x20, 8, 0x112, 0, (int32_t)((uint8_t*)self + 0x64), 0x664148);
        if (hr != 0) {
            return (int32_t)0x80004005;
        }
    }

    const int32_t hr = gp4::thiscall_<0x0044f220, int32_t>(ctx->Manager04,
        self->Count8 * 6, 8, 0x65, 0, (uint32_t*)&self->Obj68, 0x664148);
    if (hr != 0) {
        return (int32_t)0x80004005;
    }

    uint8_t* data = nullptr;
    const int32_t lockHr = self->Obj68->Lock(0, (uint32_t)(self->Count8 * 6), &data, 0);
    if (lockHr != 0) {
        return (int32_t)0x80004005;
    }
    uint32_t* d32 = (uint32_t*)data;
    const uint32_t* s32 = (const uint32_t*)self->Src;
    int32_t quads = (self->Count8 * 6) >> 2;
    while (quads-- > 0) {
        *d32++ = *s32++;
    }
    uint8_t* d8 = (uint8_t*)d32;
    const uint8_t* s8 = (const uint8_t*)s32;
    int32_t rem = (self->Count8 * 6) & 3;
    while (rem-- > 0) {
        *d8++ = *s8++;
    }
    self->Obj68->Unlock();

    if (self->Buf24 == nullptr) {
        void* heap = getHeap();
        self->Buf24 = (uint8_t*)heapAlloc(heap, 0, (uint32_t)self->Count0 << 5);
        for (int32_t k = 0; k < self->Count0; k++) {
            uint32_t* dst = (uint32_t*)(self->Buf24 + k * 0x20);
            const uint32_t* src = (const uint32_t*)((const uint8_t*)self->Vecs + k * 0x20);
            dst[0] = 0;
            dst[1] = 0;
            dst[2] = 0;
            dst[3] = 0;
            dst[4] = 0;
            dst[5] = 0;
            dst[6] = src[6];
            dst[7] = src[7];
        }
    }
    return 0;
}
GP4_IMPL(0x004ea160, FUN_004ea160, "thiscall(ptr[0x100]:{0:i32[0..4], 4:i32[0..2], 8:i32[1..4], 0xc:ptr[0x40]:i32[0..4], 0x10:ptr[0x40]:bytes, 0x14:ptr[0x40]:bytes, 0x18:ptr[0x40]:i16[0..3], 0x24:nptr[0x80]:bytes, 0x34:ptr[0x80]:f32{=0.0,1.0}, 0x38:ptr[0x80]:f32{=0.0,1.0}, 0x3c:ptr[0x40]:{0*4/4:ptr[0x40]:i32[0..3]}, 0x71:u8{=0,1}}, ptr[0x10]:{4:ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb80:u32{=0}, 0xb84:u32{=2}, 0xb90:u32{=0}, 0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98:i32{=-1}, 0xb9c:i32{=-1,0,1}}}, i32[0..1]) -> i32")

#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#define g_bCrewSys_TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)

#pragma pack(push, 1)
struct Unknown_004f9aa0 {
    uint8_t Unknown00[0x10];
    uint8_t* Table10;      // n30 bytes
    int32_t* Weights14;    // n30 dwords: per-slot weight
    int32_t* Offsets18;    // n30 dwords: prefix sums of Weights14
    int32_t* Indices1c;    // n54 dwords: slot index per expanded entry
    int32_t* Kinds20;      // n30 dwords: 0 / 1 / (2 if g_bCrewSys_TeamPitCrewMode else 1)
    void* Ptr24;
    void* Ptr28;
    void* Ptr2c;
    int32_t Count30;       // n30
    int32_t GroupA34;
    int32_t GroupB38;
    int32_t GroupC3c;
    uint8_t Unknown40[4];
    int32_t WeightA44;
    int32_t WeightB48;
    int32_t WeightC4c;
    int32_t WeightRest50;
    int32_t Count54;       // n54
    uint8_t Unknown58[0x78];
    void* PtrD0;
    void* PtrD4;
    void* PtrD8;
    void* PtrDC;
    void* PtrE0;
    uint8_t UnknownE4[0x118];
    void* Ptr1fc;
    void* Ptr200;
    void* Ptr204;
    void* Ptr208;
    void* Ptr20c;
    void* Ptr210;
    void* Ptr214;
    uint8_t* Recs218;      // n54 records of 0xa0 bytes
    uint8_t Unknown21c[0x434];
    uint8_t* Recs650;      // n54 records of 0x20 bytes
    uint8_t* Recs654;      // n54 records of 0x18 bytes
    void* Ptr658;
    void* Ptr65c;
    void* Ptr660;
    void* Ptr664;
};
#pragma pack(pop)

// (Re)allocates every table of the object from Count30/Count54, fills the
// weight/offset/index/kind tables from the three group counts and seeds the
// n54 records at Recs218/Recs650/Recs654. Returns the last HeapAlloc result
// (Table10), which the caller reads.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bCrewSys_TeamPitCrewMode.
// FUNCTION: GP4 0x004f9aa0
int32_t __fastcall RenderObject_AllocAll(Unknown_004f9aa0* self, void* /*edx*/) {
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    const int32_t n = self->Count30;
    const int32_t m = self->Count54;

    self->Weights14 = static_cast<int32_t*>(heapAlloc(getHeap(), 0, n * 4));
    self->Offsets18 = static_cast<int32_t*>(heapAlloc(getHeap(), 0, n * 4));
    self->Indices1c = static_cast<int32_t*>(heapAlloc(getHeap(), 0, m * 4));
    self->Kinds20   = static_cast<int32_t*>(heapAlloc(getHeap(), 0, n * 4));

    for (int32_t i = 0; i < self->GroupA34; ++i) {
        self->Weights14[i] = self->WeightA44;
    }
    for (int32_t i = self->GroupA34; i < self->GroupA34 + self->GroupB38; ++i) {
        self->Weights14[i] = self->WeightB48;
    }
    for (int32_t i = self->GroupA34 + self->GroupB38;
         i < self->GroupA34 + self->GroupB38 + self->GroupC3c; ++i) {
        self->Weights14[i] = self->WeightC4c;
    }
    for (int32_t i = self->GroupA34 + self->GroupB38 + self->GroupC3c; i < n; ++i) {
        self->Weights14[i] = self->WeightRest50;
    }

    int32_t sum = 0;
    for (int32_t i = 0; i < n; ++i) {
        self->Offsets18[i] = sum;
        sum += self->Weights14[i];
    }

    for (int32_t i = 0; i < n; ++i) {
        for (int32_t j = 0; j < self->Weights14[i]; ++j) {
            self->Indices1c[self->Offsets18[i] + j] = i;
        }
    }

    const int32_t used = self->GroupA34 + self->GroupB38 + self->GroupC3c;
    for (int32_t i = 0; i < n; ++i) {
        if (i < self->GroupA34) {
            self->Kinds20[i] = 0;
        }
        if (self->GroupA34 <= i && i < used) {
            self->Kinds20[i] = 1;
        }
        if (used <= i) {
            self->Kinds20[i] = (g_bCrewSys_TeamPitCrewMode != 0) ? 2 : 1;
        }
    }

    self->PtrD0  = heapAlloc(getHeap(), 0, m * 4);
    self->PtrD4  = heapAlloc(getHeap(), 0, m * 4);
    self->PtrD8  = heapAlloc(getHeap(), 0, m * 4);
    self->PtrDC  = heapAlloc(getHeap(), 0, m);
    self->PtrE0  = heapAlloc(getHeap(), 0, m);
    self->Ptr1fc = heapAlloc(getHeap(), 0, n);
    self->Ptr200 = heapAlloc(getHeap(), 0, n);
    self->Ptr204 = heapAlloc(getHeap(), 0, n);
    self->Ptr208 = heapAlloc(getHeap(), 0, n);
    self->Ptr20c = heapAlloc(getHeap(), 0, m);
    self->Ptr210 = heapAlloc(getHeap(), 0, m * 0x40);
    self->Ptr214 = heapAlloc(getHeap(), 0, m);
    self->Ptr24  = heapAlloc(getHeap(), 0, m);
    self->Ptr28  = heapAlloc(getHeap(), 0, m);
    self->Ptr2c  = heapAlloc(getHeap(), 0, m * 4);
    self->Recs218 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, m * 0xa0));
    GP4_GLOBAL(void*, 0x00aa0820) = heapAlloc(getHeap(), 0, n * 0xc);
    GP4_GLOBAL(void*, 0x00aa1ae8) = heapAlloc(getHeap(), 0, n * 0x40);
    self->Recs650 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, m * 0x20));
    self->Recs654 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, m * 0x18));
    self->Ptr658 = heapAlloc(getHeap(), 0, n * 4);
    self->Ptr65c = heapAlloc(getHeap(), 0, m * 4);
    self->Ptr660 = heapAlloc(getHeap(), 0, m * 4);
    self->Ptr664 = heapAlloc(getHeap(), 0, m);

    for (int32_t i = 0; i < m; ++i) {
        uint32_t* big = reinterpret_cast<uint32_t*>(self->Recs218 + i * 0xa0);
        for (int32_t k = 0; k < 0x28; ++k) {
            big[k] = 0;
        }
        uint8_t* r0 = self->Recs650 + i * 0x20;
        *reinterpret_cast<uint32_t*>(r0 + 0x00) = 0xffffffff;
        *reinterpret_cast<uint32_t*>(r0 + 0x04) = 0;
        *reinterpret_cast<uint32_t*>(r0 + 0x08) = 0;
        r0[0x0c] = 1;
        r0[0x0d] = 0;
        *reinterpret_cast<uint32_t*>(r0 + 0x10) = 0xffffffff;
        *reinterpret_cast<uint32_t*>(r0 + 0x14) = 0;
        *reinterpret_cast<uint32_t*>(r0 + 0x18) = 0xffffffff;
        *reinterpret_cast<uint32_t*>(r0 + 0x1c) = 0;
        uint8_t* r1 = self->Recs654 + i * 0x18;
        *reinterpret_cast<uint32_t*>(r1 + 0x00) = 0xffffffff;
        *reinterpret_cast<uint32_t*>(r1 + 0x04) = 0;
        *reinterpret_cast<uint32_t*>(r1 + 0x08) = 0;
        r1[0x0c] = 0;
        r1[0x0d] = 0;
        *reinterpret_cast<uint32_t*>(r1 + 0x10) = 0xffffffff;
        *reinterpret_cast<uint32_t*>(r1 + 0x14) = 0;
    }

    self->Table10 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, n));
    return reinterpret_cast<int32_t>(self->Table10);
}
GP4_IMPL(0x004f9aa0, RenderObject_AllocAll,
         "thiscall(ptr[0x670]:{0x30:i32[6..10], 0x34:i32[0..2], 0x38:i32[0..2], 0x3c:i32[0..2], 0x44:i32[0..1], 0x48:i32[0..1], 0x4c:i32[0..1], 0x50:i32[0..1], 0x54:i32[10..14]}) -> i32; gfields={0x00aa1b54:u8{=0,1}}")

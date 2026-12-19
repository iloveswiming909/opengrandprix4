#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct Unknown_004ea740 {
    uint8_t Unknown00[8];
    int32_t Count08;
    int32_t Value0c;
    uint8_t Unknown10[4];
    int32_t Last14;
    int32_t* Pairs18;
    uint8_t Unknown1c[0x20];
    int32_t* Recs3c;
    uint8_t* Marks40;
};
#pragma pack(pop)

// Sets the entry count (+8), a value (+0xc) and count-1 (+0x14), allocates three process-heap arrays
// (0x60-byte records at +0x3c, 8-byte pairs at +0x18, one byte each at +0x40) and resets them: the first five
// dwords of every record to 0, both dwords of every pair to -1, every mark byte to 0xff.
// FUNCTION: GP4 0x004ea740
void __fastcall FUN_004ea740(Unknown_004ea740* self, void* /*edx*/, int32_t count, int32_t value) {
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    self->Count08 = count;
    self->Value0c = value;
    self->Last14 = count - 1;
    self->Recs3c = static_cast<int32_t*>(heapAlloc(getHeap(), 0, count * 0x60));
    self->Pairs18 = static_cast<int32_t*>(heapAlloc(getHeap(), 0, self->Count08 << 3));
    self->Marks40 = static_cast<uint8_t*>(heapAlloc(getHeap(), 0, self->Count08));
    for (int i = 0; i < self->Count08; i++) {
        int32_t* rec = reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(self->Recs3c) + i * 0x60);
        rec[1] = 0;
        rec[2] = 0;
        rec[0] = 0;
        rec[4] = 0;
        rec[3] = 0;
        self->Pairs18[i * 2] = -1;
        self->Pairs18[i * 2 + 1] = -1;
        self->Marks40[i] = 0xff;
    }
}
GP4_IMPL(0x004ea740, FUN_004ea740, "thiscall(ptr[0x60]:bytes, i32[0..6], i32) -> void")

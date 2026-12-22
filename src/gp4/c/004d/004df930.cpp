#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void* hHeap, uint32_t dwFlags, uint32_t dwBytes);

#pragma pack(push, 1)
struct Unknown_4df930 {
    uint8_t  f00;        // 0x00
    uint8_t  pad01[3];   // 0x01
    uint32_t f04;        // 0x04
    uint32_t f08;        // 0x08
    uint32_t f0c;        // 0x0c
    uint8_t  f10;        // 0x10
    uint8_t  pad11[3];   // 0x11
    uint32_t f14;        // 0x14
    uint32_t f18;        // 0x18
    uint32_t f1c;        // 0x1c
    uint32_t f20;        // 0x20
    uint32_t count1;     // 0x24
    uint32_t* recs1;     // 0x28
    uint32_t* recs2;     // 0x2c
    uint32_t count2;     // 0x30
    uint32_t cap1;       // 0x34
    uint32_t* arr1;      // 0x38
    uint32_t* arr2;      // 0x3c
};
#pragma pack(pop)

// FUNCTION: GP4 0x004df930
int __fastcall FUN_004df930(Unknown_4df930* self, void* /*edx*/, int count1, int count2,
                            int a3, int a4, int a5, int a6) {
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);

    self->f18 = (uint32_t)a3;
    self->f1c = (uint32_t)a4;
    self->f10 = (uint8_t)a5;
    self->count2 = (uint32_t)count2;
    self->count1 = (uint32_t)count1;
    self->f14 = (uint32_t)a6;
    self->f20 = 0;

    void* heap = getHeap();
    self->recs1 = (uint32_t*)heapAlloc(heap, 0, (uint32_t)count1 * 0x38);
    for (int i = 0; i < count1; ++i) {
        uint32_t* p = self->recs1 + i * 0xe;
        for (int j = 0; j < 0xe; ++j) p[j] = 0;
    }

    heap = getHeap();
    self->recs2 = (uint32_t*)heapAlloc(heap, 0, (uint32_t)count2 * 0x38);
    for (int i = 0; i < count2; ++i) {
        uint32_t* p = self->recs2 + i * 0xe;
        for (int j = 0; j < 0xe; ++j) p[j] = 0;
    }

    self->cap1 = (uint32_t)count1;
    heap = getHeap();
    self->arr1 = (uint32_t*)heapAlloc(heap, 0, (uint32_t)count1 * 8);
    for (uint32_t i = 0; i < self->cap1; ++i) {
        self->arr1[i * 2] = 0;
        self->arr1[i * 2 + 1] = 0;
    }

    heap = getHeap();
    self->arr2 = (uint32_t*)heapAlloc(heap, 0, (uint32_t)count2 * 8);
    for (int i = 0; i < count2; ++i) {
        self->arr2[i * 2] = 0;
        self->arr2[i * 2 + 1] = 0;
    }

    self->f0c = 0;
    self->f08 = 0;
    self->f04 = 0;
    self->f00 = 0;
    return 0;
}
GP4_IMPL(0x004df930, FUN_004df930,
         "thiscall(ptr[0x100]:bytes, i32[0..256], i32{=0x12c,0}, i32, i32, i32, i32) -> i32")

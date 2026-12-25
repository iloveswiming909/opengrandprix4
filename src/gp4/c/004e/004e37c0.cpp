#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Item_004e37c0 {
    uint8_t Unknown00[0x10];
    uint32_t Value10;
    void* Buffer14;
    uint8_t Flag18;
    uint8_t Flag19;
    uint8_t Unknown1a[0x30 - 0x1a];
    void* Buffer30;
    uint8_t Unknown34[0x38 - 0x34];
};
struct Unknown_004e37c0 {
    uint8_t Unknown00[0x2c];
    Item_004e37c0* Items2c;
    int32_t Count30;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);

// Frees the two heap buffers (+0x14, +0x30) of item `index` (0x38 bytes each) and clears its fields, when the
// index is in range and the first buffer is allocated.
// FUNCTION: GP4 0x004e37c0
void __fastcall FUN_004e37c0(Unknown_004e37c0* self, void* /*edx*/, int32_t index) {
    if (index >= 0 && index < self->Count30) {
        if (self->Items2c[index].Buffer14 != 0) {
            const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
            const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
            heapFree(getProcessHeap(), 0, self->Items2c[index].Buffer14);
            self->Items2c[index].Buffer14 = 0;
            if (self->Items2c[index].Buffer30 != 0) {
                heapFree(getProcessHeap(), 0, self->Items2c[index].Buffer30);
                self->Items2c[index].Buffer30 = 0;
            }
            self->Items2c[index].Value10 = 0;
            self->Items2c[index].Flag18 = 0;
            self->Items2c[index].Flag19 = 0;
        }
    }
}
GP4_IMPL(0x004e37c0, FUN_004e37c0, "thiscall(ptr[0x40]:{0x2c:ptr[0xe0]:{0*56:u32, 0x14*4/0x38:nptr[8]:bytes, 0x30*4/0x38:nptr[8]:bytes}, 0x30:i32[0..4]}, i32[-2..3]) -> void")

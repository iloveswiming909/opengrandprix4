#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_0044bf00_Item {
    uint32_t Unknown00;
    int Unknown04;
    int Unknown08;
    uint8_t Unknown0c[4];
    float Key10;
    uint8_t Unknown14[0x58 - 0x14];
};
struct Unknown_0044bf00 {
    uint8_t Unknown0000[0x24a8];
    uint32_t Count24a8;
    uint32_t Capacity24ac;
    Unknown_0044bf00_Item* Items24b0;
    int* Order24b4;
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void*, unsigned long, unsigned long);
typedef void* (__stdcall* HeapReAlloc_t)(void*, unsigned long, void*, unsigned long);

// Appends a 0x58-byte record (two ints and the float sort key at +0x10) and its index to the
// order array, growing both arrays by 0x400 entries when full.
// FUNCTION: GP4 0x0044bf00
void __fastcall FUN_0044bf00(Unknown_0044bf00* self, void* /*edx*/, int value04, float key, int value08) {
    if (self->Count24a8 >= self->Capacity24ac) {
        self->Capacity24ac += 0x400;
        if (self->Items24b0 == 0) {
            self->Items24b0 = (Unknown_0044bf00_Item*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(
                GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Capacity24ac * 0x58);
        } else {
            self->Items24b0 = (Unknown_0044bf00_Item*)GP4_IAT(HeapReAlloc_t, 0x005f029c)(
                GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Items24b0, self->Capacity24ac * 0x58);
        }
        if (self->Order24b4 == 0) {
            self->Order24b4 = (int*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(
                GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Capacity24ac * 4);
        } else {
            self->Order24b4 = (int*)GP4_IAT(HeapReAlloc_t, 0x005f029c)(
                GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Order24b4, self->Capacity24ac * 4);
        }
    }
    self->Items24b0[self->Count24a8].Unknown00 = 0;
    self->Items24b0[self->Count24a8].Unknown04 = value04;
    self->Items24b0[self->Count24a8].Key10 = key;
    self->Items24b0[self->Count24a8].Unknown08 = value08;
    self->Order24b4[self->Count24a8] = self->Count24a8;
    self->Count24a8++;
}
GP4_IMPL(0x0044bf00, FUN_0044bf00, "thiscall(ptr[0x24b8]:layout=drawqueue_0044bd00, i32, f32, i32) -> void")

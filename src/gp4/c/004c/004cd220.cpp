#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

// Constructor: runs the base constructor Class_005f0f38_Constructor, stamps the two vtables (+0 and +0xc), then allocates a
// 16-byte block from the process heap and builds a SlotTable (0x20 slots) in it; the pointer (null when the
// allocation fails) goes to +0x108 and +0x10c is set to 0xffff.
// FUNCTION: GP4 0x004cd220
uint8_t* __fastcall FUN_004cd220(uint8_t* self, void* /*edx*/, int a, int b) {
    gp4::thiscall_<0x004d4800, int>(self, a, b, 0, 7, 0x28);
    GP4_FIELD(uint32_t, self, 0) = 0x005f0e3c;
    GP4_FIELD(uint32_t, self, 0xc) = 0x005f0e34;
    void* block = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 0x10);
    uint32_t table = 0;
    if (block != nullptr) {
        table = gp4::thiscall_<0x005a7ab0, uint32_t>(block, 0x20);
    }
    GP4_FIELD(uint32_t, self, 0x108) = table;
    GP4_FIELD(uint16_t, self, 0x10c) = 0xffff;
    return self;
}
GP4_IMPL(0x004cd220, FUN_004cd220, "thiscall(ptr[0x120]:bytes, i32, i32) -> i32; allocfail=@8")

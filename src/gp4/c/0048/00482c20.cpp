#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00482c20 {
    uint8_t* Cursor00;
    uint8_t Unknown04[0x64];
    uint32_t Field68;
    uint32_t Field6c;
    uint32_t Field70;
    uint32_t Field74;
    uint32_t Field78;
    uint32_t Field7c;
    uint32_t Field80;
    uint32_t Field84;
    uint8_t Unknown88[4];
    uint32_t Field8c;
    uint8_t Unknown90[0x40400];
    uint32_t Field40490;
    uint32_t Field40494;
    uint8_t Unknown40498[4];
    uint32_t Field4049c;
    uint8_t Unknown404a0[4];
    uint32_t Field404a4;
    uint32_t Field404a8;
    uint32_t Field404ac;
    uint32_t Field404b0;
    uint8_t Unknown404b4[4];
    void* Heap404b8;
    uint8_t Field404bc;
};
#pragma pack(pop)

typedef void*(__stdcall* GetHeapFn)();
typedef void*(__stdcall* HeapAllocFn)(void*, uint32_t, uint32_t);

// Constructor: sets the default sizes (0x40, 8, 0x200), clears the counters, allocates a 0x1000-byte
// heap block and points the cursor at +0x490. Returns this.
// FUNCTION: GP4 0x00482c20
int __fastcall FUN_00482c20(Unknown_00482c20* self, void* /*edx*/) {
    self->Field6c = 0x40;
    self->Field70 = 0x40;
    self->Field74 = 8;
    self->Field78 = 8;
    self->Field404ac = 0;
    self->Field404b0 = 0;
    self->Field404a4 = 0;
    self->Field404a8 = 0;
    self->Field4049c = 0;
    self->Field68 = 0;
    self->Field8c = 0;
    self->Field7c = 0x200;
    self->Field40490 = 0;
    self->Field40494 = 0;
    self->Field80 = 0x200;
    self->Field84 = 0x200;
    void* heap = GP4_IAT(GetHeapFn, 0x5f02a4)();
    self->Heap404b8 = GP4_IAT(HeapAllocFn, 0x5f02a8)(heap, 0, 0x1000);
    self->Cursor00 = (uint8_t*)self + 0x490;
    self->Field404bc = 0;
    return (int)self;
}
GP4_IMPL(0x00482c20, FUN_00482c20, "thiscall(ptr[0x40500]:bytes) -> i32")

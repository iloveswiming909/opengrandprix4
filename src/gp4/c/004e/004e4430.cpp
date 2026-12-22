#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeapFn)();
typedef int32_t (__stdcall *HeapFreeFn)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
// Growable vector of dwords backed by process-heap blocks (see 0x004e43d0).
struct Unknown_004e4430 {
    uint32_t Vptr00;
    void** Items04;
    int32_t Count08;
    int32_t Field0c;
};
#pragma pack(pop)

// Deleting destructor: stamps the vtable, frees every non-null item and the item array, and frees
// the object itself when bit 0 of flags is set; returns this.
// FUNCTION: GP4 0x004e4430
Unknown_004e4430* __fastcall Class_005f0f80_DeletingDestructor(Unknown_004e4430* self, void* /*edx*/, uint8_t flags) {
    self->Vptr00 = 0x005f0f80;
    for (int32_t i = 0; i < self->Count08; i++) {
        void* p = self->Items04[i];
        if (p != nullptr) {
            GP4_IAT(HeapFreeFn, 0x005f02a0)(GP4_IAT(GetProcessHeapFn, 0x005f02a4)(), 0u, p);
            self->Items04[i] = nullptr;
        }
    }
    void* items = self->Items04;
    self->Field0c = 0;
    GP4_IAT(HeapFreeFn, 0x005f02a0)(GP4_IAT(GetProcessHeapFn, 0x005f02a4)(), 0u, items);
    self->Items04 = nullptr;
    if (flags & 1) {
        GP4_IAT(HeapFreeFn, 0x005f02a0)(GP4_IAT(GetProcessHeapFn, 0x005f02a4)(), 0u, self);
    }
    return self;
}
GP4_IMPL(0x004e4430, Class_005f0f80_DeletingDestructor, "thiscall(ptr[0x10]:{4:ptr[0x40]:u32{=0,0x2000}, 8:i32[0..8]}, i32) -> u32")

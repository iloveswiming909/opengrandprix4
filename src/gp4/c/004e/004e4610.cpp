#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int32_t(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Unknown_004e4610 {
    int32_t Count00;
    void* Block04;
    void** Table08;
};
#pragma pack(pop)

static void freeBlock(void* mem) {
    GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, mem);
}

// Releases a table built by 0x004e45a0: frees every non-null pointer of the pointer table at +8 (Count00 entries,
// each cleared), then the table itself, then the block at +4, clearing the fields.
// FUNCTION: GP4 0x004e4610
void __fastcall FUN_004e4610(Unknown_004e4610* self, void* /*edx*/) {
    if (self->Table08 != nullptr) {
        for (int32_t i = 0; i < self->Count00; i++) {
            void* p = self->Table08[i];
            if (p != nullptr) {
                freeBlock(p);
                self->Table08[i] = nullptr;
            }
        }
        if (self->Table08 != nullptr) {
            freeBlock(self->Table08);
            self->Table08 = nullptr;
        }
    }
    if (self->Block04 != nullptr) {
        freeBlock(self->Block04);
        self->Block04 = nullptr;
    }
}
GP4_IMPL(0x004e4610, FUN_004e4610, "thiscall(ptr[0x20]:{0:i32[0..4], 4:nptr[0x20]:bytes, 8:nptr[0x40]:{0*4/4:nptr[0x20]:bytes}}) -> void")

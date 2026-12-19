#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Unknown_004e40a0 {
    int32_t Count00;
    uint8_t Unknown04[0x10];
    void* Block14;
    uint8_t Unknown18[4];
    void* Block1c;
    void** Table20;
    void* Block24;
};
#pragma pack(pop)

// Frees the heap blocks owned by the object: every block of the pointer table at +0x20 (Count00 entries) and
// the table itself, then the blocks at +0x1c, +0x24 and +0x14, clearing each pointer.
// FUNCTION: GP4 0x004e40a0
void __fastcall FUN_004e40a0(Unknown_004e40a0* self, void* /*edx*/) {
    HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    if (self->Table20 != nullptr) {
        int32_t i = 0;
        if (self->Count00 > 0) {
            do {
                void* block = self->Table20[i];
                if (block != nullptr) {
                    heapFree(getProcessHeap(), 0, block);
                    self->Table20[i] = nullptr;
                }
                i++;
            } while (i < self->Count00);
        }
        if (self->Table20 != nullptr) {
            heapFree(getProcessHeap(), 0, self->Table20);
            self->Table20 = nullptr;
        }
    }
    if (self->Block1c != nullptr) {
        heapFree(getProcessHeap(), 0, self->Block1c);
        self->Block1c = nullptr;
    }
    if (self->Block24 != nullptr) {
        heapFree(getProcessHeap(), 0, self->Block24);
        self->Block24 = nullptr;
    }
    if (self->Block14 != nullptr) {
        heapFree(getProcessHeap(), 0, self->Block14);
        self->Block14 = nullptr;
    }
}
GP4_IMPL(0x004e40a0, FUN_004e40a0, "thiscall(ptr[0x40]:{0:i32[-1..6], 0x14:ptr[0x40]:bytes, 0x1c:nptr[0x40]:bytes, 0x20:nptr[0x40]:{0*6/4:nptr[0x40]:bytes}, 0x24:nptr[0x40]:bytes}) -> void")

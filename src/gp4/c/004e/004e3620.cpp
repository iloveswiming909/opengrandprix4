#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Entry_004e3620 {
    int32_t Count00;
    uint8_t* Block04;
};

struct Object_004e3620 {
    uint8_t Unknown00[0x30];
    int32_t Count30;
    uint8_t Unknown34[8];
    Entry_004e3620* Entries3c;
};
#pragma pack(pop)

typedef int (__stdcall *HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef void* (__stdcall *GetProcessHeap_t)(void);

// Frees the four pointer fields of each 0x50-byte record in one entry's block, then the block itself,
// and clears the entry. The error-path return values are the original's register artefacts.
// FUNCTION: GP4 0x004e3620
int __fastcall FUN_004e3620(Object_004e3620* self, void* /*edx*/, int index) {
    if (index < 0 || index >= self->Count30) {
        return 0;
    }

    Entry_004e3620* entry = self->Entries3c + index;
    if (entry->Block04 == nullptr) {
        return reinterpret_cast<int>(entry);
    }

    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    for (int i = 0; i < entry->Count00; i++) {
        uint8_t* record = entry->Block04 + i * 0x50;

        void* mem = *reinterpret_cast<void**>(record + 0x48);
        if (mem != nullptr) {
            heapFree(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, mem);
            *reinterpret_cast<void**>(record + 0x48) = nullptr;
        }

        mem = *reinterpret_cast<void**>(record + 0x4c);
        if (mem != nullptr) {
            heapFree(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, mem);
            *reinterpret_cast<void**>(record + 0x4c) = nullptr;
        }

        mem = *reinterpret_cast<void**>(record + 0x44);
        if (mem != nullptr) {
            heapFree(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, mem);
            *reinterpret_cast<void**>(record + 0x44) = nullptr;
        }

        mem = *reinterpret_cast<void**>(record + 0x1c);
        if (mem != nullptr) {
            heapFree(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, mem);
            *reinterpret_cast<void**>(record + 0x1c) = nullptr;
        }
    }

    const int freed = heapFree(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, entry->Block04);
    entry->Block04 = nullptr;
    entry->Count00 = 0;
    return freed;
}
GP4_IMPL(0x004e3620, FUN_004e3620, "thiscall(ptr[0x40]:{0x30:i32{=3}, 0x3c:ptr[0x18]:{0:i32[0..2], 4:nptr[0xa0]:{0x1c:nptr[4]:bytes, 0x44:nptr[4]:bytes, 0x48:nptr[4]:bytes, 0x4c:nptr[4]:bytes, 0x6c:nptr[4]:bytes, 0x94:nptr[4]:bytes, 0x98:nptr[4]:bytes, 0x9c:nptr[4]:bytes}, 8:i32[0..2], 12:nptr[0xa0]:{0x1c:nptr[4]:bytes, 0x44:nptr[4]:bytes, 0x48:nptr[4]:bytes, 0x4c:nptr[4]:bytes, 0x6c:nptr[4]:bytes, 0x94:nptr[4]:bytes, 0x98:nptr[4]:bytes, 0x9c:nptr[4]:bytes}, 16:i32[0..2], 20:nptr[0xa0]:{0x1c:nptr[4]:bytes, 0x44:nptr[4]:bytes, 0x48:nptr[4]:bytes, 0x4c:nptr[4]:bytes, 0x6c:nptr[4]:bytes, 0x94:nptr[4]:bytes, 0x98:nptr[4]:bytes, 0x9c:nptr[4]:bytes}}}, i32[0..2]) -> i32")

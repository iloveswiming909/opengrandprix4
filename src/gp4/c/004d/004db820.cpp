#include <gp4/gp4.h>

typedef void* (__stdcall *GetProcessHeap_t)();
typedef int (__stdcall *HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Unknown_004db820 {
    uint8_t Unknown00[8];
    int Count08;
    uint8_t Unknown0c[0x24];
    void* Block30;
    uint8_t Unknown34[0x38];
    void* Block6c;
};

struct Entry_004db820 {
    uint8_t Unknown00[0x20];
    int Count20;
    void* Block24;
    void* Block28;
};
#pragma pack(pop)

// Frees the nested process-heap blocks held by the object and clears each pointer.
// Written as a regs routine: callers read ecx (the preserved this pointer) and edx
// (left as zero by the final HeapFree call).
// FUNCTION: GP4 0x004db820
void __cdecl FUN_004db820(gp4::Regs* r) {
    Unknown_004db820* self = reinterpret_cast<Unknown_004db820*>(r->ecx);
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    uint32_t result = GP4_GLOBAL(uint32_t, 0x00a94bac);
    uint32_t outputEcx = reinterpret_cast<uint32_t>(self);

    if (GP4_GLOBAL(uint32_t, 0x00a94bac) != 0) {
        result = gp4::thiscall_<0x004e8ae0, int>(self->Block6c);
        GP4_GLOBAL(uint32_t, 0x00a94bac) = 0;
        GP4_GLOBAL(uint32_t, 0x00a94ba4) = 0;
        GP4_GLOBAL(uint32_t, 0x00a94ba8) = 0;
    }
    if (self->Block6c != 0) {
        gp4::thiscall_<0x004e8a90, void>(self->Block6c);
        void* block = self->Block6c;
        if (block != 0) {
            result = heapFree(getProcessHeap(), 0, block);
            self->Block6c = 0;
        }
    }
    if (self->Block30 != 0) {
        int index = 0;
        while (index < self->Count08) {
            Entry_004db820* entry = (Entry_004db820*)((uint8_t*)self->Block30 + index * 0x2c);
            if (entry->Block24 != 0) {
                for (int subindex = 0; subindex < entry->Count20; ++subindex) {
                    void** slot = (void**)((uint8_t*)entry->Block24 + subindex * 0x30 + 0x2c);
                    if (*slot != 0) {
                        result = heapFree(getProcessHeap(), 0, *slot);
                        *slot = 0;
                    }
                }
                if (entry->Block28 != 0) {
                    result = heapFree(getProcessHeap(), 0, entry->Block28);
                    entry->Block28 = 0;
                }
                if (entry->Block24 != 0) {
                    result = heapFree(getProcessHeap(), 0, entry->Block24);
                    entry->Block24 = 0;
                }
            }
            ++index;
        }
        outputEcx = static_cast<uint32_t>(index);
        if (self->Block30 != 0) {
            result = heapFree(getProcessHeap(), 0, self->Block30);
            self->Block30 = 0;
        }
        self->Count08 = 0;
    }

    r->eax = result;
    r->ecx = outputEcx;
    r->edx = 0;
}
GP4_IMPL(0x004db820, FUN_004db820, "regs(ecx:ptr[0x100]:{0x8:i32[0..3], 0x30:nptr[0x84]:{0x20:i32[0..2], 0x24:nptr[0x60]:{0x2c:nptr[0x10]:bytes, 0x5c:nptr[0x10]:bytes}, 0x28:nptr[0x20]:bytes, 0x4c:i32[0..2], 0x50:nptr[0x60]:{0x2c:nptr[0x10]:bytes, 0x5c:nptr[0x10]:bytes}, 0x54:nptr[0x20]:bytes, 0x78:i32[0..2], 0x7c:nptr[0x60]:{0x2c:nptr[0x10]:bytes, 0x5c:nptr[0x10]:bytes}, 0x80:nptr[0x20]:bytes}, 0x6c:ptr[0x20]:{0:u32[0..64], 0xc:ptr[0x48]:bytes, 0x10:nptr[0x20]:bytes}}) -> (ecx, edx); gfields={0x00a94bac:u32{=0,1}}")

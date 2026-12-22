#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Unknown_004faac0 {
    uint8_t Unknown00[0x54];
    int32_t Count54;
    uint8_t Unknown58[0x1a0];
    void* Buffer1f8;
    uint8_t Unknown1fc[0x1c];
    uint8_t* Records218;        // array of 0xa0-byte records, each owning a heap block at +0x90
};
#pragma pack(pop)

// Frees the heap block at +0x1f8 (after its owner routine 0x004ddee0 ran on it) and the heap block at
// +0x90 of each of the Count54 0xa0-byte records at +0x218, clearing the pointers. Callers read edx
// after the call, so this is a regs routine: edx is threaded through the callee and the (modelled)
// HeapFree exactly like the original.
// FUNCTION: GP4 0x004faac0
void __cdecl RenderObject_FreeRecord(gp4::Regs* r) {
    Unknown_004faac0* self = reinterpret_cast<Unknown_004faac0*>(r->ecx);
    HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    if (self->Buffer1f8 != nullptr) {
        gp4::Regs c = *r;
        c.ecx = reinterpret_cast<uint32_t>(self->Buffer1f8);
        gp4::call_regs(0x004ddee0, c);
        r->edx = c.edx;
        if (self->Buffer1f8 != nullptr) {
            heapFree(getHeap(), 0, self->Buffer1f8);
            self->Buffer1f8 = nullptr;
            r->edx = 0;
        }
    }
    if (self->Records218 != nullptr) {
        int32_t i = 0;
        uint32_t off = 0;
        while (i < self->Count54) {
            void** slot = reinterpret_cast<void**>(self->Records218 + off + 0x90);
            if (*slot != nullptr) {
                heapFree(getHeap(), 0, *slot);
                *reinterpret_cast<void**>(self->Records218 + off + 0x90) = nullptr;
                r->edx = 0;
            }
            i++;
            off += 0xa0;
        }
    }
}
GP4_IMPL(0x004faac0, RenderObject_FreeRecord, "regs(ecx:ptr[0x230]:{0x54:i32[0..3], 0x1f8:nptr[0xa0]:{8:nptr[0x80]:bytes, 0xc:nptr[0x80]:bytes, 0x84:nptr[0x80]:bytes, 0x88:nptr[0x170]:{0*0x5a/4:nptr[0x20]:bytes}, 0x8c:nptr[0x80]:bytes, 0x90:nptr[0x80]:bytes, 0x94:nptr[0x80]:bytes, 0x98:nptr[0x80]:bytes}, 0x218:nptr[0x1000]:{0x90:nptr[0x20]:bytes, 0x130:nptr[0x20]:bytes, 0x1d0:nptr[0x20]:bytes}}, edx:u32) -> (edx); gfields={0x00a94c18:nptr[0x20]:u32{=0}}")

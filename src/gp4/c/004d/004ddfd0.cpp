#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004ddfd0 {
    uint8_t Unknown00[0x84];
    void* Buf84;
    uint8_t** Table88;
    void* Buf8c;
    void* Buf90;
    void* Buf94;
    void* Buf98;
};
#pragma pack(pop)

typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef void*(__stdcall* GetProcessHeap_t)();

// Frees the renderer's heap buffers (+0x8c, +0x90, +0x98, +0x94, +0x84) and the table at +0x88 (0x5a
// pointers, then the table itself).
// FUNCTION: GP4 0x004ddfd0
void __fastcall RenderObject_FreeMemberBuffers(Unknown_004ddfd0* self, void* /*edx*/) {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    if (self->Buf8c != nullptr) {
        heapFree(getHeap(), 0, self->Buf8c);
        self->Buf8c = nullptr;
    }
    if (self->Buf90 != nullptr) {
        heapFree(getHeap(), 0, self->Buf90);
        self->Buf90 = nullptr;
    }
    if (self->Buf98 != nullptr) {
        heapFree(getHeap(), 0, self->Buf98);
        self->Buf98 = nullptr;
    }
    if (self->Buf94 != nullptr) {
        heapFree(getHeap(), 0, self->Buf94);
        self->Buf94 = nullptr;
    }
    if (self->Buf84 != nullptr) {
        heapFree(getHeap(), 0, self->Buf84);
        self->Buf84 = nullptr;
    }
    if (self->Table88 != nullptr) {
        int32_t offset = 0;
        do {
            void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->Table88) + offset);
            if (entry != nullptr) {
                heapFree(getHeap(), 0, entry);
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->Table88) + offset) = nullptr;
            }
            offset += 4;
        } while (offset < 0x168);
        if (self->Table88 != nullptr) {
            heapFree(getHeap(), 0, self->Table88);
            self->Table88 = nullptr;
        }
    }
}
GP4_IMPL(0x004ddfd0, RenderObject_FreeMemberBuffers, "thiscall(ptr[0x100]:{0x84:nptr[0x80]:bytes, 0x88:nptr[0x170]:{0*0x5a/4:nptr[0x20]:bytes}, 0x8c:nptr[0x80]:bytes, 0x90:nptr[0x80]:bytes, 0x94:nptr[0x80]:bytes, 0x98:nptr[0x80]:bytes}) -> void")

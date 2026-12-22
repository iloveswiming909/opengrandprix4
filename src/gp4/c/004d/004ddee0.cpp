#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004ddee0 {
    uint8_t Unknown00[8];
    void* Buf08;
    void* Buf0c;
    uint8_t Unknown10[0x74];
    void* Buf84;
    void* Buf88;
    void* Buf8c;
    void* Buf90;
    void* Buf94;
    void* Buf98;
};
#pragma pack(pop)

typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef void*(__stdcall* GetProcessHeap_t)();
#define DAT_00a94c18 GP4_GLOBAL(void*, 0x00a94c18)

static inline void FreeField(void** slot) {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    if (*slot != nullptr) {
        heapFree(getHeap(), 0, *slot);
        *slot = nullptr;
    }
}

// FUNCTION: GP4 0x004ddee0
void __fastcall RenderObject_FreeBuffers(Unknown_004ddee0* self, void* /*edx*/) {
    gp4::thiscall_<0x004ddfd0, void>(self);
    if (DAT_00a94c18 != nullptr) {
        gp4::thiscall_<0x004e8a90, void>(DAT_00a94c18);
        FreeField(&DAT_00a94c18);
    }
    FreeField(&self->Buf88);
    FreeField(&self->Buf08);
    FreeField(&self->Buf0c);
    FreeField(&self->Buf8c);
    FreeField(&self->Buf90);
    FreeField(&self->Buf98);
    FreeField(&self->Buf94);
    FreeField(&self->Buf84);
}
GP4_IMPL(0x004ddee0, RenderObject_FreeBuffers, "thiscall(ptr[0xa0]:{8:nptr[0x80]:bytes, 0xc:nptr[0x80]:bytes, 0x84:nptr[0x80]:bytes, 0x88:nptr[0x170]:{0*0x5a/4:nptr[0x20]:bytes}, 0x8c:nptr[0x80]:bytes, 0x90:nptr[0x80]:bytes, 0x94:nptr[0x80]:bytes, 0x98:nptr[0x80]:bytes}) -> void; gfields={0x00a94c18:nptr[0x20]:u32{=0}}")

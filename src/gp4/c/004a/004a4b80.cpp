#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Slot_004a4b80 {
    uint8_t Active00;
    uint8_t Unknown01[3];
    void* Block04;
};
struct Unknown_004a4b80 {
    uint8_t Unknown00[0x1c];
    Slot_004a4b80 Slots1c[22];
    uint8_t Count_cc;
};
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)();
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

#define DAT_00a58b38 GP4_GLOBAL(IDirect3DTexture8*, 0x00a58b38)

// Frees the heap block of every active slot, zeroes the count, then releases the COM object at 0x00a58b38.
// FUNCTION: GP4 0x004a4b80
void __fastcall FUN_004a4b80(Unknown_004a4b80* self) {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    for (int i = 0; i < 22; i++) {
        Slot_004a4b80* slot = &self->Slots1c[i];
        if (slot->Active00 != 0 && slot->Block04 != nullptr) {
            slot->Active00 = 0;
            heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, slot->Block04);
            slot->Block04 = nullptr;
            self->Count_cc--;
        }
    }
    self->Count_cc = 0;
    IDirect3DTexture8* object = DAT_00a58b38;
    if (object != nullptr) object->Release();
}
GP4_IMPL(0x004a4b80, FUN_004a4b80, "thiscall(ptr[0xe0]:{*bytes, 0x1c*22/8:u8{=0,1}, 0x20*22/8:nptr[8]:bytes}) -> void; gfields={0x00a58b38:nptr[4]:com=IDirect3DTexture8}")

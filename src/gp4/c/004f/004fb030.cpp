#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004fb030 {
    uint8_t Unknown000[0x16c];
    int32_t Count16c;
    int32_t Count170;
    uint8_t Unknown174[0x18];
    uint8_t* Table18c;
    uint8_t* Table190;
    void* Resource194;
};
#pragma pack(pop)

typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);
typedef void*(__stdcall* GetProcessHeap_t)();

static void FreeTable(uint8_t** slot, int32_t* count) {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    if (*slot != nullptr) {
        for (int i = 0, off = 0; i < *count; i++, off += 0x28)
            gp4::thiscall_<0x004e40a0, void>(*slot + off);
        if (*slot != nullptr) {
            heapFree(getHeap(), 0, *slot);
            *slot = nullptr;
        }
    }
}

// FUNCTION: GP4 0x004fb030
void __fastcall RenderResource_FreeObject(Unknown_004fb030* self, void* /*edx*/) {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    gp4::cdecl_<0x004f4ab0, void>();
    if (self->Resource194 != nullptr) {
        gp4::thiscall_<0x004dfaf0, void>(self->Resource194);
        if (self->Resource194 != nullptr) {
            heapFree(getHeap(), 0, self->Resource194);
            self->Resource194 = nullptr;
        }
    }
    FreeTable(&self->Table18c, &self->Count16c);
    FreeTable(&self->Table190, &self->Count170);
}
GP4_IMPL(0x004fb030, RenderResource_FreeObject, "thiscall(ptr[0x1a0]:{0x16c:i32[-1..2], 0x170:i32[-1..2], 0x18c:nptr[0x50]:{0*2/0x28:i32[-1..6], 0x14*2/0x28:ptr[0x40]:bytes, 0x1c*2/0x28:nptr[0x40]:bytes, 0x20*2/0x28:nptr[0x40]:{0*6/4:nptr[0x40]:bytes}, 0x24*2/0x28:nptr[0x40]:bytes}, 0x190:nptr[0x50]:{0*2/0x28:i32[-1..6], 0x14*2/0x28:ptr[0x40]:bytes, 0x1c*2/0x28:nptr[0x40]:bytes, 0x20*2/0x28:nptr[0x40]:{0*6/4:nptr[0x40]:bytes}, 0x24*2/0x28:nptr[0x40]:bytes}, 0x194:nptr[0x48]:{0x4:nptr[0x10]:bytes, 0x8:nptr[0x10]:bytes, 0x24:i32[0..3], 0x28:nptr[0xe0]:{0x14*4/0x38:nptr[0x10]:bytes, 0x30*4/0x38:nptr[0x10]:bytes}, 0x2c:nptr[0xe0]:{0x14*4/0x38:nptr[0x10]:bytes, 0x30*4/0x38:nptr[0x10]:bytes}, 0x30:i32[0..3], 0x34:i32[0..3], 0x38:nptr[0x20]:{0*4/8:i32[0..2], 4*4/8:nptr[0xa0]:{0x1c:nptr[0x10]:bytes, 0x44:nptr[0x10]:bytes, 0x48:nptr[0x10]:bytes, 0x4c:nptr[0x10]:bytes, 0x6c:nptr[0x10]:bytes, 0x94:nptr[0x10]:bytes, 0x98:nptr[0x10]:bytes, 0x9c:nptr[0x10]:bytes}}, 0x3c:nptr[0x20]:{0*4/8:i32[0..2], 4*4/8:nptr[0xa0]:{0x1c:nptr[0x10]:bytes, 0x44:nptr[0x10]:bytes, 0x48:nptr[0x10]:bytes, 0x4c:nptr[0x10]:bytes, 0x6c:nptr[0x10]:bytes, 0x94:nptr[0x10]:bytes, 0x98:nptr[0x10]:bytes, 0x9c:nptr[0x10]:bytes}}}}) -> void")

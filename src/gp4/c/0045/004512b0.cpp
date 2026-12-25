#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef void(__stdcall* OutputDebugStringA_t)(const char* text);
typedef uint32_t(__stdcall* Release_t)(void* object);

#pragma pack(push, 1)
// An object released through its vtable slot +8 (one stack argument: the object).
struct ReleasableObject {
    const Release_t* Vtable00;
};
// One 0x4c-byte resource slot: a reference count, a heap buffer and three releasable objects.
struct ResourceSlot {
    uint32_t RefCount;
    void* Buffer04;
    uint8_t Unknown08[0x30];
    ReleasableObject* Object38;
    uint8_t Unknown3c[4];
    ReleasableObject* Object40;
    ReleasableObject* Object44;
    uint8_t Unknown48[4];
};
struct TextureManager_004512b0 {
    uint8_t Unknown00[0x24];
    ResourceSlot* Slots24;
    uint8_t Unknown28[8];
    int32_t FreeIndex30;
};
#pragma pack(pop)

// Drops every reference of slot `index`, releases its objects and buffer, then loads the
// replacement texture (the freed index is remembered at +0x30).
// FUNCTION: GP4 0x004512b0
void __fastcall TexMgr_ReplaceTexture(TextureManager_004512b0* self, void* /*edx*/, int32_t index,
                             int32_t name) {
    if (index == -1) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(
            "** WARNING ** ReplaceTexture passed null texture handle\n");
        return;
    }
    while (self->Slots24[index].RefCount != 0) {
        self->Slots24[index].RefCount--;
        ResourceSlot* slot = &self->Slots24[index];
        if (slot->RefCount == 0) {
            if (slot->Object44) slot->Object44->Vtable00[2](slot->Object44);
            slot->Object44 = 0;
            if (slot->Object40) slot->Object40->Vtable00[2](slot->Object40);
            slot->Object40 = 0;
            if (slot->Object38) slot->Object38->Vtable00[2](slot->Object38);
            slot->Object38 = 0;
            if (slot->Buffer04)
                GP4_IAT(HeapFree_t, 0x005f02a0)(
                    GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, slot->Buffer04);
            slot->Buffer04 = 0;
            self->FreeIndex30 = index;
        }
    }
    gp4::thiscall_<0x00450710, int>(self, name, 2, 0x7fffffff, 0x7fffffff, 0, 0, 0);
}
GP4_IMPL(0x004512b0, TexMgr_ReplaceTexture,
         "thiscall(ptr[0x600]:{8:u32{=5},0x30:u32{=0xffffffff,0,2}, 0x3c:u32{=8}, 0x24:ptr[0x260]:{0*4/0x4c:u32[0..3], 4*4/0x4c:nptr[0x10]:u8{=0},0x38*4/0x4c:nptr[16]:com=IDirect3DTexture8, 0x40*4/0x4c:nptr[16]:com=IDirect3DTexture8, 0x44*4/0x4c:nptr[16]:com=IDirect3DTexture8, 0x130:u32{=1}, 0x134:u32{=0x00644f54}}}, i32{=-1,0,1,2,3}, u32{=0x00644f54}) -> void")

#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Unknown_0045e0a0 {
    const void* Vtable00;
    void* Owner04;       // its +4 is the `this` of the per-entry release call 0x00451220
    uint32_t Count08;
    uint8_t* Entries0c;  // 0x1c-byte entries, a dword at +0x18 of each is released
    uint32_t Unknown10;
    void* Block14;
    uint8_t Unknown18[0xf8];
    void* Block110;
};
#pragma pack(pop)

// Scalar deleting destructor: stores the vtable 0x005f05f0, releases the entries from the last to the
// first (0x00451220 on the dword at +0x18), frees the blocks at +0xc, +0x14 and +0x110 from the process
// heap, and bit 0 of `flags` frees the object itself. Returns this.
// FUNCTION: GP4 0x0045e0a0
Unknown_0045e0a0* __fastcall FUN_0045e0a0(Unknown_0045e0a0* self, void* /*edx*/, uint32_t flags) {
    self->Vtable00 = reinterpret_cast<const void*>(0x005f05f0);
    while (self->Count08 != 0) {
        uint32_t index = self->Count08 - 1;
        self->Count08 = index;
        uint32_t arg = *reinterpret_cast<uint32_t*>(self->Entries0c + index * 0x1c + 0x18);
        gp4::thiscall_<0x00451220, int>(*reinterpret_cast<void**>(static_cast<uint8_t*>(self->Owner04) + 4), arg);
    }
    if (self->Entries0c != nullptr) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Entries0c);
    }
    if (self->Block14 != nullptr) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Block14);
    }
    if (self->Block110 != nullptr) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->Block110);
    }
    if ((flags & 1) != 0) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self);
    }
    return self;
}
GP4_IMPL(0x0045e0a0, FUN_0045e0a0, "thiscall(ptr[0x120]:{4:ptr[0x10]:{4:ptr[0x10]:bytes}, 8:u32{=0,0,0,0,0,0,0,0,0,0,0,0,1,2}, 0xc:ptr[0x100]:{0x18*8/0x1c:u32{=0xffffffff}}, 0x14:nptr[0x20]:bytes, 0x110:nptr[0x20]:bytes}, u32[0..3]) -> u32")

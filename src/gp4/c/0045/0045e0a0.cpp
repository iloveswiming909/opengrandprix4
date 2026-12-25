#include <gp4/gp4.h>
#include <gp4/types/RenderTextureManager.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);


// Scalar deleting destructor: stores the vtable 0x005f05f0, releases the entries from the last to the
// first (0x00451220 on the dword at +0x18), frees the blocks at +0xc, +0x14 and +0x110 from the process
// heap, and bit 0 of `flags` frees the object itself. Returns this.
// FUNCTION: GP4 0x0045e0a0
RenderTextureManager* __fastcall RenderTextureManager_DeletingDestructor(RenderTextureManager* self, void* /*edx*/, uint32_t flags) {
    self->vtable = reinterpret_cast<const void*>(0x005f05f0);
    while (self->count_008 != 0) {
        uint32_t index = self->count_008 - 1;
        self->count_008 = index;
        uint32_t arg = *reinterpret_cast<uint32_t*>((*reinterpret_cast<uint8_t**>(const_cast<void*>(static_cast<const void*>(&self->records_00c)))) + index * 0x1c + 0x18);
        gp4::thiscall_<0x00451220, int>(*reinterpret_cast<void**>(static_cast<uint8_t*>((*reinterpret_cast<void**>(const_cast<void*>(static_cast<const void*>(&self->manager_004))))) + 4), arg);
    }
    if ((*reinterpret_cast<uint8_t**>(const_cast<void*>(static_cast<const void*>(&self->records_00c)))) != nullptr) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, (*reinterpret_cast<uint8_t**>(const_cast<void*>(static_cast<const void*>(&self->records_00c)))));
    }
    if (self->block_014 != nullptr) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->block_014);
    }
    if ((*reinterpret_cast<void**>(const_cast<void*>(static_cast<const void*>(&self->cells_110)))) != nullptr) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, (*reinterpret_cast<void**>(const_cast<void*>(static_cast<const void*>(&self->cells_110)))));
    }
    if ((flags & 1) != 0) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self);
    }
    return self;
}
GP4_IMPL(0x0045e0a0, RenderTextureManager_DeletingDestructor, "thiscall(ptr[0x120]:{4:ptr[0x10]:{4:ptr[0x10]:bytes}, 8:u32{=0,0,0,0,0,0,0,0,0,0,0,0,1,2}, 0xc:ptr[0x100]:{0x18*8/0x1c:u32{=0xffffffff}}, 0x14:nptr[0x20]:bytes, 0x110:nptr[0x20]:bytes}, u32[0..3]) -> u32")

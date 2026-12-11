#include <gp4/gp4.h>
#include <gp4/types/Class_005f0524.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// Destructor body: frees the recorded entries block, destroys the member at +0x32c, then runs the base destructor.
// FUNCTION: GP4 0x00452360
int32_t __fastcall FUN_00452360(Class_005f0524* self, void* /*edx*/) {
    self->vtable = reinterpret_cast<const void*>(0x005f0524);
    if (self->entries != nullptr) {
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->entries);
    }
    gp4::thiscall_<0x0045c290, void>(self->member_32c);
    return gp4::thiscall_<0x004544b0, int32_t>(self);
}
GP4_IMPL(0x00452360, FUN_00452360, "thiscall(ptr[0x400]:{0x1b0:u32{=0}, 0x1d4:u32{=0}, 0x1dc:u32{=0}, 0x1e4:u32{=0}, 0x1f0:u32{=0}, 0x204:u32{=0}, 0x20c:u32{=0}, 0x210:u32{=0}, 0x214:u32{=0}, 0x2a0:nptr[0x40]:bytes, 0x338:nptr[0x20]:bytes, 0x34c:nptr[0x20]:bytes}) -> i32")

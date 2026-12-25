#include <gp4/gp4.h>
#include <gp4/types/Class_005f05bc.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);


// Destructor body: stamps the vtable and frees the heap buffer at +0x18 when set.
// eax stays as on entry when there is no buffer, else it is HeapFree's result.
// FUNCTION: GP4 0x0045afe0
void __cdecl Class_005f05bc_Destructor(gp4::Regs* r) {
    Class_005f05bc* self = (Class_005f05bc*)r->ecx;
    self->vtable = (const void*)0x005f05bc;
    void* mem = self->owned_18;
    if (mem != 0) {
        r->eax = (uint32_t)GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, mem);
    }
}
GP4_IMPL(0x0045afe0, Class_005f05bc_Destructor, "regs(eax:u32, ecx:ptr[0x40]:{0x18:nptr[0x10]:bytes}) -> (eax)")

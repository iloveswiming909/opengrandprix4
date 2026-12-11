#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Unknown_0045afe0 { const void* Vtable00; uint8_t Unknown04[0x14]; void* Buffer18; };
#pragma pack(pop)

// Destructor body: stamps the vtable and frees the heap buffer at +0x18 when set.
// eax stays as on entry when there is no buffer, else it is HeapFree's result.
// FUNCTION: GP4 0x0045afe0
void __cdecl FUN_0045afe0(gp4::Regs* r) {
    Unknown_0045afe0* self = (Unknown_0045afe0*)r->ecx;
    self->Vtable00 = (const void*)0x005f05bc;
    void* mem = self->Buffer18;
    if (mem != 0) {
        r->eax = (uint32_t)GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, mem);
    }
}
GP4_IMPL(0x0045afe0, FUN_0045afe0, "regs(eax:u32, ecx:ptr[0x40]:{0x18:nptr[0x10]:bytes}) -> (eax)")

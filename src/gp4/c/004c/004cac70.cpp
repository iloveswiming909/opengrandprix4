#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004cac70 { uint32_t Vptr00; void* Child04; };
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

// Constructor (thiscall, ret 4): base constructor 0x004caaf0, vtable 0x005f0d14, 0x005ae990, then
// allocates a 0x274-byte process-heap block, constructs it with 0x004d87e0(arg) and stores it at +4
// (null when the allocation fails). Callers read eax (this), edx (left by 0x004d87e0, or by
// HeapAlloc on the failure path) and ecx, the SEH prologue's saved chain head (gp4::seh_head()).
// FUNCTION: GP4 0x004cac70
void __cdecl F1AudioDataReceiver_Constructor(gp4::Regs* r, uint32_t arg) {
    const uint32_t seh = gp4::seh_head();
    Unknown_004cac70* self = reinterpret_cast<Unknown_004cac70*>(r->ecx);
    gp4::thiscall_<0x004caaf0, uint32_t>(self);
    self->Vptr00 = 0x005f0d14;
    gp4::cdecl_<0x005ae990, void>();
    gp4::Regs c = *r;
    const uint32_t heap_args[3] = {
        reinterpret_cast<uint32_t>(GP4_IAT(GetProcessHeap_t, 0x005f02a4)()), 0u, 0x274u};
    gp4::call_regs_stdcall(reinterpret_cast<uintptr_t>(GP4_IAT(HeapAlloc_t, 0x005f02a8)), c, heap_args);
    void* child = nullptr;
    if (c.eax != 0) {
        c.ecx = c.eax;
        const uint32_t args[1] = {arg};
        gp4::call_regs_stdcall(0x004d87e0, c, args);
        child = reinterpret_cast<void*>(c.eax);
    }
    self->Child04 = child;
    r->eax = reinterpret_cast<uint32_t>(self);
    r->ecx = seh;
    r->edx = c.edx;
}
GP4_IMPL(0x004cac70, F1AudioDataReceiver_Constructor, "regs(ecx:ptr[0x10]:bytes, arg0:i32) -> (eax, ecx, edx); pop=4; allocfail=1")

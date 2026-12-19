#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct ReleasableObject_4fce10 {
    const uint32_t* Vtable00;
};
struct HeapBlock_4fce10 {
    const uint32_t* Vtable00;
    void* Handle04;
};
struct Unknown_4fce10 {
    uint8_t Unknown00[0xe8];
    uint32_t* Manager0e8;
    uint8_t Unknown0ec[0x53c];
    HeapBlock_4fce10* Block628;
    uint8_t Unknown62c[4];
    int32_t Resource630;
    uint8_t Unknown634[4];
    ReleasableObject_4fce10* Object638;
    uint32_t Field63c;
};
#pragma pack(pop)

// Releases the object, heap block and resource slot this renderer object holds. Callers read
// ecx and edx as the callees left them, so it is a regs routine.
// FUNCTION: GP4 0x004fce10
void __cdecl FUN_004fce10(gp4::Regs* r) {
    Unknown_4fce10* self = reinterpret_cast<Unknown_4fce10*>(r->ecx);
    gp4::Regs c = *r;
    ReleasableObject_4fce10* obj = self->Object638;
    if (obj != nullptr) {
        c.eax = reinterpret_cast<uint32_t>(obj);
        c.ecx = reinterpret_cast<uint32_t>(obj->Vtable00);
        const uint32_t args[1] = {reinterpret_cast<uint32_t>(obj)};
        gp4::call_regs_stdcall(obj->Vtable00[2], c, args);
        self->Object638 = nullptr;
    }
    HeapBlock_4fce10* block = self->Block628;
    if (block != nullptr) {
        c.ecx = reinterpret_cast<uint32_t>(block->Handle04);
        c.eax = reinterpret_cast<uint32_t>(&block->Handle04);
        if (block->Handle04 != nullptr) {
            c.edx = reinterpret_cast<uint32_t>(block->Vtable00);
            c.ecx = block->Vtable00[1];
            const uint32_t args[1] = {c.eax};
            gp4::call_regs_stdcall(0x0044f350, c, args);
        }
        HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
        GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
        heapFree(getHeap(), 0, block);
        self->Block628 = nullptr;
        c.ecx = 0;
        c.edx = 0;
    }
    int32_t res = self->Resource630;
    self->Field63c = 0;
    if (res != -1) {
        c.eax = reinterpret_cast<uint32_t>(self->Manager0e8);
        c.ecx = self->Manager0e8[1];
        const uint32_t args[1] = {static_cast<uint32_t>(res)};
        gp4::call_regs_stdcall(0x00451220, c, args);
        self->Resource630 = -1;
    }
    r->eax = 0;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x004fce10, FUN_004fce10, "regs(ecx:ptr[0x700]:{0xe8:ptr[0x10]:{4:ptr[0x40]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes}}}, 0x628:nptr[0x10]:{0:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 4:nptr[8]:{0:u32{=0x00a80100,0x00a80200,0x00a80400,0}}}, 0x630:i32{=-1,0,1}, 0x638:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, edx:u32) -> (eax, ecx, edx)")

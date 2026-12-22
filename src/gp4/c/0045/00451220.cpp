#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
// An object released through its vtable slot +8 (one stack argument: the object).
struct ReleasableObject {
    const uint32_t* Vtable00;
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
struct Unknown_00451220 {
    uint8_t Unknown00[0x24];
    ResourceSlot* Slots24;
    uint8_t Unknown28[8];
    int32_t FreeIndex30;
};
#pragma pack(pop)

// Calls slot +8 of `obj` with the registers live at that point (callers read the leftovers).
static void ReleaseObject(gp4::Regs& c, ReleasableObject* obj) {
    const uint32_t args[1] = {reinterpret_cast<uint32_t>(obj)};
    c.eax = reinterpret_cast<uint32_t>(obj);
    gp4::call_regs_stdcall(obj->Vtable00[2], c, args);
}

// Drops one reference of slot `index` (unless -1); when the count reaches zero, releases the
// slot's three objects, frees its buffer and remembers the index as free (+0x30).
// Written as a regs routine: callers read the leftover eax/ecx/edx (index*0x4c, slot pointer,
// slot table, or what the release calls left).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00451220
void __cdecl TexMgr_ReleaseTexture(gp4::Regs* r, int32_t index) {
    Unknown_00451220* self = reinterpret_cast<Unknown_00451220*>(r->ecx);
    if (index == -1) {
        return;
    }
    const uint32_t offset = static_cast<uint32_t>(index) * 0x4c;
    ResourceSlot* slot = &self->Slots24[index];
    r->eax = offset;
    r->ecx = reinterpret_cast<uint32_t>(slot);
    uint32_t count = slot->RefCount;
    r->edx = count;
    if (count == 0) {
        return;
    }
    slot->RefCount = count - 1;
    ResourceSlot* slots = self->Slots24;
    slot = &slots[index];
    r->edx = reinterpret_cast<uint32_t>(slots);
    r->eax = slot->RefCount;
    if (slot->RefCount != 0) {
        return;
    }
    gp4::Regs c = *r;
    c.ebx = reinterpret_cast<uint32_t>(self);
    c.esi = reinterpret_cast<uint32_t>(slot);
    c.edi = static_cast<uint32_t>(index);
    c.ebp = 0;
    ReleasableObject* obj = slot->Object44;
    if (obj != nullptr) {
        c.ecx = reinterpret_cast<uint32_t>(obj->Vtable00);
        ReleaseObject(c, obj);
    }
    obj = slot->Object40;
    slot->Object44 = nullptr;
    if (obj != nullptr) {
        c.edx = reinterpret_cast<uint32_t>(obj->Vtable00);
        ReleaseObject(c, obj);
    }
    obj = slot->Object38;
    slot->Object40 = nullptr;
    if (obj != nullptr) {
        c.ecx = reinterpret_cast<uint32_t>(obj->Vtable00);
        ReleaseObject(c, obj);
    }
    void* buffer = slot->Buffer04;
    slot->Object38 = nullptr;
    c.eax = reinterpret_cast<uint32_t>(buffer);
    if (buffer != nullptr) {
        c.eax = static_cast<uint32_t>(
            GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, buffer));
        c.ecx = 0;  // the emulated HeapFree leaves ecx/edx zero
        c.edx = 0;
    }
    slot->Buffer04 = nullptr;
    self->FreeIndex30 = index;
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x00451220, TexMgr_ReleaseTexture, "regs(ecx:ptr[0x40]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}, eax:u32, edx:u32, arg0:i32{=0xffffffff,0,1}) -> (eax, ecx, edx); pop=4")

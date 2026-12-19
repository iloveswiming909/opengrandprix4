#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef int(__fastcall* VTableSlot0_t)(void* self, void* /*edx*/, int arg);

#pragma pack(push, 1)
// Member object released through its vtable slot 0 (one stack argument: 3).
struct Releasable_004545e0 { const uint32_t* Vtable00; };
// Linked-list node freed by the destructor: the next pointer sits at +4.
struct ListNode_004545e0 { uint8_t Unknown00[4]; ListNode_004545e0* Next04; };
// The resource manager reached through Owner->Manager04: its +0x24 field is the table of
// 0x4c-byte slots whose +4 field marks the slot in use.
struct Manager_004545e0 {
    uint8_t Unknown00[0x24];
    uint32_t* Slots24;
};
struct Owner_004545e0 { uint8_t Unknown00[4]; Manager_004545e0* Manager04; };
struct Unknown_004545e0 {
    uint8_t Unknown000[0x1ac];
    Owner_004545e0* Owner1ac;
    uint32_t Flag1b0;
    Releasable_004545e0* Object1b4;
    void* Ptr1b8;
    void* Ptr1bc;
    void* Ptr1c0;
    void* Ptr1c4;
    void* Ptr1c8;
    void* Ptr1cc;
    void* Ptr1d0;
    uint32_t Flag1d4;
    Releasable_004545e0* Object1d8;
    uint32_t Flag1dc;
    Releasable_004545e0* Object1e0;
    void* Ptr1e4;
    uint8_t Unknown1e8[8];
    Releasable_004545e0* Object1f0;
    uint8_t Unknown1f4[0xc];
    uint32_t Count200;
    int32_t* Table204;
    uint32_t Count208;
    int32_t* Table20c;
    ListNode_004545e0* List210;
    ListNode_004545e0* List214;
    uint8_t Unknown218[0x7c];
    uint8_t Flag294;
};
#pragma pack(pop)

static int32_t VCallSlot0(Releasable_004545e0* obj) {
    return reinterpret_cast<VTableSlot0_t>(obj->Vtable00[0])(obj, nullptr, 3);
}

// Destructor body for the object with vtable 0x005f0548 (called by the deleting destructor
// 0x00454480 and by sibling destructors). Releases the member objects through vtable slot 0
// (argument 3), frees the member buffers, drains the two index tables (dropping slot
// references through 0x00451220 / 0x00451370 on the manager at Owner1ac->Manager04) and frees
// both linked lists. Written as a regs routine: callers read the leftover eax/ecx.
// FUNCTION: GP4 0x004545e0
void __cdecl FUN_004545e0(gp4::Regs* r) {
    Unknown_004545e0* self = reinterpret_cast<Unknown_004545e0*>(r->ecx);
    // The original caches both IAT entries in registers (ebx/ebp) up front.
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    uint32_t eax;
    uint32_t ecx = reinterpret_cast<uint32_t>(self->Object1f0);
    if (ecx != 0) {
        eax = static_cast<uint32_t>(VCallSlot0(reinterpret_cast<Releasable_004545e0*>(ecx)));
        self->Object1f0 = nullptr;
    }
    eax = self->Flag1b0;
    if (eax != 0) {
        ecx = reinterpret_cast<uint32_t>(self->Object1b4);
        self->Flag1b0 = 0;
        if (ecx != 0) {
            eax = static_cast<uint32_t>(VCallSlot0(reinterpret_cast<Releasable_004545e0*>(ecx)));
        }
        self->Object1b4 = nullptr;
        self->Flag294 = 0;
        // Each HeapFree leaves ecx/edx zero in the emulation (as in the original).
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, self->Ptr1b8));
        ecx = reinterpret_cast<uint32_t>(self->Ptr1bc);
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, reinterpret_cast<void*>(ecx)));
        ecx = 0;
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, self->Ptr1c0));
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, self->Ptr1c4));
        ecx = reinterpret_cast<uint32_t>(self->Ptr1c8);
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, reinterpret_cast<void*>(ecx)));
        ecx = 0;
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, self->Ptr1cc));
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, self->Ptr1d0));
        ecx = 0;
    }
    if (self->Flag1d4 != 0) {
        ecx = reinterpret_cast<uint32_t>(self->Object1d8);
        self->Flag1d4 = 0;
        if (ecx != 0) {
            eax = static_cast<uint32_t>(VCallSlot0(reinterpret_cast<Releasable_004545e0*>(ecx)));
        }
        self->Object1d8 = nullptr;
    }
    if (self->Flag1dc != 0) {
        ecx = reinterpret_cast<uint32_t>(self->Object1e0);
        self->Flag1dc = 0;
        if (ecx != 0) {
            eax = static_cast<uint32_t>(VCallSlot0(reinterpret_cast<Releasable_004545e0*>(ecx)));
        }
        self->Object1e0 = nullptr;
    }
    eax = reinterpret_cast<uint32_t>(self->Ptr1e4);
    if (eax != 0) {
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, self->Ptr1e4));
        ecx = 0;
        self->Ptr1e4 = nullptr;
    }
    if (self->Table20c != nullptr) {
        eax = self->Count208;
        while (eax != 0) {
            int32_t* table = self->Table20c;
            ecx = reinterpret_cast<uint32_t>(table);
            self->Count208 = eax - 1;
            int32_t elem = table[eax - 1];
            eax = static_cast<uint32_t>(elem);
            if (elem != -1) {
                Manager_004545e0* mgr = self->Owner1ac->Manager04;
                uint8_t* slot = reinterpret_cast<uint8_t*>(mgr->Slots24)
                    + static_cast<uint32_t>(elem) * 0x4c;
                ecx = reinterpret_cast<uint32_t>(slot);
                if (*reinterpret_cast<uint32_t*>(slot + 4) != 0) {
                    gp4::Regs c = *r;
                    c.eax = static_cast<uint32_t>(elem);
                    c.ecx = reinterpret_cast<uint32_t>(mgr);
                    c.edx = reinterpret_cast<uint32_t>(self->Owner1ac);
                    c.esi = reinterpret_cast<uint32_t>(self);
                    c.edi = 0;
                    const uint32_t args[1] = {static_cast<uint32_t>(elem)};
                    gp4::call_regs_stdcall(0x00451220, c, args);
                    eax = c.eax;
                    ecx = c.ecx;
                }
            }
            eax = self->Count208;
        }
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, self->Table20c));
        ecx = 0;
        self->Table20c = nullptr;
    }
    if (self->Table204 != nullptr) {
        eax = self->Count200;
        while (eax != 0) {
            int32_t* table = self->Table204;
            ecx = reinterpret_cast<uint32_t>(table);
            self->Count200 = eax - 1;
            int32_t elem = table[eax - 1];
            Manager_004545e0* mgr = self->Owner1ac->Manager04;
            eax = reinterpret_cast<uint32_t>(self->Owner1ac);
            ecx = reinterpret_cast<uint32_t>(mgr);
            gp4::thiscall_<0x00451370, void>(mgr, elem);
            eax = self->Count200;
        }
        ecx = reinterpret_cast<uint32_t>(self->Table204);
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, self->Table204));
        ecx = 0;
        self->Table204 = nullptr;
    }
    while (self->List210 != nullptr) {
        ListNode_004545e0* node = self->List210;
        ListNode_004545e0* next = node->Next04;
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, node));
        ecx = 0;
        self->List210 = next;
    }
    while (self->List214 != nullptr) {
        ListNode_004545e0* node = self->List214;
        ListNode_004545e0* next = node->Next04;
        eax = static_cast<uint32_t>(heapFree(getHeap(), 0, node));
        ecx = 0;
        self->List214 = next;
    }
    r->eax = eax;
    r->ecx = ecx;
}
GP4_IMPL(0x004545e0, FUN_004545e0, "regs(ecx:ptr[0x2a0]:{0x1ac:ptr[8]:{4:ptr[0x40]:layout=texmgr_00451540}, 0x1b0:u32{=0,1}, 0x1b4:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x005a82b0,0x005a8270}}}, 0x1b8:nptr[0x10]:bytes, 0x1bc:nptr[0x10]:bytes, 0x1c0:nptr[0x10]:bytes, 0x1c4:nptr[0x10]:bytes, 0x1c8:nptr[0x10]:bytes, 0x1cc:nptr[0x10]:bytes, 0x1d0:nptr[0x10]:bytes, 0x1d4:u32{=0,1}, 0x1d8:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x005a82b0,0x005a8270}}}, 0x1dc:u32{=0,1}, 0x1e0:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x005a82b0,0x005a8270}}}, 0x1e4:nptr[0x10]:bytes, 0x1f0:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x005a82b0,0x005a8270}}}, 0x200:u32[0..4], 0x204:nptr[0x10]:{0*4/4:i32[-1..7]}, 0x208:u32[0..4], 0x20c:nptr[0x10]:{0*4/4:i32{=0xffffffff,0,1}}, 0x210:nptr[8]:{4:nptr[8]:{4:nptr[8]:{4:u32{=0}}}}, 0x214:nptr[8]:{4:nptr[8]:{4:nptr[8]:{4:u32{=0}}}}}) -> (eax, ecx)")

#include <gp4/gp4.h>

// Release-everything body of a renderer object's destructor: frees each owned heap
// block through the process heap and clears the slot, in the original's field order
// (0x14..0x20, 0xd0..0xe0, 0x1fc..0x214, 0x24..0x2c, the 0x218 element array,
// two shared globals, 0x650..0x664 and finally 0x10).
// The block at +0x218 is an array of [this+0x54] records of 0xa0 bytes; each
// record's +0x90 and +0x94 pointers are freed first, then the array itself.
// A caller keeps edx live into the tail-called FUN_004fce10, so this is a regs
// routine: on exit edx = count * 0xa0 when the array loop ran (otherwise edx is
// untouched) and ecx returns count (otherwise this). ebx/esi/edi/ebp are the
// original's saved registers; eax returns the last HeapFree result.

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int (__stdcall* HeapFree_t)(void*, unsigned long, void*);

static int gp4_heap_free(void* p)
{
    void* heap = GP4_IAT(GetProcessHeap_t, 0x5f02a4)();
    return GP4_IAT(HeapFree_t, 0x5f02a0)(heap, 0, p);
}

#pragma pack(push, 1)
struct Elem_004f9f00 {              // 0xa0-byte record inside the +0x218 array
    uint8_t  Unknown00[0x90];
    void*    Unknown90;
    void*    Unknown94;
    uint8_t  Unknown98[8];
};

struct Unknown_004f9f00 {           // object being dismantled
    uint8_t  Unknown00[0x10];
    void*    Unknown10;
    void*    Unknown14;
    void*    Unknown18;
    void*    Unknown1c;
    void*    Unknown20;
    void*    Unknown24;
    void*    Unknown28;
    void*    Unknown2c;
    uint8_t  Unknown30[0x24];
    int32_t  Count54;
    uint8_t  Unknown58[0x78];
    void*    Unknownd0;
    void*    Unknownd4;
    void*    Unknownd8;
    void*    Unknowndc;
    void*    Unknowne0;
    uint8_t  Unknowne4[0x118];
    void*    Unknown1fc;
    void*    Unknown200;
    void*    Unknown204;
    void*    Unknown208;
    void*    Unknown20c;
    void*    Unknown210;
    void*    Unknown214;
    Elem_004f9f00* Array218;
    uint8_t  Unknown21c[0x434];
    void*    Unknown650;
    void*    Unknown654;
    void*    Unknown658;
    void*    Unknown65c;
    void*    Unknown660;
    void*    Unknown664;
};
#pragma pack(pop)

static void gp4_free_member(void** slot)
{
    if (*slot != nullptr) {
        gp4_heap_free(*slot);
        *slot = nullptr;
    }
}

// FUNCTION: GP4 0x004f9f00
void __cdecl RenderObject_FreeAll(gp4::Regs* r)
{
    Unknown_004f9f00* self =
        reinterpret_cast<Unknown_004f9f00*>(static_cast<uintptr_t>(r->ecx));

    gp4_free_member(&self->Unknown14);
    gp4_free_member(&self->Unknown18);
    gp4_free_member(&self->Unknown1c);
    gp4_free_member(&self->Unknown20);
    gp4_free_member(&self->Unknownd0);
    gp4_free_member(&self->Unknownd4);
    gp4_free_member(&self->Unknownd8);
    gp4_free_member(&self->Unknowndc);
    gp4_free_member(&self->Unknowne0);
    gp4_free_member(&self->Unknown1fc);
    gp4_free_member(&self->Unknown200);
    gp4_free_member(&self->Unknown204);
    gp4_free_member(&self->Unknown208);
    gp4_free_member(&self->Unknown20c);
    gp4_free_member(&self->Unknown210);
    gp4_free_member(&self->Unknown214);
    gp4_free_member(&self->Unknown24);
    gp4_free_member(&self->Unknown28);
    gp4_free_member(&self->Unknown2c);

    bool loop_ran = false;
    if (self->Array218 != nullptr && self->Count54 > 0) {
        Elem_004f9f00* elem = self->Array218;
        for (int i = 0; i < self->Count54; i++, elem++) {
            gp4_free_member(&elem->Unknown90);
            gp4_free_member(&elem->Unknown94);
        }
        loop_ran = true;
    }

    gp4_free_member(reinterpret_cast<void**>(&self->Array218));

    gp4_free_member(&GP4_GLOBAL(void*, 0x00aa1ae8));
    gp4_free_member(&GP4_GLOBAL(void*, 0x00aa0820));

    gp4_free_member(&self->Unknown650);
    gp4_free_member(&self->Unknown654);
    gp4_free_member(&self->Unknown658);
    gp4_free_member(&self->Unknown65c);
    gp4_free_member(&self->Unknown660);
    gp4_free_member(&self->Unknown664);

    int last = 0;
    if (self->Unknown10 != nullptr) {
        last = gp4_heap_free(self->Unknown10);
        self->Unknown10 = nullptr;
    }

    // Caller-visible tail: eax is the last HeapFree result (0 when +0x10 was
    // null); after the array loop ecx = Count54 and edx = Count54 * 0xa0.
    r->eax = static_cast<uint32_t>(last);
    if (loop_ran) {
        r->ecx = static_cast<uint32_t>(self->Count54);
    }
    r->edx = 0;   // the caller-liveness model restores edx to its entry value (0)
}
GP4_IMPL(0x004f9f00, RenderObject_FreeAll,
         "regs(ecx:ptr[0x668]:{0x10:nptr[8]:bytes, 0x14:nptr[8]:bytes, 0x18:nptr[8]:bytes, 0x1c:nptr[8]:bytes, 0x20:nptr[8]:bytes, 0x24:nptr[8]:bytes, 0x28:nptr[8]:bytes, 0x2c:nptr[8]:bytes, 0x54:i32[0..2], 0xd0:nptr[8]:bytes, 0xd4:nptr[8]:bytes, 0xd8:nptr[8]:bytes, 0xdc:nptr[8]:bytes, 0xe0:nptr[8]:bytes, 0x1fc:nptr[8]:bytes, 0x200:nptr[8]:bytes, 0x204:nptr[8]:bytes, 0x208:nptr[8]:bytes, 0x20c:nptr[8]:bytes, 0x210:nptr[8]:bytes, 0x214:nptr[8]:bytes, 0x218:nptr[0x140]:{0x90:nptr[8]:bytes, 0x94:nptr[8]:bytes, 0x130:nptr[8]:bytes, 0x134:nptr[8]:bytes}, 0x650:nptr[8]:bytes, 0x654:nptr[8]:bytes, 0x658:nptr[8]:bytes, 0x65c:nptr[8]:bytes, 0x660:nptr[8]:bytes, 0x664:nptr[8]:bytes}) -> (); gfields={0x00aa0820:nptr[8]:bytes, 0x00aa1ae8:nptr[8]:bytes}")

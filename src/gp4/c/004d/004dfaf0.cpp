#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* block);

#pragma pack(push, 1)
struct FreeElem38_004dfaf0 {            // table entries at +0x28 / +0x2c, stride 0x38
    uint8_t Unknown00[0x14];
    void* Block14;
    uint8_t Unknown18[0x18];
    void* Block30;
    uint8_t Unknown34[4];
};
struct FreeElem50_004dfaf0 {            // inner entries, stride 0x50
    uint8_t Unknown00[0x1c];
    void* Block1c;
    uint8_t Unknown20[0x24];
    void* Block44;
    void* Block48;
    void* Block4c;
};
struct CountedTable_004dfaf0 {          // table entries at +0x38 / +0x3c, 8 bytes
    int32_t Count;
    FreeElem50_004dfaf0* Items;
};
struct Unknown_004dfaf0 {
    uint8_t Unknown00[4];
    void* Buffer04;
    void* Buffer08;
    uint32_t Flags0c;
    uint8_t Unknown10[0x14];
    int32_t Count24;
    FreeElem38_004dfaf0* Table28;
    FreeElem38_004dfaf0* Table2c;
    int32_t Count30;
    int32_t Count34;
    CountedTable_004dfaf0* Table38;
    CountedTable_004dfaf0* Table3c;
};
#pragma pack(pop)

// Release-list teardown: walks the element tables at +0x28/+0x2c (Count24/Count30 entries
// of 0x38 bytes, two heap blocks each) and the counted sub-tables at +0x38/+0x3c
// (Count34/Count30 pairs of {count, items}; each item is 0x50 bytes with four heap
// blocks freed in order +0x44, +0x48, +0x4c, +0x1c), HeapFree-ing every non-null
// block, then frees +8 and +4 and clears +0xc. Returns the old +4 value in eax.
// FUNCTION: GP4 0x004dfaf0

template <typename T>
static void HeapFreeAndClear(T*& p) {
    if (p) {
        void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
        GP4_IAT(HeapFree_t, 0x005f02a0)(heap, 0, p);
        p = 0;
    }
}

int __fastcall RenderResource_ReleaseTables(Unknown_004dfaf0* self, void* /*edx*/) {
    if (self->Table28) {
        for (int i = 0; i < self->Count24; i++) {
            HeapFreeAndClear(self->Table28[i].Block14);
            HeapFreeAndClear(self->Table28[i].Block30);
        }
        HeapFreeAndClear(self->Table28);
    }
    if (self->Table2c) {
        for (int i = 0; i < self->Count30; i++) {
            HeapFreeAndClear(self->Table2c[i].Block14);
            HeapFreeAndClear(self->Table2c[i].Block30);
        }
        HeapFreeAndClear(self->Table2c);
    }
    if (self->Table38) {
        for (int i = 0; i < self->Count34; i++) {
            CountedTable_004dfaf0* e = &self->Table38[i];
            if (e->Items) {
                for (int j = 0; j < e->Count; j++) {
                    HeapFreeAndClear(e->Items[j].Block44);
                    HeapFreeAndClear(e->Items[j].Block48);
                    HeapFreeAndClear(e->Items[j].Block4c);
                    HeapFreeAndClear(e->Items[j].Block1c);
                }
            }
            HeapFreeAndClear(e->Items);
        }
        HeapFreeAndClear(self->Table38);
    }
    if (self->Table3c) {
        for (int i = 0; i < self->Count30; i++) {
            CountedTable_004dfaf0* e = &self->Table3c[i];
            if (e->Items) {
                for (int j = 0; j < e->Count; j++) {
                    HeapFreeAndClear(e->Items[j].Block44);
                    HeapFreeAndClear(e->Items[j].Block48);
                    HeapFreeAndClear(e->Items[j].Block4c);
                    HeapFreeAndClear(e->Items[j].Block1c);
                }
            }
            HeapFreeAndClear(e->Items);
        }
        HeapFreeAndClear(self->Table3c);
    }
    HeapFreeAndClear(self->Buffer08);
    int32_t result;
    if (self->Buffer04) {
        void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
        result = GP4_IAT(HeapFree_t, 0x005f02a0)(heap, 0, self->Buffer04);
        self->Buffer04 = 0;
    } else {
        result = 0;
    }
    self->Flags0c = 0;
    return result;
}
GP4_IMPL(0x004dfaf0, RenderResource_ReleaseTables, "thiscall(ptr[0x48]:{0x4:nptr[0x10]:bytes, 0x8:nptr[0x10]:bytes, 0x24:i32[0..3], 0x28:nptr[0xe0]:{0x14*4/0x38:nptr[0x10]:bytes, 0x30*4/0x38:nptr[0x10]:bytes}, 0x2c:nptr[0xe0]:{0x14*4/0x38:nptr[0x10]:bytes, 0x30*4/0x38:nptr[0x10]:bytes}, 0x30:i32[0..3], 0x34:i32[0..3], 0x38:nptr[0x20]:{0*4/8:i32[0..2], 4*4/8:nptr[0xa0]:{0x1c:nptr[0x10]:bytes, 0x44:nptr[0x10]:bytes, 0x48:nptr[0x10]:bytes, 0x4c:nptr[0x10]:bytes, 0x6c:nptr[0x10]:bytes, 0x94:nptr[0x10]:bytes, 0x98:nptr[0x10]:bytes, 0x9c:nptr[0x10]:bytes}}, 0x3c:nptr[0x20]:{0*4/8:i32[0..2], 4*4/8:nptr[0xa0]:{0x1c:nptr[0x10]:bytes, 0x44:nptr[0x10]:bytes, 0x48:nptr[0x10]:bytes, 0x4c:nptr[0x10]:bytes, 0x6c:nptr[0x10]:bytes, 0x94:nptr[0x10]:bytes, 0x98:nptr[0x10]:bytes, 0x9c:nptr[0x10]:bytes}}}) -> i32")

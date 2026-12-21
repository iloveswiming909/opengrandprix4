#include <gp4/gp4.h>
#include <gp4/types/Class_005f0504.h>

struct Releasable { void** vtbl; };

#pragma pack(push, 1)
struct Pool024Record {
    uint8_t Unknown00[4];
    void* Block04;
    uint8_t Unknown08[0x44];
};
struct HandleSlot {
    uint8_t Unknown00[8];
    Releasable* Obj08;
};
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)(void);
typedef int (__stdcall *HeapFree_t)(void* heap, uint32_t flags, void* ptr);
typedef void (__stdcall *RelFn)(Releasable* obj);
typedef void (__thiscall *DelFn)(Releasable* obj, int flags);

// FUNCTION: GP4 0x00450ff0
int __fastcall Class_005f0504_Destructor(Class_005f0504* self) {
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    gp4::thiscall_<0x00450ec0, void>(self);

    uint32_t n = self->field_008;
    while (n != 0) {
        self->field_008 = --n;
        Pool024Record* e = &((Pool024Record*)self->pool_024)[n];
        if (e->Block04 != 0) {
            heapFree(getProcessHeap(), 0, e->Block04);
            ((Pool024Record*)self->pool_024)[self->field_008].Block04 = 0;
        }
        n = self->field_008;
    }

    n = self->cap_044;
    while (n != 0) {
        self->cap_044 = --n;
        Releasable* o = (Releasable*)self->table_02c[n];
        if (o != 0) {
            ((DelFn)o->vtbl[2])(o, 1);
        }
        n = self->cap_044;
    }

    if (self->table_02c != 0) {
        heapFree(getProcessHeap(), 0, self->table_02c);
        self->table_02c = 0;
    }

    uint8_t d = self->flag_b7c;
    while (d != 0) {
        self->flag_b7c = --d;
        Releasable* o = *(Releasable**)((uint8_t*)self + 0x90c + d * 0x14);
        if (o != 0) {
            ((RelFn)o->vtbl[2])(o);
            *(Releasable**)((uint8_t*)self + 0x90c + self->flag_b7c * 0x14) = 0;
        }
        d = self->flag_b7c;
    }

    if (self->pool_024 != 0) {
        heapFree(getProcessHeap(), 0, self->pool_024);
        self->pool_024 = 0;
    }
    if (self->pool_028 != 0) {
        heapFree(getProcessHeap(), 0, self->pool_028);
        self->pool_028 = 0;
    }

    n = self->count_b80;
    self->pool_024 = 0;
    self->pool_028 = 0;
    self->table_02c = 0;
    self->cap_03c = 0;
    self->cap_040 = 0;
    self->cap_044 = 0;
    self->field_008 = 0;
    self->field_00c = 0;
    self->last_030 = -1;
    self->last_034 = -1;
    self->last_038 = -1;
    while (n != 0) {
        self->count_b80 = --n;
        Releasable* o = ((HandleSlot*)self->slots_b90)[n].Obj08;
        if (o != 0) {
            ((RelFn)o->vtbl[2])(o);
            ((HandleSlot*)self->slots_b90)[self->count_b80].Obj08 = 0;
        }
        n = self->count_b80;
    }

    if (self->slots_b90 != 0) {
        heapFree(getProcessHeap(), 0, self->slots_b90);
        self->slots_b90 = 0;
    }

    n = self->cap_b84;
    while (n != 0) {
        self->cap_b84 = --n;
        Releasable* o = ((HandleSlot*)self->slots_b94)[n].Obj08;
        if (o != 0) {
            ((RelFn)o->vtbl[2])(o);
            ((HandleSlot*)self->slots_b94)[self->cap_b84].Obj08 = 0;
        }
        n = self->cap_b84;
    }

    if (self->slots_b94 != 0) {
        heapFree(getProcessHeap(), 0, self->slots_b94);
        self->slots_b94 = 0;
    }

    if (self->cap_ba0 != 0) {
        self->cap_ba0 = 0;
    }

    int ret = 0;
    if (self->slots_ba8 != 0) {
        ret = heapFree(getProcessHeap(), 0, self->slots_ba8);
        self->slots_ba8 = 0;
    }

    self->last_b98 = -1;
    self->last_b9c = -1;
    self->last_bac = -1;
    self->count_b80 = 0;
    self->cap_b84 = 0;
    self->cap_ba0 = 0;
    return ret;
}
GP4_IMPL(0x00450ff0, Class_005f0504_Destructor, "thiscall(ptr[0xbb8]:{8:u32[0..3], 0x24:ptr[0x100]:{4*3/0x4c:nptr[0x10]:bytes}, 0x28:nptr[0x10]:bytes, 0x2c:ptr[0x40]:{0*3/4:nptr[0x40]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}}, 0x44:u32[0..3], 0x90c*20/0x14:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}, 0xb7c:u8[0..20], 0xb80:u32[0..3], 0xb84:u32[0..3], 0xb90:ptr[0x40]:{8*3/0xc:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}}, 0xb94:ptr[0x40]:{8*3/0xc:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}}, 0xba0:u32[0..4], 0xba8:nptr[0x10]:bytes}) -> i32")

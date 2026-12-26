#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_450cb0 {
    uint32_t pad0;
    void* owner;
    uint8_t pad8[0x24];
    uint32_t* items;
    uint8_t pad30[0x08];
    uint32_t pending;
    uint8_t pad3c[0x08];
    uint32_t capacity;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeapFn)(void);
typedef void*(__stdcall* HeapAllocFn)(void*, uint32_t, uint32_t);
typedef void*(__stdcall* HeapReAllocFn)(void*, uint32_t, void*, uint32_t);

// FUNCTION: GP4 0x00450cb0
uint32_t __fastcall AllocateMesh(Unknown_450cb0* self, void* /*edx*/, uint32_t type, int32_t mode) {
    const GetProcessHeapFn getProcessHeap = GP4_IAT(GetProcessHeapFn, 0x5f02a4);

    uint32_t index = self->pending;
    if (index != 0xffffffffu) {
        self->pending = 0xffffffffu;
    } else {
        uint32_t cap = self->capacity;
        index = 0;
        if (cap != 0) {
            uint32_t* items = self->items;
            while (index < cap && items[index] != 0) {
                ++index;
            }
        }
        if (index >= cap) {
            uint32_t* old = self->items;
            index = cap;
            uint32_t newCap = cap + 0x400u;
            self->capacity = newCap;
            uint32_t* items;
            if (old == 0) {
                items = (uint32_t*)GP4_IAT(HeapAllocFn, 0x5f02a8)(getProcessHeap(), 0, newCap * 4u);
            } else {
                items = (uint32_t*)GP4_IAT(HeapReAllocFn, 0x5f029c)(getProcessHeap(), 0, old, newCap * 4u);
            }
            self->items = items;
            for (uint32_t i = 0; i < 0x400u; ++i) {
                items[index + i] = 0;
            }
        }
    }

    switch (type) {
    case 0: {
        void* mem = GP4_IAT(HeapAllocFn, 0x5f02a8)(getProcessHeap(), 0, 0x298u);
        if (mem != 0) {
            self->items[index] = gp4::thiscall_<0x00454370, uint32_t>(mem, self->owner, mode);
        } else {
            self->items[index] = 0;
        }
        break;
    }
    case 1: {
        void* mem = GP4_IAT(HeapAllocFn, 0x5f02a8)(getProcessHeap(), 0, 0x2a8u);
        if (mem != 0) {
            self->items[index] = gp4::thiscall_<0x0045f150, uint32_t>(mem, self->owner, mode);
        } else {
            self->items[index] = 0;
        }
        break;
    }
    case 2: {
        void* mem = GP4_IAT(HeapAllocFn, 0x5f02a8)(getProcessHeap(), 0, 0x2fcu);
        if (mem != 0) {
            self->items[index] = gp4::thiscall_<0x00448ea0, uint32_t>(mem, self->owner, mode);
        } else {
            self->items[index] = 0;
        }
        break;
    }
    case 3: {
        void* mem = GP4_IAT(HeapAllocFn, 0x5f02a8)(getProcessHeap(), 0, 0x354u);
        if (mem != 0) {
            self->items[index] = gp4::thiscall_<0x004522b0, uint32_t>(mem, self->owner, mode);
        } else {
            self->items[index] = 0;
        }
        break;
    }
    default:
        break;
    }

    if (index < self->capacity - 1u && self->items[index + 1] == 0) {
        self->pending = index + 1u;
    }
    return index;
}
GP4_IMPL(0x00450cb0, AllocateMesh,
         "thiscall(ptr[0x48]:{0x04:ptr[0x08]:{0x04:ptr[0x44]:layout=vec_00450b20}, "
         "0x2c:ptr[0x40]:{0*16/4:u32{=0,1}}@heap, 0x38:u32{=0xffffffff,0,1,2,3}, "
         "0x44:u32{=1,2,3,4}}, u32{=0,1,2,3,4}, i32{=0}) -> i32; allocfail=1")

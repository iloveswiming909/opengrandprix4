#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/proposed/Class_005f04b8.h>
#include <gp4/types/proposed/Class_005f0504.h>

#pragma pack(push, 1)
struct IndexBufferSlot_0044f220 {
    uint32_t key;
    uint32_t length;
    IDirect3DIndexBuffer8* object;
};
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)();
typedef void* (__stdcall *HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef void* (__stdcall *HeapReAlloc_t)(void* heap, uint32_t flags, void* memory, uint32_t bytes);

// Allocates a slot in the second handle pool, creates an index buffer through the owner's device and copies the
// created interface pointer to the caller's output. The slot key is the final argument; +4 is the buffer length.
// FUNCTION: GP4 0x0044f220
int32_t __fastcall FUN_0044f220(Class_005f0504* self, void* /*edx*/, uint32_t length, uint32_t usage,
                                uint32_t format, uint32_t pool, uint32_t* out, uint32_t key) {
    uint32_t index;
    if (self->last_b9c != -1) {
        index = static_cast<uint32_t>(self->last_b9c);
        self->last_b9c = -1;
    } else {
        const uint32_t oldCapacity = self->cap_b84;
        index = 0;
        if (oldCapacity != 0) {
            IndexBufferSlot_0044f220* slots = static_cast<IndexBufferSlot_0044f220*>(self->slots_b94);
            while (slots[index].object != nullptr) {
                ++index;
                if (index >= oldCapacity) {
                    break;
                }
            }
        }
        if (oldCapacity <= index) {
            void* oldSlots = self->slots_b94;
            index = oldCapacity;
            const uint32_t newCapacity = oldCapacity + 0x400;
            self->cap_b84 = newCapacity;
            const uint32_t bytes = newCapacity * 0xc;
            void* newSlots;
            if (oldSlots == nullptr) {
                void* heap = GP4_IAT(GetProcessHeap_t, 0x5f02a4)();
                newSlots = GP4_IAT(HeapAlloc_t, 0x5f02a8)(heap, 0, bytes);
            } else {
                void* heap = GP4_IAT(GetProcessHeap_t, 0x5f02a4)();
                newSlots = GP4_IAT(HeapReAlloc_t, 0x5f029c)(heap, 0, oldSlots, bytes);
            }
            self->slots_b94 = newSlots;
            uint32_t* clear = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(newSlots) + oldCapacity * 0xc);
            for (uint32_t left = 0xc00; left != 0; --left) {
                *clear++ = 0;
            }
        }
    }

    IndexBufferSlot_0044f220* slots = static_cast<IndexBufferSlot_0044f220*>(self->slots_b94);
    IndexBufferSlot_0044f220* slot = slots + index;
    slot->key = key;
    slot->length = length;
    Class_005f04b8* owner = static_cast<Class_005f04b8*>(self->owner_004);
    const int32_t result = owner->device_008->CreateIndexBuffer(length, usage, format, pool, &slot->object);
    *out = reinterpret_cast<uint32_t>(slot->object);
    if (index < self->cap_b84 - 1 && slots[index + 1].object == nullptr) {
        self->last_b9c = index + 1;
    }
    return result;
}
GP4_IMPL(0x0044f220, FUN_0044f220, "thiscall(ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb84:u32{=2}, 0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb9c:i32{=-1,0,1}}, u32{120,0x108,0x114,0x738,0x11b8}, u32{=8,0x208}, u32{=101}, u32{0,1}, ptr[4]:bytes, i32) -> i32")

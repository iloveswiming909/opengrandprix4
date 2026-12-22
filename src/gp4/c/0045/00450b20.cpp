#include <gp4/gp4.h>

struct Unknown_00450b20 {
    uint8_t pad0[0x0c];
    uint32_t count0c;
    uint8_t pad10[0x18];
    uint8_t* data28;
    uint8_t pad2c[0x08];
    uint32_t pending34;
    uint8_t pad38[0x08];
    uint32_t capacity40;
};

typedef void*(__stdcall* GetProcessHeapFn)(void);
typedef void*(__stdcall* HeapAllocFn)(void*, uint32_t, uint32_t);
typedef void*(__stdcall* HeapReAllocFn)(void*, uint32_t, void*, uint32_t);
typedef void(__stdcall* OutputDebugStringAFn)(const char*);

// FUNCTION: GP4 0x00450b20
uint32_t __fastcall FUN_00450b20(Unknown_00450b20* self, void* /*edx*/, const uint32_t* src, uint32_t unused) {
    (void)unused;
    uint32_t index = self->count0c;
    uint32_t pending = self->pending34;
    if (pending != 0xffffffffu) {
        index = pending;
        self->pending34 = 0xffffffffu;
    }

    if (index == self->count0c) {
        uint32_t cap = self->capacity40;
        uint32_t count = self->count0c;
        if (count >= cap) {
            uint32_t newCap = cap + 0x800u;
            uint8_t* data = self->data28;
            uint32_t newBytes = newCap * 0x54u;
            self->capacity40 = newCap;

            if (data == 0) {
                void* heap = GP4_IAT(GetProcessHeapFn, 0x5f02a4)();
                data = (uint8_t*)GP4_IAT(HeapAllocFn, 0x5f02a8)(heap, 0, newBytes);
            } else {
                void* heap = GP4_IAT(GetProcessHeapFn, 0x5f02a4)();
                data = (uint8_t*)GP4_IAT(HeapReAllocFn, 0x5f029c)(heap, 0, data, newBytes);
            }
            self->data28 = data;

            uint32_t* dst = (uint32_t*)(data + cap * 0x54u);
            uint32_t clearBytes = newCap * 0x54u - cap * 0x54u;
            uint32_t clearDwords = clearBytes >> 2;
            for (uint32_t i = 0; i < clearDwords; ++i) {
                dst[i] = 0;
            }
            uint8_t* dstBytes = (uint8_t*)(dst + clearDwords);
            for (uint32_t i = 0; i < (clearBytes & 3u); ++i) {
                dstBytes[i] = 0;
            }

            GP4_IAT(OutputDebugStringAFn, 0x5f0290)(GP4_ARRAY(const char, 0x0063ea80));
        }
        self->count0c = self->count0c + 1;
    }

    uint32_t* dstRec = (uint32_t*)(self->data28 + index * 0x54u);
    for (int i = 0; i < 0x15; ++i) {
        dstRec[i] = src[i];
    }
    *(uint32_t*)(self->data28 + index * 0x54u) = 1;
    return index;
}
GP4_IMPL(0x00450b20, FUN_00450b20, "thiscall(ptr[0x44]:layout=vec_00450b20, ptr[0x54]:bytes, i32) -> u32")
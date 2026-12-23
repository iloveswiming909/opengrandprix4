#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);

struct Unknown_00456ad0_Array {
    virtual void Release(int flags);
};

#pragma pack(push, 1)
struct Unknown_00456ad0 {
    uint8_t Unknown000[0x1b0];
    uint32_t Count;                     // +0x1b0
    Unknown_00456ad0_Array* Elements;   // +0x1b4, stride 0x34
    void* Buffers[7];                   // +0x1b8
    uint8_t Unknown1d4[0x10];
    void* Bits;                         // +0x1e4
    uint32_t BitWords;                  // +0x1e8
};
#pragma pack(pop)

// (Re)allocates the object's element array of `count` entries, its seven per-element
// buffers and its one-bit-per-element mask, then initialises each element.
// FUNCTION: GP4 0x00456ad0
void __fastcall FUN_00456ad0(Unknown_00456ad0* self, void* /*edx*/, uint32_t count) {
    self->Count = count;
    if (self->Elements != 0) {
        self->Elements->Release(3);
    }

    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const uint32_t n = self->Count;

    uint32_t* block = (uint32_t*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(getProcessHeap(), 0, n * 0x34 + 4);
    uint8_t* elements;
    if (block != 0) {
        elements = (uint8_t*)(block + 1);
        *block = n;
        gp4::stdcall_<0x005dbb2e, void>(elements, 0x34, n, 0x0045afb0, 0x0045afe0);
    } else {
        elements = 0;
    }

    const uint32_t m = self->Count;
    self->Elements = (Unknown_00456ad0_Array*)elements;
    self->Buffers[0] = GP4_IAT(HeapAlloc_t, 0x005f02a8)(getProcessHeap(), 0, m * 0x14);
    self->Buffers[1] = GP4_IAT(HeapAlloc_t, 0x005f02a8)(getProcessHeap(), 0, m * 0x3c);
    self->Buffers[2] = GP4_IAT(HeapAlloc_t, 0x005f02a8)(getProcessHeap(), 0, m * 0x94);
    self->Buffers[3] = GP4_IAT(HeapAlloc_t, 0x005f02a8)(getProcessHeap(), 0, m * 0xc);
    self->Buffers[4] = GP4_IAT(HeapAlloc_t, 0x005f02a8)(getProcessHeap(), 0, m << 4);
    self->Buffers[5] = GP4_IAT(HeapAlloc_t, 0x005f02a8)(getProcessHeap(), 0, m * 0x24);
    self->Buffers[6] = GP4_IAT(HeapAlloc_t, 0x005f02a8)(getProcessHeap(), 0, m * 0x88);

    for (uint32_t i = 0; i < self->Count; i++) {
        gp4::thiscall_<0x0045afc0, void>((uint8_t*)self->Elements + i * 0x34, self, &self->Buffers[0], i);
    }

    self->BitWords = (self->Count + 0x1f) >> 5;
    self->Bits = GP4_IAT(HeapAlloc_t, 0x005f02a8)(getProcessHeap(), 0, self->BitWords * 4);

    for (uint32_t j = 0; j < self->Count; j++) {
        gp4::thiscall_<0x0045b4c0, void>((uint8_t*)self->Elements + j * 0x34);
    }
}
GP4_IMPL(0x00456ad0, FUN_00456ad0, "thiscall(ptr[0x200]:{*bytes, 0x1b4:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x005a82b0,0x005a8270}}}}, i32[0..40]) -> void")

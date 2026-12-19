#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Owner_0049f270 {
    uint8_t Unknown00[4];
    uint8_t* Manager04;
};
struct Unknown_0049f270 {
    const uint32_t* Vtable00;
    Owner_0049f270* Owner04;
    uint8_t Unknown08[4];
    int32_t Buffer0c;
    uint8_t Unknown10[0xc];
    int32_t Resources1c[5];
};
#pragma pack(pop)

#define DAT_00a56534 GP4_GLOBAL(int32_t, 0x00a56534)
#define DAT_00a56594 GP4_GLOBAL(int32_t, 0x00a56594)

// Deleting destructor: frees the buffer, the shared resource (when the last instance goes) and
// five resource slots, then the object itself when bit 0 of `flags` is set.
// FUNCTION: GP4 0x0049f270
Unknown_0049f270* __fastcall FUN_0049f270(Unknown_0049f270* self, void* /*edx*/, uint8_t flags) {
    self->Vtable00 = (const uint32_t*)0x005f0aac;
    if (self->Buffer0c != 0) {
        gp4::cdecl_<0x005dc114, int>(self->Buffer0c);
    }
    DAT_00a56594 = DAT_00a56594 - 1;
    if (DAT_00a56594 == 0 && DAT_00a56534 != 0) {
        gp4::thiscall_<0x0044f350, int>(((void**)self->Owner04)[1], (void*)0x00a56534);
        DAT_00a56534 = 0;
    }
    for (int i = 0; i < 5; i++) {
        if (self->Resources1c[i] != -1) {
            gp4::thiscall_<0x00451220, int>(((void**)self->Owner04)[1], self->Resources1c[i]);
        }
    }
    if ((flags & 1) != 0) {
        HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x5f02a0);
        GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
        heapFree(getHeap(), 0, self);
    }
    return self;
}
GP4_IMPL(0x0049f270, FUN_0049f270, "thiscall(ptr[0x40]:{4:ptr[0x10]:{4:ptr[0x40]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes}}}, 0xc:u32{=0}, 0x1c*5/4:i32{=-1,0,1}}, i32{=0,1}) -> i32; gfields={0x00a56594:u32{=1,2}, 0x00a56534:u32{=0,0x00a80100}}")

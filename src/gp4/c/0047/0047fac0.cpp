#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeapFn)(void);
typedef int (__stdcall* HeapFreeFn)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct Unknown_0047fac0 {
    uint8_t Unknown00[0x38];
    void* Blocks38[21];          // 0x38..0x88: heap blocks, each releasing its own buffer first
    void* ComObject8c;           // 0x8c: COM interface, released through vtable slot +8
};
#pragma pack(pop)

typedef uint32_t (__stdcall* ReleaseFn)(void*);

// Destructor: frees the 21 owned blocks at 0x38..0x88 (inner buffer via 0x00481710, then the block
// itself from the process heap), releases the COM object at 0x8c, then runs the base destructor
// 0x0046bbb0 (vtable reset), which leaves eax as it was.
// FUNCTION: GP4 0x0047fac0
int __fastcall FUN_0047fac0(Unknown_0047fac0* self, void* /*edx*/) {
    for (int i = 0; i < 21; ++i) {
        void* block = self->Blocks38[i];
        if (block != nullptr) {
            gp4::thiscall_<0x00481710, void>(block);
            GP4_IAT(HeapFreeFn, 0x5f02a0)(GP4_IAT(GetProcessHeapFn, 0x5f02a4)(), 0, block);
        }
    }
    uint32_t result = 0;
    void* com = self->ComObject8c;
    if (com != nullptr) {
        result = (*(ReleaseFn**)com)[2](com);
    }
    gp4::Regs r = {};
    r.ecx = (uint32_t)self;
    r.eax = result;
    gp4::call_regs(0x0046bbb0, r);
    return (int)r.eax;
}
GP4_IMPL(0x0047fac0, FUN_0047fac0, "thiscall(ptr[0x98]:{0x38*21/4:nptr[0x10]:{0:u32{=0}}, 0x8c:nptr[16]:com=IDirect3DTexture8}) -> i32")

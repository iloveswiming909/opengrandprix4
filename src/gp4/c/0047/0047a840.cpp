#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0047a840 {
    uint8_t Unknown000[0x19c];
    void* Slot019c[40];                // +0x19c .. +0x23b heap blocks freed one by one
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeapFn)();
typedef int32_t(__stdcall* HeapFreeFn)(void*, uint32_t, void*);

// Destructor body: frees the forty heap blocks at +0x19c (each first torn down by 0x0047ed50), then
// runs the member destructors 0x0046bbb0 on the sub-objects at +0x160 and +0x130. Returns the
// last member destructor's eax.
// FUNCTION: GP4 0x0047a840
int32_t __fastcall FUN_0047a840(Unknown_0047a840* self, void* /*edx*/) {
    for (int i = 0; i < 40; i++) {
        void* block = self->Slot019c[i];
        if (block != nullptr) {
            gp4::thiscall_<0x0047ed50, int32_t>(block);
            void* heap = GP4_IAT(GetProcessHeapFn, 0x005f02a4)();
            GP4_IAT(HeapFreeFn, 0x005f02a0)(heap, 0, block);
        }
    }
    gp4::Regs call = {};
    call.eflags = 0x246;
    call.eax = (uint32_t)(uintptr_t)self;
    call.ecx = (uint32_t)(uintptr_t)self + 0x160;
    gp4::call_regs(0x0046bbb0, call);
    call.ecx = (uint32_t)(uintptr_t)self + 0x130;
    gp4::call_regs(0x0046bbb0, call);
    return (int32_t)call.eax;
}
GP4_IMPL(0x0047a840, FUN_0047a840, "thiscall(ptr[0x300]:{0x19c*40/4:nptr[0x100]:{0x5c:i32[0..4], 0xc*4/4:nptr[0xb0]:{0xa4:nptr[0x10]+1:{0:u8{=0,1,2,0xff}}, 8:nptr[0x10]+1:{0:u8{=0,1,2,0xff}}}}}) -> i32")

#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);

// Destructor body: releases the eight owned objects at +0x3c..+0x58 (each through FUN_00481710,
// then HeapFree) and ends with the base vtable store on this+4 (FUN_0046bbb0, which leaves eax
// alone). eax on return is therefore the last HeapFree result, or with nothing to release the
// previous exception-list head read by the prologue.
// FUNCTION: GP4 0x00482460
int __fastcall FUN_00482460(uint8_t* self, void* /*edx*/) {
    int result = (int)gp4::seh_head();
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    void** slot = (void**)(self + 0x3c);
#define RELEASE(i)                                        \
    {                                                     \
        void* p = slot[i];                                \
        if (p) {                                          \
            gp4::thiscall_<0x00481710, void>(p);          \
            result = heapFree(getHeap(), 0, p);           \
        }                                                 \
    }
    RELEASE(0)
    RELEASE(1)
    RELEASE(2)
    RELEASE(3)
    RELEASE(4)
    RELEASE(5)
    RELEASE(6)
    RELEASE(7)
#undef RELEASE
    gp4::Regs r = {};
    r.ecx = (uint32_t)(self + 4);
    r.eax = (uint32_t)result;
    gp4::call_regs(0x0046bbb0, r);
    return (int)r.eax;
}
GP4_IMPL(0x00482460, FUN_00482460,
         "thiscall(ptr[0x100]:{0x3c*8/4:nptr[0x10]:{0:u32{=0}}}) -> i32")

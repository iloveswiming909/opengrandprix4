#include <gp4/gp4.h>

typedef void* (__stdcall* GlobalFree_t)(void* mem);

// Frees the global memory block held in 0x00b1bfac, if any, and clears the pointer.
// Callers read ecx/edx: unchanged when nothing is freed, clobbered (zeroed by the emulated import) by the call.
// FUNCTION: GP4 0x00507ab0
void __cdecl FUN_00507ab0(gp4::Regs* r) {
    void* block = GP4_GLOBAL(void*, 0x00b1bfac);
    if (block != nullptr) {
        GP4_IAT(GlobalFree_t, 0x005f0244)(block);
        GP4_GLOBAL(void*, 0x00b1bfac) = nullptr;
        r->ecx = 0;
        r->edx = 0;
    }
}
GP4_IMPL(0x00507ab0, FUN_00507ab0, "regs(ecx:u32, edx:u32) -> (ecx, edx); gfields={0x00b1bfac:nptr[0x10]:bytes}")

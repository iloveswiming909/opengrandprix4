#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct Unknown_00471df0 {
    uint32_t Unknown00;
    uint8_t* Data04;  // just past a one-byte reference count
    uint32_t Unknown08;
    uint32_t Unknown0c;
};
#pragma pack(pop)

// Like 0x00471da0 but the release only happens when the flag argument is non-zero; always clears +4/+8/+0xc.
// Callers read ecx/edx on exit: cl holds the reference count loaded when a block was released.
// FUNCTION: GP4 0x00471df0
void __cdecl FUN_00471df0(gp4::Regs* r, int32_t release) {
    Unknown_00471df0* self = reinterpret_cast<Unknown_00471df0*>(r->ecx);
    if ((release & 0xff) != 0) {
        uint8_t* data = self->Data04;
        if (data != nullptr) {
            uint8_t count = data[-1];
            uint8_t* block = data - 1;
            uint8_t cl = count;
            if (count == 0 || count == 0xff) {
                GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, block);
                r->edx = 0;  // the import call leaves ecx/edx clobbered (the emulated HeapFree zeroes them)
                cl = 0;
                r->ecx = 0;
            } else {
                cl = static_cast<uint8_t>(count - 1);
                *block = cl;
            }
            if (count != 0 && count != 0xff) r->ecx = (r->ecx & 0xffffff00u) | cl;
        }
    }
    self->Data04 = nullptr;
    self->Unknown08 = 0;
    self->Unknown0c = 0;
}
GP4_IMPL(0x00471df0, FUN_00471df0, "regs(ecx:ptr[0x20]:u32{=0,0x00a565b1,0x00a565b5,0x005f0cad}, eax:u32, edx:u32, arg0:i32{=0,1}) -> (ecx, edx); pop=4")

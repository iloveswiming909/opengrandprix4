#include <gp4/gp4.h>
#include <gp4/flags.h>

#define DAT_00b1c7f0 GP4_GLOBAL(uint32_t, 0x00b1c7f0)
#define g_dwF1AudioDataReceiverPtr GP4_GLOBAL(uint32_t, 0x00b1d3d8)
#define g_dwF1AudioDataTransferPtr GP4_GLOBAL(uint32_t, 0x00b1d3dc)

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef void (__stdcall* OutputDebugStringA_t)(const char*);

// Creates the audio data receiver (0x14-byte block) and transfer objects (0x17d8 bytes), logging an
// error string when either allocation or construction fails. Always returns 1.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwF1AudioDataReceiverPtr, g_dwF1AudioDataTransferPtr.
// FUNCTION: GP4 0x00509f00
void __cdecl F1AudioData_CreateObjects(gp4::Regs* r)
{
    gp4::Regs c = *r;
    void* p = GP4_IAT(HeapAlloc_t, 0x5f02a8)(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, 0x14);
    if (p) {
        c.ecx = (uint32_t)p;
        const uint32_t args[1] = {DAT_00b1c7f0};
        gp4::call_regs_stdcall(0x004cac70, c, args);
        g_dwF1AudioDataReceiverPtr = c.eax;
    } else {
        g_dwF1AudioDataReceiverPtr = 0;
    }
    if (g_dwF1AudioDataReceiverPtr == 0) {
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(0));
        const uint32_t text[1] = {0x0066d6d8};
        gp4::call_regs_stdcall(GP4_GLOBAL(uint32_t, 0x005f0290), c, text);   // ecx and edx as it leaves them
        r->ecx = c.ecx;
        r->edx = c.edx;
        r->eflags = c.eflags;
        r->eax = 1;
        return;
    }
    p = GP4_IAT(HeapAlloc_t, 0x5f02a8)(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, 0x17d8);
    if (p) {
        c.ecx = (uint32_t)p;
        const uint32_t args[1] = {g_dwF1AudioDataReceiverPtr};
        gp4::call_regs_stdcall(0x004cb7d0, c, args);
        g_dwF1AudioDataTransferPtr = c.eax;
    } else {
        g_dwF1AudioDataTransferPtr = 0;
    }
    if (g_dwF1AudioDataTransferPtr == 0) {
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)((const char*)0x0066d6a4);
    }
    c.ecx = g_dwF1AudioDataTransferPtr;
    gp4::call_regs(0x004cb790, c);
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->eflags = c.eflags;
    r->eax = 1;
}
GP4_IMPL(0x00509f00, F1AudioData_CreateObjects, "regs() -> (eax, ecx, edx, cf, pf, af, zf, sf, of); model=0x4cac70+0x4cb7d0+0x4cb790; allocfail=2")

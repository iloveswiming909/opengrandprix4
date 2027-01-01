#include <gp4/gp4.h>

static __declspec(noinline) void EndPrinterJob(gp4::Regs* r) {
    gp4::call_regs(0x005082c0, *r);
}

static __declspec(noinline) void PopWaitWindow(gp4::Regs* r) {
    gp4::call_regs(0x0054fb87, *r);
}

static __declspec(noinline) void SaveTextJob(gp4::Regs* r) {
    gp4::call_regs(0x005449b3, *r);
}

static __declspec(noinline) void FreeTextBuffer(gp4::Regs* r) {
    gp4::call_regs(0x00544a34, *r);
}

// Ends a print job: on the printer it runs EndPage/EndDoc (0x005082c0) and pops the wait window;
// for a text file it saves ECX lines (0x005449b3) and frees the buffer (0x00544a34).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00544993
void __cdecl PrintJob_End_ECXlines(gp4::Regs* r) {
    if (GP4_GLOBAL(uint8_t, 0x007ab53c) == 0u) {
        EndPrinterJob(r);
        PopWaitWindow(r);
    } else {
        SaveTextJob(r);
        FreeTextBuffer(r);
    }
}
GP4_IMPL(0x00544993, PrintJob_End_ECXlines, "regs(eax:u32, ebx:u32, ecx:u32[0..21], edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ecx, edx); globals=layout=texttable_00835846; gfields={0x007ab53c:u8{=0,1}, 0x00831568:u32{=0x00a06000}}; model=0x52e1bc+0x53c8c8+0x54fb87")

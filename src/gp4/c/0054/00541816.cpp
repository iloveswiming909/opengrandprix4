#include <gp4/gp4.h>
#include <gp4/flags.h>

// Sends the memory block eax (ecx bytes) to the other players: one chunk per turn until nothing is left.
// FUNCTION: GP4 0x00541816
void __cdecl MemBlockXfer_SendBlocking_Unreferenced(gp4::Regs* r)
{
    gp4::call_regs(0x00541830, *r);  // MemBlockXfer_Init_EAXblock_ECXsize
    do {
        gp4::call_regs(0x00541864, *r);  // MemBlockXfer_SendNextChunk
        gp4::call_regs(0x005418b0, *r);  // MemBlockXfer_PollSend_CFmore
    } while (r->eflags & gp4::flags::CF);
}
GP4_IMPL(0x00541816, MemBlockXfer_SendBlocking_Unreferenced, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x541864+0x54032a; gfields={0x00830840:u32{=0,1,5}, 0x007ab020:u8{=0,1,1,2,2,3}}")

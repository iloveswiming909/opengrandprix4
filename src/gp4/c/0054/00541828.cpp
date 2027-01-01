#include <gp4/gp4.h>
#include <gp4/flags.h>

// Receives a memory block from the session host: waits until every chunk has arrived.
// FUNCTION: GP4 0x00541828
void __cdecl MemBlockXfer_ReceiveBlocking_Unreferenced(gp4::Regs* r)
{
    do {
        gp4::call_regs(0x005418dd, *r);  // MemBlockXfer_PollReceive_CFmore
    } while (r->eflags & gp4::flags::CF);
}
GP4_IMPL(0x00541828, MemBlockXfer_ReceiveBlocking_Unreferenced, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54032a; gfields={0x00830824:u32{=0,1,0xffffffff}, 0x00830828:u32{=0,1,0xffffffff}, 0x00b1bb40:u32{=0,1}, 0x00ae6b64:u32{=0,1}, 0x007ab020:u8{=0,1,1,2,2,3}, 0x00830840:u32{=0,1,5}}")

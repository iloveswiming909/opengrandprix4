#include <gp4/gp4.h>
#include <gp4/flags.h>

// Loads the data file of the selected track.
// FUNCTION: GP4 0x00532360
void __cdecl FUN_00532360(gp4::Regs* r)
{
    r->eax = GP4_GLOBAL(uint32_t, 0x007ad894);  // trackIndex
    gp4::call_regs(0x00536a48, *r);             // TrackFile_LoadCircuitDat_CF
}
GP4_IMPL(0x00532360, FUN_00532360, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5364c5+0x54a268+0x53c8c8+0x53c8af; gfields={0x0081ea40:u32{=0,0,1}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x00a562e9:u8{=0}, 0x008293ec:u32{=0xffffffff,0,1}, 0x008293f4:u32[0..0x3ff], 0x008293f8:u32[0..0x3ff], 0x0081ea08*26/1:u8{=0,1,2,3,4,6,7,8,9,10,11,12,13,14,15,5}, 0x008914e8:ptr[0x100]:u8{=0}, 0x007ad817:u8{=0,0,1}, 0x00829418:u32, 0x007ad894:u32[0..15], 0x00824566:u8{=0,1}, 0x00824567:u8{=0,6}}")

#include <gp4/gp4.h>
#include <gp4/flags.h>

// Menu of the items in mask cl: the others are locked. Returns the chosen item in eax.
// FUNCTION: GP4 0x00532865
void __cdecl FUN_00532865(gp4::Regs* r)
{
    gp4::Regs scratch = *r;
    gp4::call_regs(0x00503970, scratch);
    const uint32_t itemMask = r->ecx;
    r->eax = 0x30c;
    gp4::call_regs(0x00527f80, *r);  // MenuBg_RemovedLoadBitmapStub_EAX
    r->eax = (itemMask & 0xffu) ^ 0xffu;
    r->esi = 0x0084ad3c;
    gp4::call_regs(0x0053e4db, *r);  // Menu_SetItemsLockedByMask32_ESI_EAX
    gp4::call_regs(0x0053c8af, *r);  // Menu_RunMenuDef_ESI_RetEAX
}
GP4_IMPL(0x00532865, FUN_00532865, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x53c8af; gfields={0x00b2dd0c:nptr[0x2800]:{0x648:u8{=0}}, 0x00b35afc*4/4:nptr[0x60]:{0x10:i32{=0,1}, 0x50:u32{=0}, 0x4c:u32{=0}}, 0x009ed5b4:u32{=0,2,4}}")

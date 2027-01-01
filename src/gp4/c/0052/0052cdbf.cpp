#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kDescriptor = 0x0081e418;
static const uint32_t kData = 0x007c2b3c;
static const uint32_t kDataSize = 0x32e;

static void CopyData(gp4::Regs* r, uint32_t to, uint32_t from)
{
    for (uint32_t i = 0; i < kDataSize; ++i) {
        GP4_GLOBAL(uint8_t, to + i) = GP4_GLOBAL(uint8_t, from + i);
    }
    r->esi = from + kDataSize;
    r->edi = to + kDataSize;
    r->ecx = 0;
}

// Runs the menu picture routine (argument 0 = load, -1 = save); the registers are kept (pushal/popal).
static void ShowMenuPicture(gp4::Regs* r, uint32_t menuPicture)
{
    gp4::Regs saved = *r;
    const uint32_t args[1] = {menuPicture};
    gp4::call_regs_stdcall(0x00503530, saved, args);
    r->eflags = saved.eflags;
}

// Loads a file of driver and team names into the game's name tables.
// FUNCTION: GP4 0x0052cdbf
void __cdecl DriverSelect_LoadNamesFile(gp4::Regs* r)
{
    ShowMenuPicture(r, 0);
    gp4::call_regs(0x0054acd3, *r);  // NetLink_EnterBusySection_CF
    if (!(r->eflags & gp4::flags::CF)) {
        return;
    }
    r->eax = kDataSize;
    gp4::call_regs(0x00538a77, *r);  // ImmFixed_ReserveAtTop_OrShowError_CF
    if (!(r->eflags & gp4::flags::CF)) {
        r->esi = kDescriptor;
        GP4_GLOBAL(uint32_t, kDescriptor + 0x34) = 0xf2;  // title text
        GP4_GLOBAL(uint32_t, kDescriptor + 0x38) = r->eax;  // temporary buffer
        gp4::call_regs(0x0052e1bc, *r);  // FileDlg_RunDialog_ESI
        if (!(r->eflags & gp4::flags::CF)) {
            gp4::call_regs(0x00535ccf, *r);  // File_ReadWithErrorBox_CF
            if (!(r->eflags & gp4::flags::CF)) {
                CopyData(r, kData, GP4_GLOBAL(uint32_t, kDescriptor + 0x38));
                r->esi = 0x0081e474;
                gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
            }
        }
        r->eax = kDataSize;
        gp4::call_regs(0x00538a24, *r);  // ImmFixed_ReleaseAtTop_EAXsize_CF
    }
    gp4::call_regs(0x0054ad3c, *r);  // NetLink_LeaveBusySection
}
GP4_IMPL(0x0052cdbf, DriverSelect_LoadNamesFile, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+pool_005389b9+strs_0052ec6c; model=0x52e1bc+0x53c8c8+0x54ad3c+0x54acd3+0x549d26+0x535ccf; gfields={0x007a93e0:ptr[0x100]:u8{=0,0,0,1,2}, 0x007a93dc:u32[1..0x40], 0x007a93d4:i32[-0x100..0x100], 0x007a93d8:i32[-0x100..0x100], 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00829704:u32{=0xfffffffe}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x008293fc:u8{=0,0xff}, 0x00824566:u8{=0,1,0x17}, 0x007ad894:u32[0..16], 0x0066a66c:u8}")

#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kSetupFile = 0x0081d23c;  // descriptor of the set-up files
enum { kFileSize = 0xf28 };

static __declspec(noinline) void CopyBytes(uint32_t to, uint32_t from, uint32_t size)
{
    for (uint32_t i = 0; i < size; ++i) {
        GP4_GLOBAL(uint8_t, to + i) = GP4_GLOBAL(uint8_t, from + i);
    }
}

// Tells the 3D menu scene; the registers are kept (pushal/popal).
static __declspec(noinline) void NotifyScene(gp4::Regs* r, uint32_t direction)
{
    gp4::Regs saved = *r;
    const uint32_t args[1] = {direction};
    gp4::call_regs_stdcall(0x00503530, saved, args);
    r->eflags = saved.eflags;
}

// Car set-up menu: loads the set-ups of this driver for all tracks from a file.
// FUNCTION: GP4 0x00528f34
void __cdecl CarSetup_LoadAllTracksFile(gp4::Regs* r)
{
    NotifyScene(r, 0);
    r->eax = kFileSize;
    gp4::call_regs(0x00538a77, *r);  // ImmFixed_ReserveAtTop_OrShowError_CF
    if (r->eflags & gp4::flags::CF) {
        return;
    }
    const uint32_t file = kSetupFile;
    GP4_GLOBAL(uint32_t, file + 0x34) = 0x5dd;  // title text
    GP4_GLOBAL(uint32_t, file + 0x38) = r->eax;  // buffer
    GP4_GLOBAL(uint32_t, file + 0x44) = kFileSize;
    GP4_GLOBAL(uint32_t, file + 0x48) = kFileSize;
    GP4_GLOBAL(uint32_t, file + 0x4c) = 0x10;
    GP4_GLOBAL(uint8_t, file + 0x50) = 4;
    GP4_GLOBAL(uint8_t, file + 0x51) = 0;
    GP4_GLOBAL(uint8_t, file + 0x52) = 0xff;
    r->esi = file;
    gp4::call_regs(0x0052e1bc, *r);  // FileDlg_RunDialog_ESI
    if (!(r->eflags & gp4::flags::CF)) {
        gp4::call_regs(0x00535ccf, *r);  // File_ReadWithErrorBox_CF
        if (!(r->eflags & gp4::flags::CF)) {
            r->esi = GP4_GLOBAL(uint32_t, file + 0x38);
            r->eax = GP4_GLOBAL(uint32_t, 0x007c2f28);  // g_nCarSetup_DriverSlotIndex
            gp4::call_regs(0x0052a254, *r);             // CarSetup_GetDriverBlockAddr_EAX
            CopyBytes(r->eax, r->esi, kFileSize);
            gp4::call_regs(0x0052ab04, *r);  // CarSetup_LoopAllRecordAddrs_NoEffect
            gp4::call_regs(0x0052a12d, *r);  // CarSetup_CopyStoredSetupToEditBuf
            gp4::call_regs(0x0043ba31, *r);  // CarSetup_FixUpAllStoredSetups
            r->esi = 0x0081d2ec;
            gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
        }
    }
    r->eax = kFileSize;
    gp4::call_regs(0x00538a24, *r);  // ImmFixed_ReleaseAtTop_EAXsize_CF
}
GP4_IMPL(0x00528f34, CarSetup_LoadAllTracksFile, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+pool_005389b9+strs_0052ec6c; model=0x52e1bc+0x535ccf+0x53c8c8+0x549d26+0x52ab04+0x52a12d+0x43ba31; gfields={0x007a93e0:ptr[0x100]:u8{=0,0,0,1,2}, 0x007a93dc:u32[1..0x40], 0x007a93d4:i32[-0x100..0x100], 0x007a93d8:i32[-0x100..0x100], 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00829704:u32{=0xfffffffe}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x008293fc:u8{=0,0xff}, 0x00824566:u8{=0,1,0x17}, 0x007ad894:u32[0..16], 0x0066a66c:u8, 0x007c2f28:u32[0..3]}")

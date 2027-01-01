#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kFile = 0x0082ff78;       // descriptor of "phonebook.pho"
static const uint32_t kPhonebook = 0x007ab1a4;  // g_abPhonebook_12x0x40
enum { kSize = 0x300, kTitle = 0x34, kBuffer = 0x38 };

// Tells the 3D menu scene; the registers are kept (pushal/popal).
static __declspec(noinline) void NotifyScene(gp4::Regs* r, uint32_t direction)
{
    gp4::Regs saved = *r;
    const uint32_t args[1] = {direction};
    gp4::call_regs_stdcall(0x00503530, saved, args);
    r->eflags = saved.eflags;
}

// Link menu: loads the phone book with the file dialog.
// FUNCTION: GP4 0x0053f2f1
void __cdecl Phonebook_LoadFromFile(gp4::Regs* r)
{
    NotifyScene(r, 0);
    r->eax = kSize;
    gp4::call_regs(0x00538a77, *r);  // ImmFixed_ReserveAtTop_OrShowError_CF
    if (r->eflags & gp4::flags::CF) {
        return;
    }
    r->esi = kFile;
    GP4_GLOBAL(uint32_t, kFile + kTitle) = 0x930;
    GP4_GLOBAL(uint32_t, kFile + kBuffer) = r->eax;
    gp4::call_regs(0x0052e1bc, *r);  // FileDlg_RunDialog_ESI
    if (!(r->eflags & gp4::flags::CF)) {
        gp4::call_regs(0x00535ccf, *r);  // File_ReadWithErrorBox_CF
        if (!(r->eflags & gp4::flags::CF)) {
            r->esi = GP4_GLOBAL(uint32_t, kFile + kBuffer);
            r->edi = kPhonebook;
            for (r->ecx = kSize; r->ecx != 0; --r->ecx) {
                GP4_GLOBAL(uint8_t, r->edi) = GP4_GLOBAL(uint8_t, r->esi);
                ++r->esi;
                ++r->edi;
            }
            r->esi = 0x0082ffd4;             // g_anPhonebookLoaded_MsgBoxDef
            gp4::call_regs(0x0053c8c8, *r);  // MsgBox_RunFromDef_ESI
        }
    }
    r->eax = kSize;
    gp4::call_regs(0x00538a24, *r);  // ImmFixed_ReleaseAtTop_EAXsize_CF
}
GP4_IMPL(0x0053f2f1, Phonebook_LoadFromFile, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+pool_005389b9; model=0x52e1bc+0x535ccf+0x53c8c8+0x549d26; gfields={0x00a562e9:u8{=0}, 0x0082fcc0:u32{=0,1,0xffffffff}, 0x0082fcc8:u32[0..7], 0x0082fccc:u32[0..7], 0x00835846*8/4:ptr[0x40]:u8{=0,0,0,0x11,0x20,0x41,0xff}, 0x0066a66c:u8, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,5,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00829704:u32{=0xfffffffe}, 0x00829298:u32{=0xffffffff,0,1}, 0x0082939c:u32{=0xffffffff,0,1}}")

#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kDescriptor = 0x0081e560;  // "maps\\resources\\gcalib.xxx"

// Loads the replay of the graphics calibration into the save buffer. Returns CF set on an error, else eax = 0.
// FUNCTION: GP4 0x005357d8
void __cdecl GCalib_LoadGcalibXxxToSaveBuf_CF(gp4::Regs* r)
{
    r->esi = kDescriptor;
    GP4_GLOBAL(uint32_t, 0x00826d11) = kDescriptor;                                                  // g_dwFileIO_CurrentDescPtr
    GP4_GLOBAL(uint32_t, kDescriptor + 0x38) = GP4_GLOBAL(uint32_t, 0x007a93e0);  // g_dwSaveBuf_BasePtr
    GP4_GLOBAL(uint32_t, kDescriptor + 0x44) = GP4_GLOBAL(uint32_t, 0x007a93d4);  // g_dwSaveBuf_GlobalBlockSize
    GP4_GLOBAL(uint32_t, kDescriptor + 0x48) = GP4_GLOBAL(uint32_t, 0x007a93d8);  // g_dwSaveBuf_MaxSize
    r->eax = (GP4_GLOBAL(uint32_t, kDescriptor + 0x48) & 0xffffff00u) | GP4_GLOBAL(uint8_t, kDescriptor + 0x55);
    gp4::call_regs(0x00536823, *r);  // FileDir_SetCwdForDirCode_AL
    gp4::call_regs(0x00535ccf, *r);  // File_ReadWithErrorBox_CF
    if (r->eflags & gp4::flags::CF) return;
    gp4::call_regs(0x0054851d, *r);  // Entry_CountActiveSlots
    r->eax = 0;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0));
}
GP4_IMPL(0x005357d8, GCalib_LoadGcalibXxxToSaveBuf_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x536823+0x535ccf+0x54851d; gfields={0x007a93e0:u32, 0x007a93d4:u32, 0x007a93d8:u32}")

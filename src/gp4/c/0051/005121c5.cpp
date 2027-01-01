#include <gp4/gp4.h>
#include <gp4/flags.h>

// Address of the packed copy of a global of save block A.
static __declspec(noinline) uint32_t AddressInSaveBuffer(uint32_t global)
{
    return global - 0x007ad890u + GP4_GLOBAL(uint32_t, 0x007a93e0);  // g_bSaveBlockA_Start_HeaderWord, g_dwSaveBuf_BasePtr
}

// Backs up the options (menu command 42, CF clear) when the save buffer holds a quick laps game, else restores them
// (menu command 43, CF set). Keeps every register.
// FUNCTION: GP4 0x005121c5
void __cdecl SaveBuf_IfQuicklapsSaveBackupOptionsElseRestore_CF(gp4::Regs* r)
{
    gp4::Regs saved = *r;
    saved.esi = AddressInSaveBuffer(0x007c2e75);  // quickLapsMode
    const uint8_t quickLaps = GP4_GLOBAL(uint8_t, saved.esi);
    saved.eflags = gp4::flags::merge(saved.eflags, gp4::flags::sub8(quickLaps, 0xffu));
    const uint32_t command = quickLaps == 0xff ? 0x42u : 0x43u;
    saved.eax = (saved.eax & 0xffff0000u) | command;
    gp4::call_regs(0x00531f9c, saved);  // DispatchCommand_ByOpcodeTable
    r->eflags = saved.eflags & ~gp4::flags::CF;
    if (quickLaps != 0xff) {
        r->eflags |= gp4::flags::CF;
    }
}
GP4_IMPL(0x005121c5, SaveBuf_IfQuicklapsSaveBackupOptionsElseRestore_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x532c61+0x532c9d; gfields={0x007a93e0:ptr[0x15600]:{0x155e5:u8{=0xff,0}}}")

#include <gp4/gp4.h>
#include <gp4/flags.h>

// pushal / popal wrapper: every general register is restored to its entry value
// before ret; only the flags survive (they are the last callee's).
//
// g_dwFileIO_CurrentDescPtr = "gconfig.txt"; FileDir_SetCwdForDirCode_AL gets al = the byte at
// "gconfig.txt" + 0x55 (a fixed image byte). GConfig_BuildFileText_ToEDI writes the config text
// at 0x822300 and leaves edi past its end; {0x822300, edi - 0x822300} is stored
// as the data block at 0x8272bb/0x8272bf for FileRecord_Save. File_DescFileExists_CF
// probes the old file: CF=0 means it exists, so "deleting old gconfig.txt" is
// logged and 0x5a4942 (the DeleteFileA thunk, one stack arg, ret 4) removes it;
// its eax return feeds FileRecord_Save. Then "Saving gconfig.txt" is logged and
// FileRecord_Save writes the block.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwFileIO_CurrentDescPtr.
// FUNCTION: GP4 0x0053118d
void __cdecl SaveGConfigTxt(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    GP4_GLOBAL(uint32_t, 0x00826d11) = 0x00827283u;            // g_dwFileIO_CurrentDescPtr = "gconfig.txt"
    c.eax = GP4_GLOBAL(uint32_t, 0x00826d11);
    c.eax = (c.eax & 0xffffff00u) | GP4_ARRAY(uint8_t, 0x00827283)[0x55];
    gp4::call_regs(0x00536823, c);                             // FileDir_SetCwdForDirCode_AL
    gp4::call_regs(0x005311fb, c);                             // GConfig_BuildFileText_ToEDI
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.edi, 0x00822300u));
    c.eax = c.edi - 0x00822300u;                               // block size
    GP4_GLOBAL(uint32_t, 0x008272bb) = 0x00822300u;            // block base
    GP4_GLOBAL(uint32_t, 0x008272bf) = c.eax;
    gp4::call_regs(0x0053657e, c);                             // does the old file exist?
    if (!(c.eflags & gp4::flags::CF)) {                        // jb skips the delete
        gp4::Regs s = c;
        s.esi = 0x00827479u;                                   // "deleting old gconfig.txt"
        gp4::call_regs(0x005373bf, s);                         // Log_Write
        c.eflags = s.eflags;                                   // popal keeps the callee's flags
        c.edx = GP4_GLOBAL(uint32_t, 0x00826d11);              // path pointer
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.edx, 0u));
        c.eax = static_cast<uint32_t>(gp4::stdcall_<0x005a4942, int>(c.edx));
        // the pops restore edx/ecx/ebx; eax is the callee's return
    }
    {
        gp4::Regs s = c;
        s.esi = 0x00827494u;                                   // "Saving gconfig.txt"
        gp4::call_regs(0x005373bf, s);                         // Log_Write
        c.eflags = s.eflags;
    }
    gp4::call_regs(0x00536096, c);                             // FileRecord_Save
    r->eflags = c.eflags;                                      // popal: regs = entry, flags = callee's
}
GP4_IMPL(0x0053118d, SaveGConfigTxt, "regs() -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=items_0054d7c0+pool_005389b9+drv_005117d3+strs_0052ec6c+msg_0052eb52; gfields={0x007a97a4:u32{=0,1,2,3}, 0x00838786*8/4:ptr[0x40]:u8{=0,1,2,3,5,6,7,8,9,0xa,0xb,0xc,0xd,0xe,0xf,0x10,0x11,0x12,0x13,0x14,0x20,0x41,0x7f,0x80,0xff}, 0x00827165*4/0x3c:u8{=0,1,2,3}, 0x00827166*4/0x3c:u8, 0x00827164*4/0x3c:u8, 0x00827167*4/0x3c:u8, 0x00827188*4/0x3c:u32, 0x0082718c*4/0x3c:u32, 0x00827190*4/0x3c:u32, 0x00827194*4/0x3c:u32, 0x00827198*4/0x3c:u32, 0x0082719c*4/0x3c:u32, 0x00826d11:ptr[0x80]:{0*0x14/1:u8{0x41,0x42,0x43}, 0x34:u32[0..0x3ff], 0x38:ptr[0x100]:u8{=0,0,0,1,2}, 0x3c:u32[1..0x40], 0x44:i32[-0x100..0x100], 0x48:i32[-0x100..0x100], 0x50:u8[0..0x24], 0x53:u8{=0xff,0,1}, 0x54:u8{=0xff,0,1}, 0x55:u8{0,1,2,3,4,5,6,7,8,0xff}, 0x56:u8{=0xff,0,1}}, 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00829704:u32{=0xfffffffe}}")

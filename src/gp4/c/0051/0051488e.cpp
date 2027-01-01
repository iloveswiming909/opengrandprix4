#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kText = 0x00891ce0;
static const uint32_t kBlocks = 0x00891bd0;  // g_apLang3d_TextBlockPtrs
enum { kBlockCount = 0x44, kEnd = 0xff };

static __declspec(noinline) void SkipLine(gp4::Regs* r) { gp4::call_regs(0x005146f2, *r); }  // Lang3d_SkipToNextLine_ESI
static __declspec(noinline) uint8_t ReadChar(gp4::Regs* r)
{
    gp4::call_regs(0x005146e8, *r);  // Lang3d_ReadCharSkipBlanks_ESI
    return static_cast<uint8_t>(r->eax);
}

static __forceinline uint8_t NextByte(gp4::Regs* r)
{
    const uint8_t c = GP4_GLOBAL(uint8_t, r->esi);
    r->esi += 1;
    r->eax = (r->eax & 0xffffff00u) | c;
    return c;
}

// Skips empty lines and comments before the name of a block.
static void FindBlock(gp4::Regs* r)
{
    for (;;) {
        const uint8_t c = ReadChar(r);
        if (c != ';') {
            if (c != '\r') break;
            if (NextByte(r) == '\n') continue;
        }
        SkipLine(r);
    }
    r->esi -= 1;
}

// The lines behind the data of a block: tables of the displays, comments and empty lines.
static void ReadExtraLines(gp4::Regs* r)
{
    for (;;) {
        gp4::call_regs(0x00514705, *r);  // Lang3d_CheckDbKeyword_ESI_CF
        if (r->eflags & gp4::flags::CF) {
            const uint8_t c = NextByte(r);
            if (c != '\r' && c != ';') break;
            SkipLine(r);
        } else {
            ReadChar(r);
            r->esi -= 1;
            gp4::call_regs(0x00514877, *r);  // Lang3d_ParseLcdpOrHlightLine
        }
    }
    r->esi -= 1;
}

// Turns the language file of the 3D texts into its data, in place: 68 blocks that end with 0xff.
// FUNCTION: GP4 0x0051488e
void __cdecl Lang3d_ParseBuffer(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    regs.esi = kText;
    regs.edi = kText;
    regs.ebx = 0x00891724;  // g_szLang3d_BlockNameList
    for (regs.ecx = 0; regs.ecx != kBlockCount; regs.ecx += 1) {
        FindBlock(&regs);
        gp4::call_regs(0x005146f8, regs);  // Lang3d_SkipBlockName_ESI_EBX
        uint32_t& start = GP4_ARRAY(uint32_t, kBlocks)[regs.ecx];
        start = regs.edi;
        do {
            gp4::call_regs(0x005147aa, regs);  // Lang3d_ParseDbLineItems_ESI_EDI
        } while (regs.edi == start || GP4_GLOBAL(uint8_t, regs.edi - 1) != kEnd);
        ReadExtraLines(&regs);
        GP4_GLOBAL(uint8_t, regs.edi) = kEnd;
        regs.edi += 1;
    }
    const uint32_t tyres = GP4_GLOBAL(uint32_t, 0x00894126);  // g_abLcdHl_TyreTypeRow_TblA
    GP4_GLOBAL(uint32_t, 0x00894164) = tyres;
    GP4_GLOBAL(uint32_t, 0x008941a2) = tyres;
    GP4_GLOBAL(uint32_t, 0x008941d8) = tyres;
    GP4_GLOBAL(uint32_t, 0x0089420a) = tyres;
    // g_bStartup_InitInProgress, g_bF1gstateSavLoaded
    if (GP4_GLOBAL(uint8_t, 0x007a8e0e) != 0 && GP4_GLOBAL(uint8_t, 0x007a97a3) == 0)
        gp4::call_regs(0x0051493c, regs);  // LangPrefs_ApplyDefaultDriverAndTrack
    r->eflags = regs.eflags;
}
GP4_IMPL(0x0051488e, Lang3d_ParseBuffer, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x51493c; gfields={0x00891ce0:u32{=0x6e20783b,0x20202020,0x20200a0d,0x203b200d}, 0x00891ce4:u32{=0xa0d2020}, 0x00891ce8:u32{=0x20202020}, 0x00891cec:u32{=0x20202020}, 0x00891cf0*9/16:u32{=0x643a6261,0x643a6209,0x643a0978}, 0x00891cf4*9/16:u32{=0x32312062,0x312d2062,0x372b2062}, 0x00891cf8*9/16:u32{=0x3535322c}, 0x00891cfc*9/16:u32{=0xa0d2020,0xa0d0a0d,0xa3b0a0d,0xa0d3b20}, 0x00891d80:u32{=0x6c206264}, 0x00891d84:u32{=0x5f706463}, 0x00891d88:u32{=0x5f524143}, 0x00891d8c:u32{=0x424d554e}, 0x00891d90:u32{=0x312c5245}, 0x00891d94:u32{=0x332c322c}, 0x00891d98:u32{=0x352c342c}, 0x00891d9c:u32{=0x20362d2c}, 0x00891da0:u32{=0xa0d2020}, 0x00891da4:u32{=0x68206264}, 0x00891da8:u32{=0x6867696c}, 0x00891dac:u32{=0x59545f74}, 0x00891db0:u32{=0x312c4552}, 0x00891db4:u32{=0x332c322c}, 0x00891db8:u32{=0xa0d342c}, 0x00891dbc:u32{=0xa3b0a0d}, 0x00891dc0*80/16:u32{=0x643a6261,0x643a6209,0x643a0978}, 0x00891dc4*80/16:u32{=0x32312062,0x312d2062,0x372b2062}, 0x00891dc8*80/16:u32{=0x3535322c}, 0x00891dcc*80/16:u32{=0xa0d2020,0xa0d0a0d,0xa3b0a0d,0xa0d3b20}, 0x007a8e0e:u8{=0,0xff}, 0x007a97a3:u8{=0,0xff}}")

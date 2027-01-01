#include <gp4/gp4.h>
#include <gp4/flags.h>

static __declspec(noinline) void AppendText(gp4::Regs* r, uint32_t text)
{
    r->esi = text;
    gp4::call_regs(0x0054d798, *r);  // Text_AppendTextById_ESI_EDI
}

static __declspec(noinline) void AppendNumber(gp4::Regs* r)
{
    r->edx = 0;                      // no decimals
    gp4::call_regs(0x0054db64, *r);  // NumText_FormatIntWithDecimals_EAX_EDI_EDX
}

static __declspec(noinline) void AppendColon(gp4::Regs* r)
{
    GP4_GLOBAL(uint8_t, r->edi) = ':';
    ++r->edi;
}

// Two digits, padded with 0.
static __declspec(noinline) void AppendTwoDigits(gp4::Regs* r, uint32_t value)
{
    r->eax = value;
    r->ebx = (r->ebx & 0xffff0000u) | 0x4030u;
    r->ecx = (r->ecx & 0xffffff00u) | 2u;
    AppendNumber(r);
}

// Menu command 7D: a message with a time in seconds as h:mm:ss. The registers are kept (pushal/popal).
// FUNCTION: GP4 0x00537750
void __cdecl Menu_Op7D_ShowMsgBoxWithTimeHMS(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    regs.eax = 0x316;
    gp4::call_regs(0x00527f80, regs);  // MenuBg_RemovedLoadBitmapStub_EAX
    regs.edi = 0x00823100;             // g_szMenuDraw_NumberTextBuf
    AppendText(&regs, 0xb77);
    const uint32_t seconds = GP4_GLOBAL(uint16_t, 0x007c2e7c);
    regs.eax = seconds / 3600u;
    regs.ebx = 3600u & 0xffff00ffu;
    AppendNumber(&regs);
    AppendColon(&regs);
    const uint32_t rest = seconds % 3600u;
    regs.ebx = 60;
    AppendTwoDigits(&regs, rest / 60u);
    AppendColon(&regs);
    AppendTwoDigits(&regs, rest % 60u);
    AppendText(&regs, 0xb78);
    regs.esi = 0x00829bd4;
    gp4::call_regs(0x0053c8c8, regs);  // MsgBox_RunFromDef_ESI
    r->eflags = regs.eflags;
}
GP4_IMPL(0x00537750, Menu_Op7D_ShowMsgBoxWithTimeHMS, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+script_0054d798; model=0x53c8c8; gfields={0x007c2e7c:u16}")

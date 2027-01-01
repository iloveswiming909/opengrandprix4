#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kPhase = 0x007aafde;  // g_bNetLink_BarrierPhase
enum { kCmdReached = 0xd, kCmdPassed = 0xe };

static __declspec(noinline) bool IsConnected()
{
    return GP4_GLOBAL(uint8_t, 0x007aafd3) == 0xff;  // g_bNetLink_IsConnected
}

// Sends a command until the partner's packets have set the phase. Returns false when the link is lost.
static __declspec(noinline) bool ExchangeUntil(gp4::Regs* r, uint32_t command, uint32_t phase)
{
    do {
        if (!IsConnected()) {
            return false;
        }
        r->eax = (r->eax & 0xffffff00u) | command;
        gp4::call_regs(0x0054ac8b, *r);  // NetLink_SendCommand_AL
        gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
    } while (GP4_GLOBAL(uint8_t, kPhase) != phase);
    return true;
}

// Waits until both linked machines have reached this point. Returns CF set when there is no link.
// FUNCTION: GP4 0x0054aff0
void __cdecl NetLink_SyncBarrier_Cmd0D0E_CF(gp4::Regs* r)
{
    if (IsConnected() && GP4_GLOBAL(uint8_t, 0x007aafda) == 0      // g_bNetLink_BusySectionDepth
        && GP4_GLOBAL(uint8_t, 0x007aafe0) != 0xff) {              // g_bNetLink_LocalDialogActive
        GP4_GLOBAL(uint8_t, kPhase) = 0;
        if (ExchangeUntil(r, kCmdReached, 1)) {
            ExchangeUntil(r, kCmdPassed, 2);
        }
    }
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, 0x007aafd3), 0xffu));
}
GP4_IMPL(0x0054aff0, NetLink_SyncBarrier_Cmd0D0E_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55+state_0054b978+mode_007aafd3; model=0x54a2c3; gfields={0x007aafd3:u8{=0xff,0xff,0xff,0}, 0x007aafda:u8{=0,0,0,1}, 0x007aafe0:u8{=0,0,0,0xff}}")

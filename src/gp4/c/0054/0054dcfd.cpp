#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kFinished = 0x00838c28;  // g_bXInput_FinishedFlag
enum { kTextColour = 0x7fff, kAnyEvent = 7 };

// Runs the text box until the input is finished, with the partner's events when there is a link.
// FUNCTION: GP4 0x0054dcfd
void __cdecl XInput_EditLoopUntilFinished(gp4::Regs* r)
{
    r->eax = kTextColour;
    gp4::call_regs(0x0054cc96, *r);  // MenuText_SetColour15_EAX
    uint8_t finished;
    do {
        bool event;
        if (GP4_GLOBAL(uint8_t, 0x007aafd3) == 0xff) {  // g_bNetLink_IsConnected
            gp4::call_regs(0x0054a894, *r);  // NetLink_MenuFrame_SendInputOrIdle_CF
            gp4::call_regs(0x0054a2c3, *r);  // NetLink_WaitReceiveAndDispatchPacket
            event = (GP4_GLOBAL(uint8_t, 0x0082fd6a) & kAnyEvent) != 0;  // g_bMenuInput_FrameEventBits
        } else {
            gp4::call_regs(0x0053c394, *r);  // MenuInput_PollDevicesToEvent_CF
            event = !(r->eflags & gp4::flags::CF);
        }
        if (event)
            gp4::call_regs(0x0054dd69, *r);  // XInput_ProcessInputEvent
        gp4::call_regs(0x0054e061, *r);  // XInput_RedrawBoxAndWaitFrame
        finished = GP4_GLOBAL(uint8_t, kFinished);
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(finished, 0xff));
    } while (finished != 0xff);
}
GP4_IMPL(0x0054dcfd, XInput_EditLoopUntilFinished, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x54cc96+0x53c394+0x54dd69+0x54e061+0x54a894+0x54a2c3; gfields={0x007aafd3:u8{=0,0xff}, 0x0082fd6a:u8{=0,1}, 0x00838c28:u8{=0}}")

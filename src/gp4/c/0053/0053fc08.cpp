#include <gp4/gp4.h>

// First timed-out player: build "<name> is not responding ..." and ask via the
// message box. Waiting refreshes his last-heard time stamp; disconnecting frees
// his cars, clears his slot, allows joining again and redraws the menu
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0053fc08
void __cdecl Net_Host_HandleUnresponsivePlayer(gp4::Regs* r) {
    gp4::call_regs(0x0053fd63, *r); // Net_CountTimedOutPlayers_RetEAX
    if (r->eax == 0) {
        return;
    }
    if (r->eax != 1) {
        r->ebx = r->eax;
        gp4::call_regs(0x005419ea, *r); // Net_CountPlayers_RetEAX
    }
    gp4::call_regs(0x0053fdcc, *r); // Net_FindFirstTimedOutPlayerSlot_RetEAX
    if (r->eax == 0) {
        return;
    }
    GP4_GLOBAL(uint32_t, 0x008305b0) = *reinterpret_cast<uint32_t*>(r->eax);
    r->edi = 0x00823200;
    r->esi = 0x865;
    gp4::call_regs(0x0054d798, *r); // Text_AppendTextById_ESI_EDI
    r->eax = GP4_GLOBAL(uint32_t, 0x008305b0);
    gp4::call_regs(0x00541d06, *r); // Net_FindPlayerSlotById_EAX_RetPtr
    if (r->eax != 0) {
        r->esi = r->eax + 4;
        gp4::call_regs(0x0054d7c0, *r); // Text_AppendStringWithCtrlCodes_ESI_EDI
    }
    r->esi = 0x866;
    gp4::call_regs(0x0054d798, *r); // Text_AppendTextById_ESI_EDI
    r->esi = 0x0083065c;
    gp4::call_regs(0x0053c8c8, *r); // MsgBox_RunFromDef_ESI (modelled)
    if (r->eax == 0) {
        // Wait: refresh the player's last-heard time stamp.
        r->eax = GP4_GLOBAL(uint32_t, 0x008305b0);
        gp4::call_regs(0x00541d8d, *r); // Net_FindPlayerSlotIndexById_EAX
        if (static_cast<int32_t>(r->eax) != -1) {
            r->edi = 0x0083002b + (r->eax << 3);
            gp4::call_regs(0x0054e733, *r); // Timer_QPC_ReadCounter_RetEDX_EAX
            *reinterpret_cast<uint32_t*>(r->edi) = r->eax;
            *reinterpret_cast<uint32_t*>(r->edi + 4) = r->edx;
        }
        return;
    }
    // Disconnect (results 1 and above are forced to this case).
    r->eax = GP4_GLOBAL(uint32_t, 0x008305b0);
    gp4::call_regs(0x00541a70, *r); // Net_ReleaseCarsOfPlayer_EAXid
    r->eax = GP4_GLOBAL(uint32_t, 0x008305b0);
    gp4::call_regs(0x00541a3a, *r); // Net_RemovePlayer_EAXid
    gp4::call_regs(0x00541c1f, *r); // Net_Host_UpdateJoinAllowed
    GP4_GLOBAL(uint8_t, 0x0081e4fb) = 0xff;
    GP4_GLOBAL(uint8_t, 0x0081e4fe) = 0xff;
}
GP4_IMPL(0x0053fc08, Net_Host_HandleUnresponsivePlayer, "regs() -> (); globals=layout=texttable_00835846+stamps_0053fd63; model=0x53c8c8")

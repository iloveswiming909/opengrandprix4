#include <gp4/gp4.h>

#define g_nNetPacketLen GP4_GLOBAL(uint32_t, 0x007a97ac)
#define g_abNetPacketBuf GP4_ARRAY(uint8_t, 0x007a97b0)
#define g_dwNet_PacketType GP4_GLOBAL(uint32_t, 0x007a97b0)
#define DAT_007a97b4 GP4_GLOBAL(uint32_t, 0x007a97b4)
#define g_dwNet_SessionKind_0Link_1Network GP4_GLOBAL(uint32_t, 0x007ab4b8)
#define DAT_00ae6b60 GP4_ARRAY(uint8_t, 0x00ae6b60)
#define g_dwNet_RecvFromPlayerId GP4_GLOBAL(uint32_t, 0x00ae6ca4)
#define DAT_00b1b870 GP4_ARRAY(uint8_t, 0x00b1b870)
#define DAT_00b1b874 GP4_GLOBAL(uint32_t, 0x00b1b874)
#define g_pNetLink_Session GP4_GLOBAL(uint32_t, 0x00b1bb4c)
#define DAT_00b1bb60 GP4_GLOBAL(int32_t, 0x00b1bb60)

// Receives one message through the DirectPlay object (slot +0x64, Receive) into the packet buffer.
// Returns 1 for a player message. System messages return 0: host migration (0x101) is handled, and a
// type 3 message with second dword 1 outside a link session sets flag 0x20 and calls slot +0x7c.
// Callers can read ecx and edx as well as eax, so both are carried through the calls as in the original.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00507360
void __cdecl DPlay_ReceiveMessage_RetEAX(gp4::Regs* r) {
    const uint32_t session = g_pNetLink_Session;
    g_nNetPacketLen = 0x1000;
    if (session == 0) {
        r->eax = 0;
        return;
    }
    const uint32_t* vtable = *reinterpret_cast<const uint32_t* const*>(session);
    const uint32_t receiveArgs[6] = {session, reinterpret_cast<uint32_t>(&g_dwNet_RecvFromPlayerId),
                                     reinterpret_cast<uint32_t>(DAT_00ae6b60), 1,
                                     reinterpret_cast<uint32_t>(g_abNetPacketBuf),
                                     reinterpret_cast<uint32_t>(&g_nNetPacketLen)};
    r->eax = session;
    r->ecx = reinterpret_cast<uint32_t>(vtable);
    gp4::call_regs_stdcall(vtable[0x64 / 4], *r, receiveArgs);
    if (r->eax != 0) {
        r->eax = 0;
        return;
    }
    if (g_dwNet_RecvFromPlayerId != 0) {
        DAT_00b1bb60++;
        r->eax = 1;
        return;
    }
    if (g_dwNet_PacketType == 0x101) {
        gp4::Regs c = *r;
        c.eax = 0;
        c.esi = 0;
        gp4::call_regs(0x005416c2, c);
        r->ecx = c.ecx;
        r->edx = c.edx;
    } else if (g_dwNet_PacketType == 3 && DAT_007a97b4 == 1 && g_dwNet_SessionKind_0Link_1Network == 0) {
        r->edx = DAT_00b1b874 | 0x20u;
        const uint32_t current = g_pNetLink_Session;
        DAT_00b1b874 = r->edx;
        if (current != 0) {
            vtable = *reinterpret_cast<const uint32_t* const*>(current);
            const uint32_t args[3] = {current, reinterpret_cast<uint32_t>(DAT_00b1b870), 0};
            r->eax = current;
            r->edx = reinterpret_cast<uint32_t>(vtable);
            gp4::call_regs_stdcall(vtable[0x7c / 4], *r, args);
        }
    }
    r->eax = 0;
}
// DirectPlay is not modelled: original routines of the same stack arity stand in for the two methods.
// Receive is 0x005a9370 (records its six arguments, returns 0) or 0x005cc820 (returns a device result, which
// can fail); slot +0x7c is 0x004e1830 (records its arguments in the object).
GP4_IMPL(0x00507360, DPlay_ReceiveMessage_RetEAX, "regs(ecx:u32, edx:u32) -> (eax, ecx, edx); globals=layout=d3ddev_00b2e808; gfields={0x009ed5b8:i32[100..2000], 0x009ed5bc:i32[100..2000], 0x00b1bb4c:nptr[0x58]:{0:ptr[0x160]:{0x64:u32{=0x005a9370,0x005cc820}, 0x7c:u32{=0x004e1830}}, 0x1c:nptr[0x10]:bytes, 0x30:f32, 0x34:f32},0x007a97b0:u32{=0,3,0x101}, 0x007a97b4:u32{=0,1}, 0x007ab4b8:u32{=0,1}, 0x00ae6ca4:u32{=0,1,5}, 0x00b1b874:u32, 0x00b1bb60:u32}")

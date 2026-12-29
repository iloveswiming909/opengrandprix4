#include <gp4/gp4.h>

#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_pNetLink_Service GP4_GLOBAL(uint32_t, 0x00b1bb48)
#define g_pNetLink_Session GP4_GLOBAL(uint32_t, 0x00b1bb4c)
#define g_pNetLink_Data GP4_GLOBAL(uint32_t, 0x00b1bb58)

// Calls the interface method at vtable byte offset `slot`, whose only argument is the interface itself.
static void CallMethod(gp4::Regs* r, uint32_t object, uint32_t slot) {
    const uint32_t* const vtable = *reinterpret_cast<const uint32_t* const*>(object);
    const uint32_t args[1] = {object};
    gp4::call_regs_stdcall(vtable[slot / 4], *r, args);
}

// Closes the network link session: clears the connected flag, closes the session interface (slot +0x10),
// frees the data block and releases the two interfaces (slot +8).
// Callers can read ecx and edx after the call, so both are carried through the calls as in the original.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005072f0
void __cdecl DPlay_CloseLinkSession(gp4::Regs* r) {
    uint32_t session = g_pNetLink_Session;
    g_bNetLink_IsConnected = 0;
    if (session != 0) {
        r->ecx = *reinterpret_cast<const uint32_t*>(session);
        CallMethod(r, session, 0x10);
        session = g_pNetLink_Session;
    }
    r->ecx = g_pNetLink_Data;
    if (r->ecx != 0) {
        const uint32_t args[1] = {r->ecx};
        gp4::call_regs_stdcall(GP4_IAT(uint32_t, 0x005f0244), *r, args);  // GlobalFree
        session = g_pNetLink_Session;
        g_pNetLink_Data = 0;
    }
    const uint32_t service = g_pNetLink_Service;
    r->ecx = service;
    if (service != 0) {
        r->edx = *reinterpret_cast<const uint32_t*>(service);
        CallMethod(r, service, 8);
        session = g_pNetLink_Session;
        g_pNetLink_Service = 0;
    }
    if (session != 0) {
        r->ecx = *reinterpret_cast<const uint32_t*>(session);
        CallMethod(r, session, 8);
        g_pNetLink_Session = 0;
    }
}
GP4_IMPL(0x005072f0, DPlay_CloseLinkSession, "regs(edx:u32) -> (ecx, edx); globals=fuzz:i32; gfields={0x00b1bb48:nptr[4]:{0:ptr[0x14]:{8:u32{=0x005a8270}}}, 0x00b1bb4c:nptr[4]:{0:ptr[0x14]:{8:u32{=0x005a82b0}, 0x10:u32{=0x0046b3c0}}}, 0x00b1bb58:nptr[0x10]:bytes}")

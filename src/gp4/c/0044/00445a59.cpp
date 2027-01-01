#include <gp4/gp4.h>

#define g_bNetRx_SenderOrderIdx GP4_GLOBAL(uint8_t, 0x0062f8e9)
#define g_bNetRx_SenderExitBits GP4_GLOBAL(uint8_t, 0x0062f8fd)
#define g_bNetRx_HeaderByte3 GP4_GLOBAL(uint8_t, 0x0062f8e8)
#define g_bNet_MsgType GP4_GLOBAL(uint8_t, 0x0062f8eb)
#define g_bNetRx_SenderNodeId GP4_GLOBAL(uint8_t, 0x0062f8ea)
#define g_bNet_PacketFlags GP4_GLOBAL(uint8_t, 0x0062f8ed)
#define g_bNet_BackToMenuRequest GP4_GLOBAL(uint8_t, 0x007a8dfd)
#define g_bNet_IsMaster GP4_GLOBAL(uint8_t, 0x007a8df8)
#define g_bNet_AllBackToSessionMenu GP4_GLOBAL(uint8_t, 0x007a8dfc)
#define g_bNet_EndRaceForAll GP4_GLOBAL(uint8_t, 0x007a8dff)
#define g_bNetRx_SenderChecksum_NoReader GP4_GLOBAL(uint8_t, 0x0062f8fc)
#define g_dwNet_PacketContentMask GP4_GLOBAL(uint32_t, 0x0062f8f4)
#define g_dwNet_LeavingPeersMask_Rx GP4_GLOBAL(uint32_t, 0x0062f8dc)
#define g_bRand_StateUnusedByte GP4_GLOBAL(uint32_t, 0x0066d8be)
#define DAT_0066d8c2 GP4_GLOBAL(uint32_t, 0x0066d8c2)
#define g_nNetRx_SenderGameTime GP4_GLOBAL(uint32_t, 0x0062f92c)
#define raceClock GP4_GLOBAL(int32_t, 0x0066d814)
#define g_nNetRx_GameTimeDiff_NoReader GP4_GLOBAL(int32_t, 0x0062f938)
#define g_nNetStat_RxTimeDiffers GP4_GLOBAL(int32_t, 0x0062f94c)
#define g_nNetStat_PacketsReceived GP4_GLOBAL(int32_t, 0x0062f940)
#define g_bNet_RecvResult GP4_GLOBAL(uint8_t, 0x007ab024)
#define g_nNetPacketLen GP4_GLOBAL(uint32_t, 0x007a97ac)

static __declspec(noinline) uint32_t UnpackCarRecordAt(gp4::Regs* r, uint32_t recordAddr, uint32_t* nextAddr) {
    gp4::Regs call = *r;
    call.esi = recordAddr;
    call.st_in = 0;
    call.st_out = 0;
    gp4::call_regs(0x0044580c, call);
    *nextAddr = call.esi;
    return call.eflags & 1u;
}

// Receives one packet (0x0051ef67). With no packet (result byte 0 or not 1, or zero length) CF is
// clear. Otherwise the header bytes 0..3 are latched; a set bit 7 of byte 3 is a short packet
// (message type 0). A normal packet latches node id, message type and packet flags (bits 8/128
// raise the back-to-menu requests, bit 4 ends the race for all), the checksum byte and the
// content mask dword, then the optional leaving-peers dword, the optional two random-state
// dwords and the optional sender game time (counting a differing time). Content bits 4 and 8
// unpack one car record each from the stream (0x0044580c, esi = stream cursor); a rejected
// record sets message type 4. A received packet is counted and CF is set. pushal/popal around
// the whole body restore every register, so eax/ecx/edx keep their entry values; only CF is
// an output (clear = none received, set = one packet parsed).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00445a59
void __cdecl NetSync_ReceiveAndParsePacket_CF(gp4::Regs* r) {
    gp4::Regs call = *r;
    call.st_in = 0;
    call.st_out = 0;
    gp4::call_regs(0x0051ef67, call);

    if (g_bNet_RecvResult == 0u || g_bNet_RecvResult != 1u || g_nNetPacketLen == 0u) {
        r->eflags &= ~1u;
        return;
    }

    uint8_t* packetBuf = GP4_ARRAY(uint8_t, 0x007a97b0);
    uint32_t pos = 0;
    g_bNetRx_SenderOrderIdx = packetBuf[pos++];
    g_bNetRx_SenderExitBits = packetBuf[pos++];
    const uint8_t headerByte3 = packetBuf[3];
    g_bNetRx_HeaderByte3 = headerByte3;

    if ((headerByte3 & 0x80u) != 0u) {
        g_bNet_MsgType = 0u;
    } else {
        pos = 4;
        g_bNetRx_SenderNodeId = packetBuf[pos++];
        g_bNet_MsgType = packetBuf[pos++];
        const uint8_t packetFlags = packetBuf[pos++];
        g_bNet_PacketFlags = packetFlags;
        if ((packetFlags & 8u) != 0u) {
            if (g_bNet_IsMaster == 0xffu) {
                g_bNet_BackToMenuRequest = 0xffu;
            }
            if ((packetFlags & 0x80u) != 0u) {
                g_bNet_AllBackToSessionMenu = 0xffu;
            }
        }
        if ((packetFlags & 4u) != 0u) {
            g_bNet_EndRaceForAll = 0xffu;
        }
        g_bNetRx_SenderChecksum_NoReader = packetBuf[pos++];
        const uint32_t contentMask = *reinterpret_cast<uint32_t*>(packetBuf + pos);
        pos += 4;
        g_dwNet_PacketContentMask = contentMask;
        if ((contentMask & 0x20u) != 0u) {
            g_dwNet_LeavingPeersMask_Rx = *reinterpret_cast<uint32_t*>(packetBuf + pos);
            pos += 4;
        }
        if ((contentMask & 1u) != 0u) {
            g_bRand_StateUnusedByte = *reinterpret_cast<uint32_t*>(packetBuf + pos);
            pos += 4;
            DAT_0066d8c2 = *reinterpret_cast<uint32_t*>(packetBuf + pos);
            pos += 4;
        }
        if ((contentMask & 2u) != 0u) {
            const uint32_t senderTime = *reinterpret_cast<uint32_t*>(packetBuf + pos);
            pos += 4;
            g_nNetRx_SenderGameTime = senderTime;
            const int32_t timeDiff = static_cast<int32_t>(senderTime - static_cast<uint32_t>(raceClock));
            g_nNetRx_GameTimeDiff_NoReader = timeDiff;
            if (timeDiff != 0) {
                g_nNetStat_RxTimeDiffers = g_nNetStat_RxTimeDiffers + 1;
            }
        }
        bool rejected = false;
        if ((contentMask & 4u) != 0u) {
            uint32_t nextAddr = 0;
            const uint32_t carry = UnpackCarRecordAt(r, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(packetBuf + pos)), &nextAddr);
            if (carry != 0u) {
                rejected = true;
            } else {
                pos = nextAddr - static_cast<uint32_t>(reinterpret_cast<uintptr_t>(packetBuf));
                if ((g_dwNet_PacketContentMask & 8u) != 0u) {
                    const uint32_t carry2 = UnpackCarRecordAt(r, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(packetBuf + pos)), &nextAddr);
                    if (carry2 != 0u) {
                        rejected = true;
                    }
                }
            }
        } else if ((contentMask & 8u) != 0u) {
            uint32_t nextAddr = 0;
            const uint32_t carry = UnpackCarRecordAt(r, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(packetBuf + pos)), &nextAddr);
            if (carry != 0u) {
                rejected = true;
            }
        }
        if (rejected) {
            g_bNet_MsgType = 4u;
        }
    }

    g_nNetStat_PacketsReceived = g_nNetStat_PacketsReceived + 1;
    r->eflags |= 1u;
}
GP4_IMPL(0x00445a59, NetSync_ReceiveAndParsePacket_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x51ef67+0x44580c; gfields={0x007a8df8:u8{=0,0xff}, 0x0066d814:u32{=5,77,0}}")

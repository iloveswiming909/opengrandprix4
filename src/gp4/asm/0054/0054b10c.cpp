#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_nNetPacketLen GP4_GLOBAL(uint32_t, 0x007a97ac)
#define g_bNetLink_IsConnected GP4_GLOBAL(uint8_t, 0x007aafd3)
#define g_bNetLink_LocalMachineRole GP4_GLOBAL(uint8_t, 0x007aafdb)
#define g_bNetLink_ThisMachineHasControl GP4_GLOBAL(uint8_t, 0x007ab1a0)
#define g_bNetLink_XferCmd GP4_GLOBAL(uint8_t, 0x0082456c)
#define g_dwNetLink_XferSrcPtr GP4_GLOBAL(uint32_t, 0x00824594)
#define g_dwNetLink_XferBytesLeft GP4_GLOBAL(uint32_t, 0x00824598)
#define g_dwTransferProgressDone GP4_GLOBAL(uint32_t, 0x00828e7c)
#define g_bNetLink_XferSavedControl GP4_GLOBAL(uint8_t, 0x0082fd6f)

// Sends a block over the link (eax low byte: role of the sending PC, ebx: data, ecx: length, edx low byte:
// command 1Ah..1Dh selecting the base address the packet offsets refer to). Swaps control first if the sender
// does not have it, sends pieces of up to F7h bytes, runs the barrier and swaps back. Returns the flags of a
// final `cmp byte [0x7aafd3], 0xff`.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054b10c
void __cdecl NetLink_TransferBlock_ALdir_EBX_ECX_CF(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    g_dwNetLink_XferSrcPtr = c.ebx;
    g_dwNetLink_XferBytesLeft = c.ecx;
    g_bNetLink_XferCmd = static_cast<uint8_t>(c.edx);
    const uint8_t control = g_bNetLink_ThisMachineHasControl;
    c.edx = (c.edx & 0xffffff00u) | control;
    g_bNetLink_XferSavedControl = control;

    bool swap;
    if (static_cast<uint8_t>(c.eax) == g_bNetLink_LocalMachineRole) {
        swap = g_bNetLink_ThisMachineHasControl != 0xff;
    } else {
        swap = g_bNetLink_ThisMachineHasControl == 0xff;
    }
    bool failed = false;
    if (swap) {
        gp4::call_regs(0x0054ae68, c);
        failed = (c.eflags & 1u) != 0;
    }
    if (!failed) {
        if (g_bNetLink_ThisMachineHasControl == 0xff && g_dwNetLink_XferBytesLeft != 0) {
            do {
                gp4::call_regs(0x0054a848, c);
                if ((c.eflags & 1u) != 0) {
                    failed = true;
                    break;
                }
                uint8_t* dst = GP4_ARRAY(uint8_t, 0x007a97b2);
                const uint32_t src = g_dwNetLink_XferSrcPtr;
                const uint32_t* base = GP4_ARRAY(uint32_t, 0x00824570) + (static_cast<uint32_t>(g_bNetLink_XferCmd) - 0x1a);
                *reinterpret_cast<uint32_t*>(dst) = src - *base;
                dst += 4;
                g_dwNetLink_XferSrcPtr += 0xf7;
                uint32_t n = g_dwNetLink_XferBytesLeft;
                if (n >= 0xf7) {
                    n = 0xf7;
                }
                g_dwTransferProgressDone += n;
                g_dwNetLink_XferBytesLeft -= n;
                g_nNetPacketLen = n + 9;
                const uint8_t* from = reinterpret_cast<const uint8_t*>(src);
                for (uint32_t i = 0; i < n; ++i) {
                    dst[i] = from[i];
                }
                c.eax = ((n + 9) & 0xffffff00u) | g_bNetLink_XferCmd;
                GP4_GLOBAL(uint8_t, 0x007a97b1) = static_cast<uint8_t>(c.eax);
                c.ebx = 0x00828e7c;
                c.ecx = 0;
                c.esi = src + n;
                c.edi = reinterpret_cast<uint32_t>(dst) + n;
                gp4::call_regs(0x0054b8fe, c);
                gp4::call_regs(0x0054a2c3, c);
                gp4::call_regs(0x0054fdde, c);
            } while (g_dwNetLink_XferBytesLeft != 0);
        }
        if (!failed) {
            gp4::call_regs(0x0054aff0, c);
            const uint8_t now = g_bNetLink_ThisMachineHasControl;
            c.edx = (c.edx & 0xffffff00u) | now;
            if (now != g_bNetLink_XferSavedControl) {
                gp4::call_regs(0x0054ae68, c);
            }
        }
    }
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(g_bNetLink_IsConnected, 0xffu));
    *r = c;
}
GP4_IMPL(0x0054b10c, NetLink_TransferBlock_ALdir_EBX_ECX_CF, "regs(eax:u32{0,1}, ebx:ptr[0x600]:bytes, ecx:u32{=0,4,14,0xf6,0xf7,0xf8,0x32e,0x528}, edx:u32{=0x1a,0x1b,0x1c,0x1d}) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=state_0054b978+mode_007aafd3; gfields={0x007aafd3:u8{=0xff,0xff,0xff,0},0x007aafd9:u8{=0xff},0x007aafdb:u8{=0,1},0x007ab1a0:u8{=0,0xff},0x00b1c8c8:u32{=1},0x007ab4b8:u32{=1},0x007aafd0:u8{=0},0x007a97b0:u8{=0},0x007aafda:u8{=0,0,0,1},0x007aafe0:u8{=0,0,0,0xff},0x00b1bb4c:u32{=0},0x00824570*4/4:u32,0x0083321d:u32{=0x0054ac83},0x00833239:u32{=0x0054ba6b,0x0054a5c9}}; emu=skip:win32 PeekMessageA; maxinsn=300000")

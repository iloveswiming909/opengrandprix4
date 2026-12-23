#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_bNet_SessionState GP4_GLOBAL(uint8_t, 0x007ab020)
#define g_bMenuInput_FrameEventBits GP4_GLOBAL(uint8_t, 0x0082fd6a)
#define g_nMenuMouse_CapturedItemNo GP4_GLOBAL(uint32_t, 0x0082fd88)
#define g_bNet_AcceptDriverNamesFromHost GP4_GLOBAL(uint8_t, 0x00830028)
#define g_dwNet_HostPlayerId GP4_GLOBAL(uint32_t, 0x00ae6b64)

// Menu item handler selected by the command in edx (esi = the item). Command 2 runs the text field editor
// on the driver name; in a network game the session host then sends the new name. Commands 5 and 6 release
// the captured mouse item. Every path returns edx = 0.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005392f2
void __cdecl MenuItem_EditText_NetSyncDriverName_Handler(gp4::Regs* r) {
    const uint32_t command = r->edx;

    if (command != 2u) {
        uint32_t compared = 1u;
        if (command != 1u) {
            compared = 5u;
            if (command != 5u) {
                compared = 6u;
            }
            if (command == 5u || command == 6u) {
                g_nMenuMouse_CapturedItemNo = 0;
            }
        }
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(command, compared));
        r->edx = 0;
        return;
    }

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    const uint32_t item = c.esi;
    gp4::call_regs(0x0053d4f9, c);
    c.esi = item;
    c.eax = 0;
    gp4::call_regs(0x00531af4, c);
    c.eax = 0x7fff;
    gp4::call_regs(0x0054cc96, c);

    c.ebx = GP4_FIELD(uint16_t, c.esi, 4);
    c.eax = GP4_FIELD(uint16_t, c.esi, 6);
    c.ebp = GP4_FIELD(uint16_t, c.esi, 8);
    c.ecx = GP4_FIELD(uint16_t, c.esi, 0xa);
    c.edx = (c.edx & 0xffff00ffu) | (static_cast<uint32_t>(GP4_FIELD(uint8_t, c.esi, 0x26)) << 8);
    c.edi = GP4_FIELD(uint32_t, c.esi, 0xe);
    const uint32_t name = c.edi;
    g_bMenuInput_FrameEventBits &= 0xfd;
    if (g_bNet_SessionState != 0) {
        g_bNet_AcceptDriverNamesFromHost = 0;
    }
    gp4::call_regs(0x005338ec, c);
    c.edi = name;

    if (g_bNet_SessionState != 0) {
        gp4::call_regs(0x00541a0a, c);
        if ((c.eflags & 0x40u) == 0) {
            gp4::Regs send = c;
            const uint32_t index = (send.edi - 0x007c2b3cu);
            const uint32_t high = static_cast<uint32_t>(static_cast<int32_t>(index) >> 31);
            uint32_t remainder;
            const uint32_t quotient =
                gp4::div64((static_cast<uint64_t>(high) << 32) | index, 0x18u, &remainder);
            send.ecx = quotient;
            send.eax = (quotient & 0xffffff00u) | 4u;
            send.ebx = g_dwNet_HostPlayerId;
            send.edx = 0;
            gp4::call_regs(0x005403ca, send);
        }
    }
    if (g_bNet_SessionState != 0) {
        g_bNet_AcceptDriverNamesFromHost = 0xff;
    }
    const uint8_t flags = static_cast<uint8_t>((GP4_FIELD(uint8_t, item, 0x1f) & 0x7f) | 0x40);
    GP4_FIELD(uint8_t, item, 0x1f) = flags;

    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->ebp = c.ebp;
    r->edi = c.edi;
    r->edx = 0;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(flags));
}
GP4_IMPL(0x005392f2, MenuItem_EditText_NetSyncDriverName_Handler, "regs(edx:u32{1,2,5,6,2,2,3}, eax:u32, ebx:u32, ecx:u32, ebp:u32, edi:u32, esi:ptr[0x40]:{4:u16, 6:u16, 8:u16, 0xa:u16, 0xe:ptr[0x120]:bytes, 0x1f:u8, 0x26:u8[1..255]}) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); gfields={0x007ab020:u8{=0,1}, 0x0082fd6a:u8, 0x0082fd88:u32, 0x00830028:u8, 0x00ae6b64:u32, 0x00aa2d38:u32{=0}, 0x007aafd3:u8{=0,1}, 0x0081e4fc:u8{=1}, 0x0082fd34:ptr[0x30]:{0:nptr[0x30]:{0xc:u8, 0xe:u32, 0x16:u32{=0x52bca4,0x52bca5,0x54e232,0x531b2e}, 0x1e:u8{0,0x10,0x11,0x30}, 0x1f:u8{0,0x40,0x40,0x80,0xff}, 0x26:ptr[16]:{4:u32{0,1,5,0xfffffffc,0x7fffffff,0x80000000}}}, 0x20:u32{=0x52bca4,0x52bca5,0x54e232,0x531b2e}}}")

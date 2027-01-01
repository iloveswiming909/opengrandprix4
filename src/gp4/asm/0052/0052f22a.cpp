#include <gp4/gp4.h>
#include <gp4/flags.h>

// Handler of the file dialog's list rows. Message 5 or 6 clears the captured menu item. Message 2
// (click) takes the clicked row's entry: type 1 cuts the path at its last backslash, type 2
// appends "\name" (both rescan), type 3 puts the name into the edit field and reads the file's
// header. edx is returned as 0; the other registers are preserved (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052f22a
void __cdecl FileDlg_Item_ListRow_Handler(gp4::Regs* r) {
    const uint32_t message = r->edx;
    uint32_t flags;
    if (message == 2u) {
        gp4::Regs c = *r;
        c.eax = GP4_GLOBAL(uint32_t, 0x00abc088) * 4u + 0xcu;
        c.ebx += c.eax;
        c.esi = *reinterpret_cast<const uint32_t*>(c.ebx);
        const uint8_t type = *reinterpret_cast<const uint8_t*>(c.esi);
        if (type == 1u) {
            ++c.esi;
            gp4::call_regs(0x0052e86f, c);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.ecx));
            if (c.ecx != 0u) {
                *reinterpret_cast<uint8_t*>(c.ebx) = 0;
                GP4_GLOBAL(uint8_t, 0x0082fd5f) = 0xff;
            }
        } else if (type == 2u) {
            gp4::call_regs(0x0052e86f, c);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.ecx));
            if (c.ecx != 0u) {
                *reinterpret_cast<uint8_t*>(c.edi) = 0x5c;
                ++c.edi;
            }
            ++c.esi;
            gp4::call_regs(0x0054d7c0, c);
            GP4_GLOBAL(uint8_t, 0x0082fd5f) = 0xff;
        } else if (type == 3u) {
            ++c.esi;
            c.edi = 0x0082471a;
            gp4::call_regs(0x0054d7c0, c);
            gp4::Regs s = c;
            const uint32_t args[1] = {0x0082471a};
            gp4::call_regs_stdcall(0x004fe0f0, s, args);
            c.eflags = s.eflags;
            GP4_GLOBAL(uint8_t, 0x0081e4fb) = 0xff;
            gp4::call_regs(0x0052e9a2, c);
        } else {
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(type, 3u));
            gp4::Regs s = c;
            s.esi = 0x0052f269;
            gp4::call_regs(0x0054e232, s);
        }
        flags = c.eflags;
    } else {
        if (message == 5u) {
            flags = gp4::flags::sub32(message, 5u);
        } else {
            flags = gp4::flags::sub32(message, 6u);
        }
        if (message == 5u || message == 6u) {
            GP4_GLOBAL(uint32_t, 0x0082fd88) = 0;
        }
        flags = gp4::flags::merge(r->eflags, flags);
    }
    r->eflags = flags;
    r->edx = 0;
}
GP4_IMPL(0x0052f22a, FileDlg_Item_ListRow_Handler, "regs(eax:u32, ebx:ptr[0x40]:{0xc*4/4:ptr[0x40]:{0:u8{=1,2,3,4,0}, 1*12:u8{=0,0x41,0x5c,0x42}}}, ecx:u32, edx:u32{=2,2,2,2,5,6,0,3}, esi:u32, edi:ptr[0x400]:bytes, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=lower_00833e18+name_0082471a+kind_0052f44d; gfields={0x00abc088:u32[0..3], 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x400]:{0x27c:nptr[0x40]:{4:u32{=3,5,0}, 8:u32[0..1], 0x18:i32[-2..8], 0x20:i32[-2..10], 0x24:ptr[0x40]:bytes}}, 0x00b36aa4:u32{=0}}; model=0x4fe0f0+0x52e9a2+0x54d7c0")

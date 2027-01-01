#include <gp4/gp4.h>

// 'Save Lap': file dialog (old file name as default), remember the name (+14h, flag 20h), load the lap into the
// workspace, write it, show 'saved' and set flag 40h (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00542412
void __cdecl DatalogMenu_SaveSelectedLapToFile(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::stdcall_<0x00503530, void>(-1);
    gp4::call_regs(0x00543873, c);
    if (c.eflags & 1u) {
        c.esi = 0x0083147bu;
        gp4::call_regs(0x0053c8c8, c);
        *r = c;
        return;
    }
    uint8_t* entry = GP4_ARRAY(uint8_t, 0x00830bb4) + c.eax * 0x20;
    c.ebx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry));
    c.eax = *reinterpret_cast<uint32_t*>(entry) * 0x1b + 0x20;
    GP4_GLOBAL(uint32_t, 0x0083151b) = c.eax;
    c.eax = GP4_GLOBAL(uint32_t, 0x006975cc);
    GP4_GLOBAL(uint32_t, 0x00831517) = c.eax;
    GP4_GLOBAL(uint32_t, 0x00831513) = 0x354;
    GP4_GLOBAL(uint8_t, 0x00831530) = 0;
    GP4_GLOBAL(uint8_t, 0x00831531) = 0xff;
    c.edi = 0x008314dfu;
    if (entry[9] & 0x20) {
        uint8_t* out = GP4_ARRAY(uint8_t, 0x008314df);
        for (int i = 0; i < 8; ++i) out[i] = entry[0x14 + i];
        out[8] = 0;
        c.ecx = 0;
        c.eax &= 0xffffff00u;
        c.edi = 0x008314e8u;
    }
    c.esi = 0x008314dfu;
    gp4::call_regs(0x0052e1bc, c);
    if (c.eflags & 1u) {
        *r = c;
        return;
    }
    gp4::call_regs(0x00543873, c);
    entry = GP4_ARRAY(uint8_t, 0x00830bb4) + c.eax * 0x20;
    entry[9] |= 0x20;
    uint8_t* dst = entry + 0x14;
    const uint8_t* src = GP4_ARRAY(uint8_t, 0x008314df);
    uint32_t left = 8;
    c.eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry));
    for (;;) {
        const uint8_t ch = *src++;
        c.eax = (c.eax & 0xffffff00u) | ch;
        if (ch == 0x2e || ch == 0) {
            c.eax &= 0xffffff00u;
            while (left != 0) {
                *dst++ = 0;
                --left;
            }
            break;
        }
        *dst++ = ch;
        if (--left == 0) break;
    }
    c.ecx = left;
    c.esi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src));
    c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst));
    gp4::call_regs(0x00543873, c);
    gp4::call_regs(0x00537fb6, c);
    if (!(c.eflags & 1u)) {
        gp4::call_regs(0x00536096, c);
        if (!(c.eflags & 1u)) {
            c.esi = 0x0083148fu;
            gp4::call_regs(0x0053c8c8, c);
            gp4::call_regs(0x00543873, c);
            entry = GP4_ARRAY(uint8_t, 0x00830bb4) + c.eax * 0x20;
            c.eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry));
            c.edi = c.eax;
            entry[9] |= 0x40;
        }
    }
    *r = c;
}
GP4_IMPL(0x00542412, DatalogMenu_SaveSelectedLapToFile, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (ecx, edx); globals=fuzz:i32+layout=pool_005389b9+cell_00845192+rec_0052e42f+lower_00833e18+name_0082471a+surfcopy_00549d55; gfields={0x0083147f:u32{=0xffffffff,0,1}, 0x00831487:u32[0..0xff], 0x0083148b:u32[0..0xff], 0x00831493:u32{=0xffffffff,0,1}, 0x0083149b:u32[0..0xff], 0x0083149f:u32[0..0xff],0x0081e4f8:u8{=1}, 0x00a562e9:u8{=0}, 0x008293c4:i32{=-1,0}, 0x008293cc:u32[0..0x3ff], 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}; model=0x503530+0x52e1bc+0x536096+0x537fb6+0x53c8c8+0x543873")

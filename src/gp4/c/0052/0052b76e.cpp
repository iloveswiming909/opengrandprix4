#include <gp4/gp4.h>

// Writes the current control set (0x34 bytes) to a file chosen in the file dialog and reports "Control Set
// Saved" (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052b76e
void __cdecl ControlSet_SaveToFileDialog(gp4::Regs* r) {
    gp4::stdcall_<0x00503530, void>(-1);
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    c.eax = 0x34u;
    gp4::call_regs(0x00538a77, c);
    if ((c.eflags & 1u) == 0u) {
        c.esi = 0x0081d63au;
        GP4_GLOBAL(uint32_t, 0x0081d66e) = 0x15au;
        GP4_GLOBAL(uint32_t, 0x0081d672) = c.eax;
        gp4::call_regs(0x0052e1bc, c);
        if ((c.eflags & 1u) == 0u) {
            const uint8_t* src = GP4_ARRAY(uint8_t, 0x007ab5b4) + GP4_GLOBAL(uint8_t, 0x007ab544) * 0x34;
            uint8_t* dst = reinterpret_cast<uint8_t*>(GP4_GLOBAL(uint32_t, 0x0081d672));
            for (int i = 0; i < 0x34; ++i) dst[i] = src[i];
            c.esi = reinterpret_cast<uint32_t>(src + 0x34);
            c.edi = reinterpret_cast<uint32_t>(dst + 0x34);
            c.ecx = 0u;
            gp4::call_regs(0x00536096, c);
            if ((c.eflags & 1u) == 0u) {
                c.esi = 0x0081d9f7u;
                gp4::call_regs(0x0053c8c8, c);
            }
        }
        c.eax = 0x34u;
        gp4::call_regs(0x00538a24, c);
    }
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = c.eflags;
}
GP4_IMPL(0x0052b76e, ControlSet_SaveToFileDialog, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (ecx, edx); globals=fuzz:i32+layout=pool_005389b9+surfcopy_00549d55; gfields={0x007ab544:u8[0..11], 0x00b2dd0c:u32{=0}, 0x00a562e9:u8{=0}, 0x0082fcc0:u32{=0,1,0xffffffff}, 0x0082fcc8:u32[0..7], 0x0082fccc:u32[0..7], 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}")

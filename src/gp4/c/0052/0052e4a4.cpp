#include <gp4/gp4.h>

// Starts a new file dialog entry list; inside a sub-folder the first entry is "(Parent)" (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052e4a4
void __cdecl FileDlg_ResetEntryListAndAddParent(gp4::Regs* r) {
    gp4::Regs c = *r;
    GP4_GLOBAL(uint8_t*, 0x00826b74) = GP4_GLOBAL(uint8_t*, 0x00826b6c);
    gp4::call_regs(0x0052e501, c);
    gp4::call_regs(0x0052e86f, c);
    uint32_t* header = GP4_ARRAY(uint32_t, 0x00824b60);
    header[0] = 0;
    header[1] = 0;
    header[2] = 0x12;
    c.ebx = reinterpret_cast<uint32_t>(header);
    c.edi = reinterpret_cast<uint32_t>(GP4_GLOBAL(uint8_t*, 0x00826b74));
    gp4::cdecl_<0x004fe0e0, void>();
    if (c.ecx != 0) {
        ++header[1];
        c.ebx = reinterpret_cast<uint32_t>(header + 3);
        header[3] = c.edi;
        uint8_t* write = reinterpret_cast<uint8_t*>(c.edi);
        *write = 1;
        c.edi = reinterpret_cast<uint32_t>(write + 1);
        c.esi = 0x24d;
        gp4::call_regs(0x0054d798, c);
        ++c.edi;
    }
    GP4_GLOBAL(uint8_t*, 0x00826b74) = reinterpret_cast<uint8_t*>(c.edi);
    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
}
GP4_IMPL(0x0052e4a4, FileDlg_ResetEntryListAndAddParent, "regs() -> (eax, ebx, ecx, edx, esi, edi); globals=fuzz:i32+layout=script_all_00835846; gfields={0x00845192:u32{=0x00845192},0x00826b6c:ptr[0x4000]:bytes, 0x0081e7f5:u8{0,0x41,0x5c}, 0x0081e7f6:u8{0,0x41,0x5c}}")

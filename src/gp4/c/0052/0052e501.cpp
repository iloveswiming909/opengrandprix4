#include <gp4/gp4.h>

// Builds one "X:" string per logical drive in the list buffer and fills the file dialog's drive
// list. eax = drive count, dl = the letter after the last one tested.
// Name: provisional, from gp4-decomp (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052e501
void __cdecl FileDlg_BuildDriveList(gp4::Regs* r) {
    char* out = GP4_GLOBAL(char*, 0x00826b74);
    uint32_t mask = gp4::cdecl_<0x005a48e8, uint32_t>();
    GP4_GLOBAL(uint32_t, 0x0081e5d4) = mask;
    int count = 0;
    uint8_t letter = 'A';
    gp4::cdecl_<0x004fd020, void>();
    while (mask != 0) {
        const uint32_t bit = mask & 1;
        mask >>= 1;
        if (bit != 0) {
            out[0] = static_cast<char>(letter);
            out[1] = ':';
            out[2] = 0;
            gp4::stdcall_<0x004fd000, void>(count, out);
            out += 3;
            ++count;
        }
        ++letter;
    }
    GP4_GLOBAL(int, 0x00824716) = count;
    char* first = GP4_GLOBAL(char*, 0x00826b74);
    GP4_GLOBAL(char*, 0x00826b74) = out;
    gp4::Regs c = *r;
    c.ecx = GP4_GLOBAL(uint32_t, 0x00824716);
    c.esi = reinterpret_cast<uint32_t>(first);
    gp4::call_regs(0x0054cfbd, c);
    uint32_t item = 0x00845192;
    for (int i = 13; i != 0; --i) {
        item = *reinterpret_cast<uint32_t*>(item);
    }
    const uint32_t total = GP4_GLOBAL(uint32_t, 0x00824716);
    GP4_FIELD(uint32_t, item, 0x2a) = total;
    gp4::stdcall_<0x004fd030, void>(GP4_GLOBAL(int, 0x00824712));
    r->eax = total;
    r->edx = (r->edx & 0xffffff00u) | letter;
    r->ecx = 0;
    r->esi = item;
    r->edi = reinterpret_cast<uint32_t>(out);
}
GP4_IMPL(0x0052e501, FileDlg_BuildDriveList, "regs(edx:u32) -> (eax, ecx, edx, esi, edi); globals=fuzz:i32; gfields={0x00826b74:ptr[0x100]:bytes, 0x00845192:u32{=0x00845192}}")

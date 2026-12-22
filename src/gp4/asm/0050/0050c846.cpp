// twin_retry: gates 483def8a7749
#include <gp4/gp4.h>

// Walks the chain of 8-byte entries (table 0x00679d3c) starting at the entry stored at +6 of the 10-byte record
// selected by the word at +0x7a of ebx (table 0x00675a82): while the index is nonzero and below the count at
// 0x0066d8d0, runs 0x0050c4dc (eax = the entry's dword, edi = the ebx record) and stops when the index
// equals the record's end index (+8), else follows the entry's next link (+6). pushal/popal: all registers
// are preserved.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050c846
void __cdecl TyreMarks_MidRow_DrawSectorMarks_EBX_EDI(gp4::Regs* r) {
    const uint32_t record = r->ebx;
    const uint32_t rec = 0x00675a82u + (uint32_t)(*(uint16_t*)(record + 0x7a)) * 10u;
    uint32_t edx = *(uint16_t*)(rec + 6);
    while (edx != 0 && (int32_t)edx < GP4_GLOBAL(int32_t, 0x0066d8d0)) {
        gp4::Regs c = *r;
        c.eax = *(uint32_t*)(edx * 8u + 0x00679d3cu);
        c.edx = edx;
        c.ebx = rec;
        c.edi = record;
        gp4::call_regs(0x0050c4dc, c);
        if (*(uint16_t*)(rec + 8) == edx) {
            break;
        }
        uint32_t next = *(uint16_t*)(edx * 8u + 0x00679d42u);
        if (next == 0) {
            break;
        }
        edx = next;
    }
}
GP4_IMPL(0x0050c846, TyreMarks_MidRow_DrawSectorMarks_EBX_EDI, "regs(ebx:ptr[0x80]:{0x7a:u16[0..3]}) -> (); globals=fuzz:i32; gfields={0x0066d8d0:i32[0..64], 0x00675a88*4/10:u16[0..40], 0x00675a8a*4/10:u16[0..40], 0x00679d3c*16/8:u32, 0x00679d42:u16{=0}, 0x00679d4a:u16{=0,2}, 0x00679d52:u16{=0,3}, 0x00679d5a:u16{=0,4}, 0x00679d62:u16{=0}, 0x0073d45c*2112/4:u32, 0x00948658*128/4:u32}")

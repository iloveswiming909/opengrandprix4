#include <gp4/gp4.h>

#define g_bTyreMarks_BankIsPitLane GP4_GLOBAL(uint8_t, 0x0073d241)

// pushal/popal wrapper: for the record in ebx, selects the 0x40-byte slot at 0x0073d45c indexed by
// the word at ebx+0x7a (edi), runs the build/translate/finish routines on it and finally clears
// bit 3 of the byte at slot+0x9f. All registers are restored.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bTyreMarks_BankIsPitLane.
// FUNCTION: GP4 0x0050e4c4
void __cdecl TyreMarks_RebuildSegRecord_EBX(gp4::Regs* r) {
    const uint8_t* self = reinterpret_cast<const uint8_t*>(r->ebx);
    const uint32_t edi = 0x0073d45cu + ((uint32_t)*reinterpret_cast<const uint16_t*>(self + 0x7a) << 6);
    gp4::Regs c = *r;
    c.edi = edi;
    gp4::call_regs(0x00550be1, c);
    gp4::call_regs(0x0050d083, c);
    gp4::call_regs(0x0050d3ed, c);
    if (g_bTyreMarks_BankIsPitLane == 0) {
        gp4::call_regs(0x0050d530, c);
    }
    gp4::call_regs(0x0050e06d, c);
    gp4::call_regs(0x0050c800, c);
    *reinterpret_cast<uint8_t*>(edi + 0x9f) &= 0xf7;
}
GP4_IMPL(0x0050e4c4, TyreMarks_RebuildSegRecord_EBX, "regs(ebx:ptr[0x17e]:{0x7a:u16[0..3]}) -> (); globals=fuzz:i32; gfields={0x0073d241:u8{=0,1}, 0x009e21ba:u16{=0,4,0xffff}, 0x006975ec*5/4:ptr[0x10100]:bytes, 0x009e239c:u16{=0,4,0xffff}, 0x009e23a0:u16{=0,4,0xffff}, 0x0073d198:i32[-300..300], 0x0066d8d0:i32[0..64], 0x00675a88*4/10:u16[0..40], 0x00675a8a*4/10:u16[0..40], 0x00679d3c*16/8:u32, 0x00679d42:u16{=0}, 0x00679d4a:u16{=0,2}, 0x00679d52:u16{=0,3}, 0x00679d5a:u16{=0,4}, 0x00679d62:u16{=0}, 0x0073d45c*2112/4:u32, 0x00948658*128/4:u32}")

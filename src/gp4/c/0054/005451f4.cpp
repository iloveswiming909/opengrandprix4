#include <gp4/gp4.h>
#include <gp4/flags.h>

// Prints the circuit records page (text 0x5ed): this weekend's best qualifying lap (only once qualifying has
// been run) and fastest race lap, then the stored qualifying and race lap records of the current track.
// Nothing is printed unless 0x0054acd3 sets CF and 0x00544911 leaves it clear.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005451f4
void __cdecl ResultPrint_CircuitRecords(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

#define TEXT_BUF 0x00823100u
#define REC32(off) GP4_FIELD(uint32_t, reinterpret_cast<void*>(c.esi), off)
#define REC16(off) GP4_FIELD(uint16_t, reinterpret_cast<void*>(c.esi), off)
#define RECORD_PTR GP4_GLOBAL(uint32_t, 0x008236a4)
#define CURSOR(col, row) { const uint32_t a[2] = {col, row}; gp4::call_regs_stdcall(0x00546293, c, a); }
#define COLUMN(col) { const uint32_t a[1] = {col}; gp4::call_regs_stdcall(0x005462cb, c, a); }
#define CALL_ESI(addr, value) { c.esi = (value); gp4::call_regs(addr, c); }

    gp4::call_regs(0x0054acd3, c);
    if (c.eflags & gp4::CF) {
        const uint32_t mode[1] = {1u};
        gp4::call_regs_stdcall(0x00544911, c, mode);
        if (!(c.eflags & gp4::CF)) {
            CALL_ESI(0x00545efe, 0x5edu);
            gp4::call_regs(0x00545afa, c);
            gp4::call_regs(0x00545b4e, c);
            c.eax = GP4_GLOBAL(uint32_t, 0x007ad894) * 0xe8u;
            c.esi = c.eax + 0x007ab760u;
            RECORD_PTR = c.esi;

            if (GP4_GLOBAL(int8_t, 0x007c2e7f) >= 1) {
                CURSOR(0x16u, 9u);
                c.eax = GP4_GLOBAL(uint16_t, 0x007c2f1c);
                gp4::call_regs(0x00545ea5, c);
                COLUMN(0x35u);
                c.eax = GP4_GLOBAL(uint32_t, 0x007c2f20);
                c.ebp = 0;
                gp4::call_regs(0x00545d68, c);
                CURSOR(0x16u, 10u);
                c.edi = TEXT_BUF;
                CALL_ESI(0x0054d798, 0xc1u);
                c.eax = GP4_GLOBAL(uint16_t, 0x007c2f1c);
                gp4::call_regs(0x00545eb5, c);
                CALL_ESI(0x0054d798, 0xc2u);
                CALL_ESI(0x00545f09, TEXT_BUF);
                c.eax = GP4_GLOBAL(uint32_t, 0x007c2f20);
                c.esi = RECORD_PTR;
                if (c.eax < REC32(0x28)) {
                    CURSOR(0x35u, 10u);
                    CALL_ESI(0x00545efe, 0xc5u);
                }
            }

            CURSOR(0x16u, 12u);
            c.eax = GP4_GLOBAL(uint16_t, 0x007c2f1e);
            gp4::call_regs(0x00545ea5, c);
            COLUMN(0x35u);
            c.eax = GP4_GLOBAL(uint32_t, 0x007c2f24);
            c.ebp = 0;
            gp4::call_regs(0x00545d68, c);
            CURSOR(0x16u, 13u);
            c.edi = TEXT_BUF;
            CALL_ESI(0x0054d798, 0xc1u);
            c.eax = GP4_GLOBAL(uint16_t, 0x007c2f1e);
            gp4::call_regs(0x00545eb5, c);
            CALL_ESI(0x0054d798, 0xc2u);
            CALL_ESI(0x00545f09, TEXT_BUF);
            if (GP4_GLOBAL(uint16_t, 0x007ad8a2) >= 100) {
                c.eax = GP4_GLOBAL(uint32_t, 0x007c2f24);
                c.esi = RECORD_PTR;
                if (c.eax < REC32(0x54)) {
                    CURSOR(0x35u, 13u);
                    CALL_ESI(0x00545efe, 0xc5u);
                }
            }

            CURSOR(0x16u, 17u);
            CALL_ESI(0x00545f09, RECORD_PTR);
            COLUMN(0x35u);
            c.esi = RECORD_PTR;
            c.eax = REC32(0x28);
            c.ebp = 0;
            gp4::call_regs(0x00545d68, c);
            CURSOR(0x16u, 18u);
            c.edi = TEXT_BUF;
            CALL_ESI(0x0054d798, 0xc1u);
            CALL_ESI(0x0054d7c0, RECORD_PTR + 0x18u);
            CALL_ESI(0x0054d798, 0xc2u);
            CALL_ESI(0x00545f09, TEXT_BUF);
            COLUMN(0x35u);
            c.esi = RECORD_PTR;
            c.eax = REC16(0x2c);
            gp4::call_regs(0x00545bbf, c);

            CURSOR(0x16u, 20u);
            CALL_ESI(0x00545f09, RECORD_PTR + 0x2eu);
            COLUMN(0x35u);
            c.esi = RECORD_PTR;
            c.eax = REC32(0x54);
            c.ebp = 0;
            gp4::call_regs(0x00545d68, c);
            CURSOR(0x16u, 21u);
            c.edi = TEXT_BUF;
            CALL_ESI(0x0054d798, 0xc1u);
            CALL_ESI(0x0054d7c0, RECORD_PTR + 0x46u);
            CALL_ESI(0x0054d798, 0xc2u);
            CALL_ESI(0x00545f09, TEXT_BUF);
            COLUMN(0x35u);
            c.esi = RECORD_PTR;
            c.eax = REC16(0x58);
            gp4::call_regs(0x00545bbf, c);

            c.ecx = 0x17u;
            gp4::call_regs(0x00544993, c);
            gp4::call_regs(0x0054ad3c, c);
        }
    }

    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = gp4::flags::merge(r->eflags, c.eflags);
}
GP4_IMPL(0x005451f4, ResultPrint_CircuitRecords, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=script_all_00835846+drv22_0052d402+pool_005389b9+pool_005449fd+cursor_00545f09;gfields={0x007aafd3:u8{=0}, 0x007ab1a0:u8{=0,0,0xff}, 0x007aafda:u8{=0xff}, 0x00b1c8c8:u32{=1}, 0x007ab17c:u8{=0,1,2,3}, 0x007ad894:u32[0..16],0x007ab788*17/0xe8:u32[0..200000], 0x007ab7b4*17/0xe8:u32[0..200000], 0x007ab78c*17/0xe8:u16, 0x007ab7b8*17/0xe8:u16,0x007c2e7f:u8{=0,1,2,0xff}, 0x007c2f1c:u16[0..0x15], 0x007c2f1e:u16[0..0x15], 0x007c2f20:u32[0..200000], 0x007c2f24:u32[0..200000], 0x007ad8a2:u16{=0,99,100,200}, 0x007ab53c:u8[1..255], 0x008358ca*16/4:ptr[0x10]:u8{=0,0x20,0x41,0x42}, 0x0083593a*3/4:ptr[0x10]:u8{=0,0x20,0x41,0x42}, 0x008359fe*34/4:ptr[0x10]:u8{=0,0x20,0x41,0x42}, 0x00835b12:ptr[0x10]:u8{=0,0x20,0x41,0x42}, 0x00835b4a*5/4:ptr[0x10]:u8{=0,0x20,0x41,0x42}, 0x00836ffa:ptr[0x10]:u8{=0,0x20,0x41,0x42}, 0x00838682*96/4:ptr[0x10]:u8{=0,0x20,0x41,0x42}, 0x00838236*17/4:ptr[0x10]:u8{=0,0x20,0x41,0x42}, 0x00838346*17/4:ptr[0x10]:u8{=0,0x20,0x41,0x42},0x00831568:ptr[0x2000]:bytes, 0x00b1bf40:u32{=0x20,0x40,0x80}, 0x00b1bf80:u32[0..8]}")

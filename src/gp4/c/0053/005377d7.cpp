#include <gp4/gp4.h>

// Walks the 0x28-byte block descriptor table at 0x00829840 (up to the record whose first dword is -1)
// and logs every record that is neither flagged 0x8000 nor marked in byte +0xd bit 7, when 0x00537e1b
// accepts it: name/size line, then the "allocated" or "not allocated" line depending on 0x0053783e.
// pushal/popal restore every register.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005377d7
void __cdecl MemBlocks_AllocAllForCurrentMode(gp4::Regs* r) {
    const gp4::Regs in = *r;
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;
    c.edx = 0x00829840u;
    for (;;) {
        if (GP4_FIELD(uint32_t, c.edx, 0) == 0xffffffffu) {
            break;
        }
        if ((GP4_FIELD(uint32_t, c.edx, 8) & 0x8000u) == 0u && (GP4_FIELD(uint8_t, c.edx, 0xd) & 0x80u) == 0u) {
            gp4::call_regs(0x00537e1b, c);
            if (c.eax != 0xffffffffu) {
                c.eax = GP4_FIELD(uint32_t, c.edx, 8) & 7u;
                bool log = true;
                if ((GP4_GLOBAL(uint32_t, 0x0082979c) & c.eax) == 0u) {
                    gp4::call_regs(0x00537dc9, c);
                    log = (c.eax != 0xffffffffu);
                }
                if (log) {
                    gp4::call_regs(0x00537aa8, c);
                    gp4::call_regs(0x0053783e, c);
                    if ((c.eflags & gp4::CF) == 0) {
                        gp4::call_regs(0x00537b0c, c);
                        gp4::call_regs(0x00537b0d, c);
                    } else {
                        gp4::call_regs(0x00537b72, c);
                        gp4::call_regs(0x00537b73, c);
                    }
                }
            }
        }
        c.edx += 0x28u;
    }
    r->eax = in.eax; r->ebx = in.ebx; r->ecx = in.ecx; r->edx = in.edx;
    r->esi = in.esi; r->edi = in.edi; r->ebp = in.ebp;
}
GP4_IMPL(0x005377d7, MemBlocks_AllocAllForCurrentMode, "regs() -> (eax, ecx, edx); gfields={0x00829840*3/0x28:u32{=0,1,2,0xffffffff}, 0x008298b8:u32{=0xffffffff}, 0x00829844*3/0x28:ptr[0x40]:u8{=0x41,0x42,0x2e,0x74,0x78,0x74,0x5c,0}, 0x00829848*3/0x28:u32{=0,1,2,5,7,0x80,0x81,0xf0,0x800,0x900,0xa00,0xc00,0x1000,0x1002,0x3000,0x5000,0x8000,0x8001},0x0082984d*3/0x28:u8{=0,0x40,0x80,0xc0,0x80,0x80,0x80,0xff}, 0x00829850*3/0x28:u32{=0,1,2}, 0x00829854*3/0x28:u32{=0,0x1234,0x40000}, 0x0082979c:u32{=0,1,2,4,7}, 0x0081e5c4:u32{=0,0x20,0x21,0x30,0x31,0x40,0x41,0x100}, 0x00829778:u8{=0xff,0xff,0xff,0}, 0x00829777:u8{=0,1,2,2}, 0x00829779:u8{=0xff,0xff,0,1}, 0x00829794:u32{=0x3000,0x3004,0x3008}, 0x008339ae:u8{=0,1,2,0xff}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}")

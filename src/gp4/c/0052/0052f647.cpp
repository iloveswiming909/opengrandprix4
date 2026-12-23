#include <gp4/gp4.h>
#include <gp4/flags.h>

#define DAT_00826d11 GP4_GLOBAL(uint32_t, 0x00826d11)

// pushal/popal around the log call: registers come back, the callee's flags stay.
static __declspec(noinline) void Log(gp4::Regs* c, uint32_t text) {
    gp4::Regs t = *c;
    t.esi = text;
    gp4::call_regs(0x005373bf, t);
    c->eflags = t.eflags;
}

// Saves the options block to f1gstate.sav, keeping the old file as f1gstate.bak. CF = error
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052f647
void __cdecl GState_SaveF1gstateSav_WithBak(gp4::Regs* r) {
    gp4::Regs c = *r;
    const uint32_t end = 0x007c2e70u;
    const uint32_t start = 0x007ab028u;
    c.eax = end - start;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(end, start));
    gp4::call_regs(0x00538a77, c);
    if ((c.eflags & 1u) == 0) {
        c.eax = end - start;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(end, start));
        gp4::call_regs(0x00538a24, c);
        DAT_00826d11 = 0x00826ebeu;
        gp4::call_regs(0x0053657e, c);
        if ((c.eflags & 1u) == 0) {
            Log(&c, 0x00826feeu);
            const uint32_t ebx = c.ebx, ecx = c.ecx;
            c.edx = DAT_00826d11;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.edx));
            const uint32_t edx = c.edx;
            uint32_t args[1];
            args[0] = edx;
            gp4::call_regs_stdcall(0x005a4942, c, args);
            c.ebx = ebx;
            c.ecx = ecx;
            c.edx = edx;
        }
        DAT_00826d11 = 0x00826e62u;
        gp4::call_regs(0x0053657e, c);
        if ((c.eflags & 1u) == 0) {
            Log(&c, 0x00827006u);
            const uint32_t ebx = c.ebx, ecx = c.ecx, edx = c.edx;
            uint32_t args[2];
            args[0] = 0x00826e62u;
            args[1] = 0x00826ebeu;
            gp4::call_regs_stdcall(0x005a4954, c, args);
            c.ebx = ebx;
            c.ecx = ecx;
            c.edx = edx;
        }
        Log(&c, 0x0082702bu);
        DAT_00826d11 = 0x00826e62u;
        gp4::call_regs(0x0052f8b9, c);
        if ((c.eflags & 1u) == 0) {
            Log(&c, 0x00827041u);
            c.eflags &= ~1u;
        }
    }
    c.st_in = r->st_in;
    c.st_out = r->st_out;
    *r = c;
}
GP4_IMPL(0x0052f647, GState_SaveF1gstateSav_WithBak, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x0082fcac:u32{=0xa06100}, 0x0082fcb0:u32{=0xa20000,0xa30000}, 0x007aafd3:u8{=0}, 0x00829778:u8{=0xff,0}, 0x00829777:u8{=1}, 0x00829779:u8{=0xff,0}, 0x00829794:u32{=0x3000}, 0x00829276:u8{=0}, 0x00826e9e:u32{=0x100,0x200}, 0x00a562e9:u8{=0}, 0x00b1c8c8:u32{=1}, 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}, 0x00826ebe:u8{=0,0x66}, 0x00826e62:u8{=0,0x66,0x66}}; wall=900; maxinsn=20000000")

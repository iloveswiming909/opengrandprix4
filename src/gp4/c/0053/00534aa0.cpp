#include <gp4/gp4.h>
#include <gp4/flags.h>

// Calibration screen per-frame update: poll the axes, copy the seen min/max pairs into the bar items,
// run the current script step and draw the twelve prompt lines (the current axis blinks).
// The original saves every register with pushal; ebp feeds the copy-rect calls.
// (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x00534aa0
void __cdecl JoyCal_Screen_PerFrameUpdateAndRunScript(gp4::Regs* r) {
    gp4::Regs c = *r;

    c.edx = GP4_GLOBAL(uint32_t, 0x007a93c8);
    gp4::call_regs(0x00534896, c);
    c.edx = GP4_GLOBAL(uint32_t, 0x007a93c8);
    gp4::call_regs(0x00534169, c);

    uint8_t* item = reinterpret_cast<uint8_t*>(0x00852837);
    for (int n = 4; n != 0; --n) {
        item = *reinterpret_cast<uint8_t**>(item);
    }
    const uint32_t* seen = GP4_ARRAY(uint32_t, 0x00828174);
    for (int n = 12; n != 0; --n) {
        uint32_t v = seen[0];
        *reinterpret_cast<uint32_t*>(item + 0x22) = v;
        *reinterpret_cast<uint32_t*>(item + 0x2a) = v;
        v = seen[1];
        *reinterpret_cast<uint32_t*>(item + 0x26) = v;
        *reinterpret_cast<uint32_t*>(item + 0x2e) = v;
        item = *reinterpret_cast<uint8_t**>(item);
        seen += 2;
    }

    c.eax = 0x7ff8;
    c.esi = 0x00852837;
    c.ecx = 0;
    c.edi = 0x008281d4;
    gp4::call_regs(0x0053e612, c);

    c.ebx = GP4_GLOBAL(uint32_t, 0x00828293) * 0x10 + 0x008282cb;
    gp4::call_regs(*reinterpret_cast<uint32_t*>(c.ebx), c);

    c.esi = 0x00852837;
    uint32_t line = GP4_GLOBAL(uint32_t, 0x0085284f);
    for (uint32_t i = 0; i != 12; ++i) {
        c.ecx = i;
        c.edi = line;
        c.edx = 0x17;
        gp4::call_regs(0x00531b34, c);
        c.ebx = *reinterpret_cast<uint16_t*>(line + 4) + 6u;
        c.eax = *reinterpret_cast<uint16_t*>(line + 6) + 4u;
        c.ebp += c.ebx;
        c.ecx += c.eax;
        gp4::call_regs(0x00531b3d, c);
        gp4::call_regs(0x00549db9, c);
        if (i == GP4_GLOBAL(uint32_t, 0x00828170)) {
            c.ecx = GP4_GLOBAL(uint32_t, 0x0081e5bc) & 0xf;
            if (c.ecx < 8) {
                c.edx = 0x17;
                gp4::call_regs(0x00531b35, c);
            }
        }
        line += 0xc;
    }
    GP4_GLOBAL(uint8_t, 0x0082fd5f) = 0xff;
    // popal restores the registers; the flags stay those of the loop's last `cmp ecx, 0xc`.
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(12u, 12u));
}
GP4_IMPL(0x00534aa0, JoyCal_Screen_PerFrameUpdateAndRunScript, "regs(ebp:u32) -> (); globals=fuzz:i32+layout=list_00549db9; gfields={0x00828293:u32{=0,1,2},0x00828170:u32[0..12],0x008282cb:u32{=0x00531b3d},0x008282db:u32{=0x00531b3d},0x008282eb:u32{=0x00531b3d},0x0085284f:ptr[0x100]:bytes,0x00831d85:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:ptr[0x14]:{0:u32{=0}}}}}}}}}}}}}},0x00852837:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:ptr[0x38]:{0:u32{=0}}}}}}}}}}}}}}}}}")

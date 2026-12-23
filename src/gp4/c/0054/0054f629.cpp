#include <gp4/gp4.h>
#include <gp4/flags.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054f629
// pushal/popal around: resets the 34-entry corner hotspot table 0x00838ec1; with a text buffer
// [0x839169] it fills one hotspot and one tooltip text (ids from 0xbec) for each corner record of
// the current track and view, up to the first record with a negative word. Only the flags change:
// those of `or edi,edi` without a buffer, else of `or ax,ax` on the terminating word
// (after gp4-decomp's note, deoka31).
void __cdecl TrackMap_BuildCornerHotspotsAndTooltipTexts(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x0054f753, c);

    c.edi = GP4_GLOBAL(uint32_t, 0x00839169);
    if (c.edi == 0u) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(c.edi));
        return;
    }
    c.ebx = 0x00838ec1u;
    c.ecx = 0xbecu;
    c.edx = (c.ecx << 2) + 0x00835846u;
    c.eax = (GP4_GLOBAL(uint32_t, 0x007ad894) << 2) + GP4_GLOBAL(uint32_t, 0x00838e94);
    c.eax = (c.eax << 2) + 0x0083916du;
    const uint8_t* src = *reinterpret_cast<const uint8_t**>(c.eax);

    for (;;) {
        const uint16_t x = *reinterpret_cast<const uint16_t*>(src);
        c.eax = (c.eax & 0xffff0000u) | x;
        if (static_cast<int16_t>(x) < 0) {
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic16(x));
            return;
        }
        uint8_t* box = reinterpret_cast<uint8_t*>(c.ebx);
        *reinterpret_cast<uint16_t*>(box + 4) = x;
        *reinterpret_cast<uint16_t*>(box + 6) = *reinterpret_cast<const uint16_t*>(src + 2);
        *reinterpret_cast<uint16_t*>(box + 8) = *reinterpret_cast<const uint16_t*>(src + 4);
        const uint16_t h = *reinterpret_cast<const uint16_t*>(src + 6);
        *reinterpret_cast<uint16_t*>(box + 0xa) = h;
        c.eax = (c.eax & 0xffff0000u) | h;
        *reinterpret_cast<uint32_t*>(box + 0xc) = c.ecx;
        box[0x10] &= 0xfe;
        src += 8;
        *reinterpret_cast<uint32_t*>(c.edx) = c.edi;

        uint8_t ch = *src++;
        const uint8_t first = ch;
        c.eax = (c.eax & 0xffff0000u) | (static_cast<uint32_t>(first) << 8) | ch;
        while (ch != 0) {
            *reinterpret_cast<uint8_t*>(c.edi++) = ch;
            ch = *src++;
        }
        ch = *src++;
        c.eax = (c.eax & 0xffffff00u) | ch;

        if (ch != 0) {
            if (first != 0) {
                *reinterpret_cast<uint8_t*>(c.edi) = 0x0a;
                c.edi += 1;
            }
            const uint32_t box_addr = c.ebx;
            const uint32_t slot = c.edx;
            c.eax &= 0xffu;
            if (GP4_GLOBAL(uint16_t, 0x007ad8ac) != 0) {
                c.ebx = 0x649u;
                const uint32_t product = c.eax * c.ebx;  // eax <= 0xff: edx of the mul is 0
                c.ebx = 0x3e8u;
                c.eax = static_cast<uint32_t>(product / c.ebx);
                c.edx = static_cast<uint32_t>(product % c.ebx);
                c.ebx &= 0xffff00ffu;
                c.esi = reinterpret_cast<uint32_t>(src);
                gp4::call_regs(0x0054dad5, c);
                c.esi = 0x375u;
                gp4::call_regs(0x0054d798, c);
            } else {
                c.ebx &= 0xffff00ffu;
                c.esi = reinterpret_cast<uint32_t>(src);
                gp4::call_regs(0x0054dad5, c);
                c.esi = 0x374u;
                gp4::call_regs(0x0054d798, c);
            }
            c.edx = slot;
            c.ebx = box_addr;

            ch = *src++;
            c.eax = (c.eax & 0xffffff00u) | ch;
            c.eax &= 0xffu;
            if (c.eax != 0u) {
                c.eax += 0xfau;
                uint8_t* out = reinterpret_cast<uint8_t*>(c.edi);
                out[0] = 0x20;
                out[1] = 3;
                out[2] = static_cast<uint8_t>(c.eax >> 8);
                out[3] = static_cast<uint8_t>(c.eax);
                out[4] = 0x20;
                c.edi += 5;
            }
            c.esi = 0x946u;
            gp4::call_regs(0x0054d798, c);
        } else {
            ch = *src++;
            c.eax = (c.eax & 0xffffff00u) | ch;
        }
        *reinterpret_cast<uint8_t*>(c.edi) = 0;
        c.edi++;
        c.ebx += 0x14u;
        c.ecx++;
        c.edx += 4u;
    }
}
GP4_IMPL(0x0054f629, TrackMap_BuildCornerHotspotsAndTooltipTexts, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x007ad894:u32{=0,1}, 0x00838e94:u32{=0,1}, 0x007ad8ac:u16{=0,1}, 0x00839169:nptr[0x800]:bytes, 0x0083916d:ptr[0x200]:u8{=0,0x41,0x7f,0xff}, 0x00839171:ptr[0x200]:u8{=0,0x41,0x7f,0xff}, 0x0083917d:ptr[0x200]:u8{=0,0x41,0x7f,0xff}, 0x00839181:ptr[0x200]:u8{=0,0x41,0x7f,0xff}, 0x00836616:ptr[0x40]:u8{=0,0x14,0x20,0x41}, 0x0083661a:ptr[0x40]:u8{=0,0x14,0x20,0x41}, 0x00837d5e:ptr[0x40]:u8{=0,0x14,0x20,0x41}}")

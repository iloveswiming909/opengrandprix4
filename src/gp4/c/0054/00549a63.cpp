#include <gp4/gp4.h>
#include <gp4/flags.h>

// Draws the position line of each of the 22 rows [0x00822280] of the lap chart. The pen is the one of
// the highlight slot whose row byte (0x00831cfd[0..5]) equals the row, else the black pen. The line
// starts at lap 0 and follows one position byte per lap (bit 7 = pit stop flag, 0xff = no position);
// where a car has dropped out, a small rectangle marks its last valid point. The pit stop branch only
// alters registers that are reloaded, so it draws nothing (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x00549a63
void __cdecl LapChartPrint_PositionLines(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    const uint8_t* cell = GP4_GLOBAL(const uint8_t*, 0x00831b61);
    GP4_GLOBAL(uint32_t, 0x00822280) = 0u;
    do {
        const uint32_t row = GP4_GLOBAL(uint32_t, 0x00822280);
        const uint8_t* highlightRows = GP4_ARRAY(const uint8_t, 0x00831cfd);
        uint32_t left = 6u;
        c.edi = 0x00831cfdu;
        while (static_cast<uint8_t>(row) != *highlightRows) {
            ++highlightRows;
            ++c.edi;
            if (--left == 0u) break;
        }
        c.ecx = left;
        uint32_t pen;
        if (left != 0u) {
            pen = *GP4_ARRAY(const uint32_t*, 0x00831d4c)[6u - left];
        } else {
            pen = GP4_GLOBAL(uint32_t, 0x00b1bf38);
        }
        c.eax = pen;
        c.esi = reinterpret_cast<uint32_t>(cell);
        const uint32_t penArgs[1] = {pen};
        gp4::call_regs_stdcall(0x00546654, c, penArgs);

        c.ebx = 0u;
        gp4::call_regs(0x00549cb5, c);
        c.eax = GP4_GLOBAL(uint32_t, 0x00822280);
        gp4::call_regs(0x00549cfb, c);
        gp4::stdcall_<0x005085e0, void>(static_cast<int32_t>(c.ebx), static_cast<int32_t>(c.eax));

        uint32_t lap = 0u;
        do {
            const uint32_t value = *cell;
            if (value != 0xffu) {
                c.eax = value & 0x7fu;
                gp4::call_regs(0x00549cfb, c);
                c.ebx = lap + 1u;
                gp4::call_regs(0x00549cb5, c);
                gp4::stdcall_<0x00508610, void>(static_cast<int32_t>(c.ebx), static_cast<int32_t>(c.eax));
            } else if (lap != 0u && cell[-1] != 0xffu) {
                c.eax = cell[-1] & 0x7fu;
                gp4::call_regs(0x00549cfb, c);
                c.ebx = lap;
                gp4::call_regs(0x00549cb5, c);
                const uint32_t halfWidth = GP4_GLOBAL(uint32_t, 0x00b1bf1c) >> 3;
                const uint32_t halfHeight = GP4_GLOBAL(uint32_t, 0x00b1bf80) >> 3;
                gp4::stdcall_<0x00508640, void>(static_cast<int32_t>(c.ebx - halfWidth),
                                                static_cast<int32_t>(c.eax - halfHeight),
                                                static_cast<int32_t>(c.ebx + halfWidth),
                                                static_cast<int32_t>(c.eax + halfHeight));
            }
            ++cell;
            ++lap;
            c.ebx = lap;
        } while (static_cast<uint16_t>(lap) != GP4_GLOBAL(uint16_t, 0x007c2e96));

        GP4_GLOBAL(uint32_t, 0x00822280) = GP4_GLOBAL(uint32_t, 0x00822280) + 1u;
    } while (GP4_GLOBAL(uint32_t, 0x00822280) != 0x16u);

    r->eax = GP4_GLOBAL(uint32_t, 0x00822280);
    r->ebx = c.ebx;
    r->ecx = c.ecx;
    r->edx = c.edx;
    r->esi = reinterpret_cast<uint32_t>(cell);
    r->edi = c.edi;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(0x16u, 0x16u));
}
GP4_IMPL(0x00549a63, LapChartPrint_PositionLines, "regs(ebx:u32, edx:u32) -> (eax, ebx, ecx, edx, esi, edi, cf, pf, af, zf, sf, of);globals=fuzz:i32+layout=gdi_007ab53c; gfields={0x007c2e96:u16{=1,2,3,5,8}, 0x00831b61:ptr[0x100]:u8{0xff,0xff,0x00,0x01,0x15,0x85,0x93}, 0x00831cfd*6/1:u8{=0,1,2,5,0x15,0xff}, 0x00831d4c*6/4:ptr[0x8]:{0:u32}, 0x00831d66:u8{=0,1}, 0x00b1bf40:u32{=0x50,0x40,0x80,1,0x100}, 0x00b1bf80:u32{=1,2,3,0x10,0x20,0x35}}")

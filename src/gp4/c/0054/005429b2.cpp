#include <gp4/gp4.h>
#include <gp4/flags.h>

#define MapLastColour GP4_GLOBAL(uint32_t, 0x008310b8)

// Reports each colour change of the track map (by sample index) to the GUI; all registers
// are preserved, the flags of the last compare are left (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x005429b2
void __cdecl DatalogGraph_RedrawTrackMapColours(gp4::Regs* r) {
    const uint8_t mode = GP4_GLOBAL(uint8_t, 0x008310b6);
    if (mode == 0) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub8(mode, 0));
        return;
    }
    gp4::stdcall_<0x004fe210, void>(0, MapLastColour);
    const uint8_t* data;
    if (GP4_GLOBAL(uint32_t, 0x008312cc) != 0xffffffffu) {
        data = GP4_GLOBAL(const uint8_t*, 0x006975cc);
    } else {
        const uint32_t background = GP4_GLOBAL(uint32_t, 0x008312d0);
        if (background == 0xffffffffu) {
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(background, 0xffffffffu));
            return;
        }
        data = GP4_GLOBAL(const uint8_t*, 0x00831383);
    }
    if (data == 0) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0));
        return;
    }
    const uint8_t* sample = data + 0x20;
    uint32_t index = 0;
    MapLastColour = 0xffffffffu;
    do {
        int32_t value = *reinterpret_cast<const uint16_t*>(sample);
        uint32_t colour;
        if (value < GP4_GLOBAL(int32_t, 0x0082fcf1) || value > GP4_GLOBAL(int32_t, 0x0082fcf5)) {
            colour = 0x1100;
        } else {
            uint32_t low = GP4_GLOBAL(uint32_t, 0x0082fcd0);
            uint32_t high = GP4_GLOBAL(uint32_t, 0x0082fcd8);
            if (low > high) {
                const uint32_t swap = low;
                low = high;
                high = swap;
            }
            if (value < static_cast<int32_t>(low) || value > static_cast<int32_t>(high))
                colour = 0x2a80;
            else
                colour = 0x43e0;
        }
        if (colour != MapLastColour) {
            gp4::Regs c = *r;
            c.eax = colour;
            gp4::call_regs(0x00531af4, c);
            MapLastColour = c.eax;
            gp4::stdcall_<0x004fe210, void>(index, GP4_GLOBAL(uint32_t, 0x00827559));
        }
        GP4_GLOBAL(uint32_t, 0x0083138b) = sample[0x19] + GP4_GLOBAL(uint32_t, 0x008310bc) + 8;
        GP4_GLOBAL(uint32_t, 0x0083138f) = 0x188 - sample[0x1a];
        sample += 0x1b;
        ++index;
    } while (index < GP4_GLOBAL(uint32_t, 0x008312db));
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(index, GP4_GLOBAL(uint32_t, 0x008312db)));
}
GP4_IMPL(0x005429b2, DatalogGraph_RedrawTrackMapColours, "regs() -> (cf, pf, af, zf, sf, of); globals=fuzz:i32; gfields={0x008310b6:u8{=0,1,1,1}, 0x008312cc:u32{=0xffffffff,0,3}, 0x008312d0:u32{=0xffffffff,0,3}, 0x006975cc:nptr[0x200]:bytes, 0x00831383:nptr[0x200]:bytes, 0x0082fcf1:i32{=0,0x4000}, 0x0082fcf5:i32{=0x8000,0xffff}, 0x0082fcd0:u32{=0x2000,0x6000,0xa000}, 0x0082fcd8:u32{=0x3000,0x7000,0xc000}, 0x008312db:u32[0..12], 0x00abbc8c:f32{=1.0}, 0x00b2dd0c:ptr[0x40]:bytes, 0x00b427e8:ptr[0x300]:{0x30:u32{=0xb}, 0x2ac:f32{=0.0,10000.0,30000.0}, 0x2b0:f32{=40000.0,65000.0,20000.0}, 0x2c4:f32{=10000.0,35000.0,50000.0}, 0x2c8:f32{=30000.0,15000.0,60000.0}}}")

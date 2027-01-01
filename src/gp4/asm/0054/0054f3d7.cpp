#include <gp4/gp4.h>
#include <gp4/flags.h>

// Big map view slider (keyed by edx): 2, 3 and a drag (4, only with flag 4 at esi+0x1e) set the value
// from the mouse X position, rounded, optionally snapped to the step, clamped; a change redraws the
// screen. 5 and 6 release the captured item. edx ends as 0 on every path.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054f3d7
void __cdecl TrackMapBig_ViewSliderFromMouseX_Handler(gp4::Regs* r) {
    const uint32_t code = r->edx;
    if (code != 2u && code != 3u) {
        if (code == 4u) {
            const uint8_t flags = GP4_FIELD(uint8_t, r->esi, 0x1e);
            if ((flags & 4u) == 0) {
                r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(static_cast<uint8_t>(flags & 4u)));
                r->edx = 0;
                return;
            }
        } else {
            uint32_t against = 6u;
            if (code == 1u) {
                against = 1u;
            } else if (code == 5u) {
                against = 5u;
                GP4_GLOBAL(uint32_t, 0x0082fd88) = 0;
            } else if (code == 6u) {
                GP4_GLOBAL(uint32_t, 0x0082fd88) = 0;
            }
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(code, against));
            r->edx = 0;
            return;
        }
    }

    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    if (code == 4u) {
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(4u));
    } else {
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(code, code));
    }
    gp4::call_regs(0x0053daa6, c);

    const uint32_t left = GP4_FIELD(uint16_t, c.esi, 4);
    c.ebp = left;
    const int32_t mouse = GP4_GLOBAL(int32_t, 0x0082fd94);
    uint32_t offset = static_cast<uint32_t>(mouse) - left;
    if (mouse < static_cast<int32_t>(left)) {
        offset = 0;
    }
    const uint32_t range = GP4_FIELD(uint32_t, c.esi, 0x2e) - GP4_FIELD(uint32_t, c.esi, 0x2a);
    const uint32_t width = static_cast<uint32_t>(GP4_FIELD(uint16_t, c.esi, 8)) - left;
    const uint64_t product = static_cast<uint64_t>(offset) * range + (width >> 1);
    uint32_t value;
    if (width <= static_cast<uint32_t>(product >> 32)) {
        value = width;
    } else {
        uint32_t rem;
        value = gp4::div64(product, width, &rem);
    }
    c.ecx = width;
    c.ebx = width >> 1;
    value += GP4_FIELD(uint32_t, c.esi, 0x2a);
    if (GP4_FIELD(uint8_t, c.esi, 0x1e) & 8u) {
        const int32_t diff = static_cast<int32_t>(value - GP4_FIELD(uint32_t, c.esi, 0x22));
        const int32_t step = GP4_FIELD(int32_t, c.esi, 0x32);
        c.ebx = static_cast<uint32_t>(step);
        int32_t steps = 0;
        if (step != 0) {
            int32_t rem;
            steps = gp4::idiv64(static_cast<int64_t>(diff), step, &rem);
        }
        value = static_cast<uint32_t>(steps) * static_cast<uint32_t>(step) + GP4_FIELD(uint32_t, c.esi, 0x22);
    }
    if (static_cast<int32_t>(value) < GP4_FIELD(int32_t, c.esi, 0x22)) {
        value = GP4_FIELD(uint32_t, c.esi, 0x22);
    }
    if (static_cast<int32_t>(value) > GP4_FIELD(int32_t, c.esi, 0x26)) {
        value = GP4_FIELD(uint32_t, c.esi, 0x26);
    }
    c.eax = value;
    c.edx = value;
    c.ebx = GP4_FIELD(uint32_t, c.esi, 0xe);
    gp4::call_regs(0x00539944, c);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, c.edx));
    if (c.eax != c.edx) {
        c.eax = c.edx;
        gp4::call_regs(0x00539a13, c);
        gp4::call_regs(0x0054f54b, c);
        const uint32_t scaled = GP4_GLOBAL(uint32_t, 0x007ad894) << 2;
        const uint32_t view = GP4_GLOBAL(uint32_t, 0x00838e94);
        const uint32_t sum = scaled + view;
        c.eax = sum + 0x27au;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(sum, 0x27au));
        gp4::call_regs(0x0053e626, c);
        gp4::call_regs(0x00527f81, c);
        gp4::call_regs(0x0053cd0f, c);
        gp4::call_regs(0x00549d12, c);
    }
    c.edx = 0u;
    *r = c;
}
GP4_IMPL(0x0054f3d7, TrackMapBig_ViewSliderFromMouseX_Handler, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32{=2,3,4,2,3,4,1,0,5,6,2,3}, esi:ptr[0x40]:{4:u16[0..40], 8:u16[0..300], 0xd:u8{=0,1,2}, 0xe:u32, 0x1e:u8{=0,4,8,12}, 0x22:i32[-10..10], 0x26:i32[0..100], 0x2a:i32[-10..10], 0x2e:i32[0..100], 0x32:i32[0..7]}, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x53daa6+0x539944+0x539a13+0x54f54b+0x53e626+0x527f81+0x53cd0f+0x549d12; gfields={0x007ad894:u32[0..24], 0x00838e94:u32[0..60], 0x0082fd94:i32[-50..400]}")

#include <gp4/gp4.h>
#include <gp4/flags.h>

// "Simple" / "Custom" radio items of the Quicklaps driver selection; message in edx, item in esi.
// (after gp4-decomp's note, deoka31)
// FUNCTION: GP4 0x00529b70
void __cdecl QuicklapsDrvSel_SimpleCustomRadio_Handler(gp4::Regs* r) {
    const uint32_t message = r->edx;
    const uint32_t item = r->esi;

    if (message == 1u) {
        gp4::call_regs(0x00529bf5, *r);
        gp4::call_regs(0x00529c64, *r);
        GP4_FIELD(uint8_t, item, 0x1f) = static_cast<uint8_t>(GP4_FIELD(uint8_t, item, 0x1f) & 0x7fu);
        gp4::call_regs(0x00539944, *r);
        r->eax &= 0x80u;
        const uint32_t wanted = GP4_FIELD(uint32_t, r->esi, 0x26);
        uint32_t arith = gp4::flags::sub32(r->eax, wanted);
        if (r->eax == wanted) {
            const uint8_t set = static_cast<uint8_t>(GP4_FIELD(uint8_t, r->esi, 0x1f) | 0x80u);
            GP4_FIELD(uint8_t, r->esi, 0x1f) = set;
            arith = gp4::flags::logic8(set);
        }
        r->eflags = gp4::flags::merge(r->eflags, arith);
    } else if (message == 2u) {
        r->eax = GP4_GLOBAL(uint8_t, 0x0081d22a) & 0x80u;
        const uint32_t wanted = GP4_FIELD(uint32_t, item, 0x26);
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(r->eax, wanted));
        if (r->eax != wanted) {
            r->eax = GP4_GLOBAL(uint8_t, 0x0081d22a) & 0x7fu;
            r->eax |= wanted;
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->eax));
            gp4::call_regs(0x00539a13, *r);
            gp4::call_regs(0x00529bf5, *r);
            gp4::call_regs(0x00529c64, *r);
            gp4::call_regs(0x00527f81, *r);
            gp4::call_regs(0x0053cd0f, *r);
            gp4::call_regs(0x00549d12, *r);
        }
    } else if (message == 5u) {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(message, 5u));
        GP4_GLOBAL(uint32_t, 0x0082fd88) = 0u;
    } else {
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(message, 6u));
        if (message == 6u) {
            GP4_GLOBAL(uint32_t, 0x0082fd88) = 0u;
        }
    }
    r->edx = 0u;
}
GP4_IMPL(0x00529b70, QuicklapsDrvSel_SimpleCustomRadio_Handler, "regs(eax:u32, ebx:ptr[8]:bytes, ecx:u32, edx:u32{0,1,1,2,2,5,6,7}, esi:ptr[0x40]:{0x1f:u8,0x26:u32{=0,0x80}}, edi:ptr[8]:bytes, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=anim_0052822a+slots_005388ed+cells_00527eae+slot8_005388ba+surfcopy_00549d55+frame_0082fd70+sel_00529bf5; wall=1800; gfields={0x0082fd61:u8{=2}, 0x0082fd60:u8{=0}, 0x0082fd34:ptr[0x30]:{0:ptr[0x30]:{0x16:u32{=0x52bca4,0x54e232,0x52bebb}, 0:ptr[0x30]:{0x16:u32{=0x52bca4,0x54e232,0x52bebb}, 0:ptr[0x30]:{0x16:u32{=0x52bca4,0x54e232,0x52bebb}}}}}, 0x0082fd52:u32{=1,2,3}, 0x00aa2d38:u32{=0,0x667108},0x007a8e0f:u8{=0xff,0xff,0,1,0xfe}, 0x0081d229:u8{=0,1,5,0x10,0x15,0x16,0x17,0x18,0x20,0xff}, 0x0081d22a:u8{=0,0x80,1,0x81}}")

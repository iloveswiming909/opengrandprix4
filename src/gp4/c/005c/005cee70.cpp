#include <gp4/gp4.h>
#include <gp4/flags.h>

// Runs 0x005d1fe0 with the stack argument on each of the four objects at +0xd0..+0xdc that is set.
// Leaves eax/ecx/edx/flags as the last callee or test left them (the last flag writer is `dec edi`,
// which keeps the carry of the preceding `add esi, 4`).
// FUNCTION: GP4 0x005cee70
void __cdecl FUN_005cee70(gp4::Regs* r, int32_t arg0) {
    uint32_t slot_address = r->ecx + 0xd0;
    for (uint32_t i = 4; i != 0; --i) {
        uint32_t object = *reinterpret_cast<const uint32_t*>(slot_address);
        r->ecx = object;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(object));
        if (object != 0) {
            gp4::Regs c = *r;
            const uint32_t args[1] = {static_cast<uint32_t>(arg0)};
            gp4::call_regs_stdcall(0x005d1fe0, c, args);
            r->eax = c.eax;
            r->ecx = c.ecx;
            r->edx = c.edx;
            r->eflags = c.eflags;
        }
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(slot_address, 4));
        slot_address += 4;
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::dec32(i, r->eflags));
    }
}
GP4_IMPL(0x005cee70, FUN_005cee70, "regs(eax:u32, ecx:ptr[0x100]:{0xd0*4/4:nptr[0x20]:{0xc:u32{=0}}}, arg0:i32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); pop=4")

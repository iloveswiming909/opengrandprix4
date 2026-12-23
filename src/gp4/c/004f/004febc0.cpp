#include <gp4/gp4.h>
#include <gp4/flags.h>

#pragma pack(push, 1)
struct Unknown_004febc0 {
    uint32_t used;
    uint32_t Unknown04;
    uint8_t text[0x40];
};
#pragma pack(pop)

// For fewer than 16 records, hands the text of each used record to FUN_005b4620 with id 0xda4, the
// record index and 2. Callers read the flags of the last compare.
// FUNCTION: GP4 0x004febc0
void __cdecl FUN_004febc0(gp4::Regs* r, uint32_t count, Unknown_004febc0* records) {
    uint32_t flags;
    if (count >= 0x10) {
        flags = gp4::flags::sub32(count, 0x10);
    } else if (count == 0) {
        flags = gp4::flags::logic32(count);
    } else {
        gp4::Regs c = *r;
        uint32_t index = 0;
        do {
            if (records->used != 0) {
                c.eax = (uint32_t)records->text;
                const uint32_t args[4] = {0xda4, index, 2, (uint32_t)records->text};
                gp4::call_regs_cdecl(0x005b4620, c, args);
            }
            ++index;
            ++records;
        } while (index < count);
        flags = gp4::flags::sub32(index, count);
    }
    r->eflags = gp4::flags::merge(r->eflags, flags);
}
GP4_IMPL(0x004febc0, FUN_004febc0, "regs(arg0:u32[0..18], arg1:ptr[0x480]:{0*16/0x48:u32{=0,1}}) -> (cf, pf, af, zf, sf, of); pop=8")

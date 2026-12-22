#include <gp4/gp4.h>
#include <gp4/flags.h>

// Hand-written pushal/popal routine like 0x0050d0fa (ebx = a record, edi = destination). Each source byte (minus
// 0x12) is translated through the table at 0x00948b70 (or replaced by the override byte at 0x00948b5f) and the
// result byte, replicated four times, is stored at 8 rows 0x100 bytes apart.
static __declspec(noinline) uint32_t LoadWord(const uint16_t* base, uint32_t index) {
    return base[index];
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050d178
void __cdecl TyreMarks_NearRow_FillBasePattern_EBX_EDI(gp4::Regs* r) {
    using namespace gp4::flags;
    const uint32_t entry = LoadWord(GP4_ARRAY(const uint16_t, 0x009e1b20), 0x34d);
    if (entry == 0xffffu) {
        r->eflags = merge(r->eflags, sub32(entry, 0xffffu));
        return;
    }
    uint8_t* tables = GP4_ARRAY(uint8_t, 0x006975ec);
    uint8_t* record = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(r->ebx));
    const uint32_t select = (static_cast<uint32_t>(GP4_FIELD(uint16_t, record, 0x1a)) ^ 0x3fu) & 0x3fu;
    uint32_t source = GP4_FIELD(uint32_t, tables, entry) + (select << 10);
    uint32_t* dest = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(r->edi));
    const uint8_t* xlat = GP4_ARRAY(const uint8_t, 0x00948b70);
    uint32_t last = 0;
    for (int row = 0; row < 4; row++) {
        const uint8_t* src = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(source));
        for (int k = 0; k < 0x40; k++) {
            uint32_t v = xlat[static_cast<uint8_t>(src[k] - 0x12)];
            if (GP4_ARRAY(uint8_t, 0x00948b5f)[0] != 0) v = GP4_ARRAY(uint8_t, 0x00948b5f)[0];
            v = (v << 24) | (v << 16) | (v << 8) | v;
            for (int m = 0; m < 8; m++) dest[k + m * 0x40] = v;
        }
        dest += 0x200;
        last = source;
        source += 0x100;
    }
    r->eflags = merge(r->eflags, dec32(1u, add32(last, 0x100u)));
}
GP4_IMPL(0x0050d178, TyreMarks_NearRow_FillBasePattern_EBX_EDI, "regs(ebx:ptr[0x20], edi:ptr[0x2010]) -> (cf, pf, af, zf, sf, of); gfields={0x00948b5f:u8{=0,5}, 0x009e21ba:u16{=0,4,0xffff}, 0x006975ec*2/4:ptr[0x10000]:bytes}")

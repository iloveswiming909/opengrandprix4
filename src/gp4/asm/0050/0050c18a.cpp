#include <gp4/gp4.h>
#include <gp4/flags.h>

// Sector state records (10 bytes each): +6 first and +8 last entry of the chain of tyre mark
// lines. Entries are 8 bytes (+0 line, +6 next index).
static __forceinline void TrimSectorChain(const uint8_t* seg) {
    uint8_t* st = &GP4_GLOBAL(uint8_t, 0x00675a82) + *(const uint16_t*)(seg + 0x7a) * 10u;
    uint32_t idx = *(uint16_t*)(st + 6);
    if (idx == 0) return;
    for (;;) {
        if (static_cast<int32_t>(idx - 2000) >= 0) {
            *(uint16_t*)(st + 6) = static_cast<uint16_t>(idx - 2000);
            *(uint16_t*)(st + 8) = static_cast<uint16_t>(*(uint16_t*)(st + 8) - 2000);
            return;
        }
        if (static_cast<uint16_t>(idx) == *(uint16_t*)(st + 8)) break;
        idx = *(uint16_t*)(&GP4_GLOBAL(uint8_t, 0x00679d42) + idx * 8);
        if (static_cast<int16_t>(idx) > *(int16_t*)(st + 8)) break;
    }
    *(uint16_t*)(st + 6) = 0;
    *(uint16_t*)(st + 8) = 0;
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0050c18a
void __cdecl TyreMarkList_AppendLineToSeg_EAX_EDI_CF(gp4::Regs* r) {
    // All registers are preserved (pushal/popal); CF=1 means the list was full and the line was not
    // added (after gp4-decomp's note, deoka31).
    const uint8_t* seg = (const uint8_t*)r->edi;
    const uint32_t line = r->eax;
    uint8_t* st = &GP4_GLOBAL(uint8_t, 0x00675a82) + *(const uint16_t*)(seg + 0x7a) * 10u;
    uint8_t* entry = &GP4_GLOBAL(uint8_t, 0x00679d3c) + GP4_GLOBAL(uint32_t, 0x0066d8d0) * 8;
    if (entry >= &GP4_GLOBAL(uint8_t, 0x0068d5b4)) {
        GP4_GLOBAL(uint32_t, 0x0066d8d0) = 8000;
        const uint8_t* rec = &GP4_GLOBAL(uint8_t, 0x008943a0);
        do {
            TrimSectorChain(rec);
            rec += 0x160;
        } while (rec < (const uint8_t*)GP4_GLOBAL(uint32_t, 0x00866ecc));
        rec = (const uint8_t*)GP4_GLOBAL(uint32_t, 0x00891500);
        do {
            TrimSectorChain(rec);
            rec += 0x160;
        } while (rec < (const uint8_t*)GP4_GLOBAL(uint32_t, 0x00866ef8));
        uint8_t* dst = &GP4_GLOBAL(uint8_t, 0x00679d3c);
        uint32_t* to = (uint32_t*)dst;
        const uint32_t* from = (const uint32_t*)(dst + 2000 * 8);
        for (uint32_t n = 64000 / 4; n != 0; n--) *to++ = *from++;
        for (uint32_t i = 0; i < 8000; i++) {
            uint16_t* next = (uint16_t*)(&GP4_GLOBAL(uint8_t, 0x00679d42) + i * 8);
            *next = static_cast<uint16_t>(*next - 2000);
        }
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::inc32(7999, 1u));
        return;
    }
    const uint16_t index = static_cast<uint16_t>(
        static_cast<uint32_t>(entry - &GP4_GLOBAL(uint8_t, 0x00679d3c)) >> 3);
    if (*(uint16_t*)(st + 6) == 0) {
        *(uint16_t*)(st + 6) = index;
        *(uint16_t*)(st + 8) = index;
    } else {
        const uint32_t last = *(uint16_t*)(st + 8);
        *(uint16_t*)(&GP4_GLOBAL(uint8_t, 0x00679d42) + last * 8) = index;
        *(uint16_t*)(st + 8) = index;
    }
    GP4_GLOBAL(uint16_t, 0x00965a28) = index;
    *(uint32_t*)entry = line;
    const uint32_t count = GP4_GLOBAL(uint32_t, 0x0066d8d0);
    GP4_GLOBAL(uint32_t, 0x0066d8d0) = count + 1;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::inc32(count, 0u));
}
GP4_IMPL(0x0050c18a, TyreMarkList_AppendLineToSeg_EAX_EDI_CF, "regs(eax:u32, edi:ptr[0x82]:{0x7a:u16{=0,1,2,3}}) -> (eax, cf); wall=3600; gfields={0x0066d8d0:u32{=0,1,7,100,500,1000,5000,9000,9997,9998,9999,10000}, 0x00866ecc:u32{=0x008943a0,0x00894500,0x00894660}, 0x00891500:u32{=0x008943a0,0x00894500}, 0x00866ef8:u32{=0x008943a0,0x00894500,0x00894660}, 0x0089441a*4/0x160:u16{=0,1,2,3}, 0x00675a88*4/10:u16{=0,1,3,5,2000,2003,9000}, 0x00675a8a*4/10:u16{=1,3,5,2000,2003,9000}, 0x00679d4a:u16{=3,5,2001}, 0x00679d5a:u16{=5,2004,32768}, 0x00679d6a:u16{=2000,9000,32768}}")

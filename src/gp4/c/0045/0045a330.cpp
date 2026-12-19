#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Parser_0045a330 {
    uint8_t Unknown00[8];
    uint32_t Cursor08;
    uint8_t Unknown0c[4];
    uint8_t Flag10;
    uint8_t Flag11;
};
#pragma pack(pop)

static uint32_t StrLen(uint32_t p) {
    const char* s = reinterpret_cast<const char*>(static_cast<uintptr_t>(p));
    uint32_t n = 0;
    while (s[n] != 0) ++n;
    return n;
}

// Token reader over a keyword table of 60 strings at 0x0063ef90. With both flags set the cursor walks a
// stream of table indexes (a -1 index or a '*' entry is not consumed and yields -1); otherwise the longest
// table string that prefixes the text at the cursor is matched with the CRT strncmp (0x005dbc90) and
// consumed. Returns the index (or -1); ecx and edx keep the leftovers callers read.
// FUNCTION: GP4 0x0045a330
void __cdecl FUN_0045a330(gp4::Regs* r) {
    Parser_0045a330* self = reinterpret_cast<Parser_0045a330*>(static_cast<uintptr_t>(r->ecx));
    const uint32_t* table = GP4_ARRAY(const uint32_t, 0x0063ef90);
    uint32_t ecx = r->ecx;
    uint32_t edx = r->edx;
    if (self->Flag11 != 0 && self->Flag10 != 0) {
        uint32_t cur = self->Cursor08;
        uint32_t idx = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(cur));
        ecx = cur + 4;
        self->Cursor08 = ecx;
        if (idx != 0xffffffffu) {
            edx = table[idx];
            if (*reinterpret_cast<const char*>(static_cast<uintptr_t>(edx)) != '*') {
                r->eax = idx;
                r->ecx = ecx;
                r->edx = edx;
                return;
            }
        }
        self->Cursor08 = ecx - 4;
        r->eax = 0xffffffffu;
        r->ecx = ecx - 4;
        r->edx = edx;
        return;
    }
    uint32_t best = 0xffffffffu;
    uint32_t eax = r->eax;
    for (uint32_t i = 0; i < 0x3c; ++i) {
        edx = table[i];
        ecx = StrLen(edx);
        const uint32_t args[3] = {self->Cursor08, edx, ecx};
        gp4::Regs c = *r;
        c.eax = self->Cursor08;
        c.ecx = ecx;
        c.edx = edx;
        c.st_in = 0;
        c.st_out = 0;
        gp4::call_regs_cdecl(0x005dbc90, c, args);
        eax = c.eax;
        ecx = c.ecx;
        edx = c.edx;
        if (eax == 0) {
            if (best != 0xffffffffu) {
                edx = StrLen(table[best]);
                ecx = StrLen(table[i]);
                if (ecx <= edx) continue;
            }
            best = i;
        }
    }
    if (best != 0xffffffffu) {
        ecx = StrLen(table[best]);
        self->Cursor08 += ecx;
    }
    r->eax = best;
    r->ecx = ecx;
    r->edx = edx;
}
GP4_IMPL(0x0045a330, FUN_0045a330, "regs(ecx:ptr[0x20]:{8:ptr[0x40]:u32{=0xffffffff,0,1,5,59}, 0x10:u8{=0,1}, 0x11:u8{=0,1}}, edx:u32) -> (eax, ecx, edx)")

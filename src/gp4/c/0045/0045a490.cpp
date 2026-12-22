#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Parser_0045a490 {
    uint8_t Unknown00[8];
    const char* Cursor08;
    uint8_t Unknown0C[4];
    uint8_t Flag10;
    uint8_t Unknown11;
    char Token12[1];
};
#pragma pack(pop)

// The library calls leave their working edx behind and callers read it, so they go through call_regs.
static const char* findChar(gp4::Regs& c, const char* s, int ch) {
    const uint32_t args[2] = {(uint32_t)(uintptr_t)s, (uint32_t)ch};
    gp4::call_regs_cdecl(0x005db7d0, c, args);
    return reinterpret_cast<const char*>(c.eax);
}

static void copyN(gp4::Regs& c, char* dst, const char* src, int n) {
    const uint32_t args[3] = {(uint32_t)(uintptr_t)dst, (uint32_t)(uintptr_t)src, (uint32_t)n};
    gp4::call_regs_cdecl(0x005dba30, c, args);
}

// Reads one text token at the parser cursor into Token12: a quoted string, or text up to the nearest
// ',' or ';'. Then (unless the flag is 1) advances the cursor past the next ',' or ';'.
// FUNCTION: GP4 0x0045a490
void __cdecl TextParser_ReadToken(gp4::Regs* r) {
    Parser_0045a490* self = reinterpret_cast<Parser_0045a490*>(r->ecx);
    gp4::Regs c = *r;
    const char* p = self->Cursor08;
    const char* end;
    if (*p == '"') {
        const char* q = findChar(c, p + 1, 0x22);
        const int n = (int)(q - p);
        c.edx = (uint32_t)(uintptr_t)self->Token12;
        copyN(c, self->Token12, p + 1, n - 1);
        self->Token12[n - 1] = 0;
        end = q + 1;
    } else {
        const char* comma = findChar(c, p + 1, 0x2c);
        const char* semi = findChar(c, self->Cursor08 + 1, 0x3b);
        if (comma != 0 && (semi == 0 || comma < semi)) {
            end = comma;
        } else {
            end = semi;
        }
        if (end == 0) {
            self->Token12[0] = 0;
            r->edx = c.edx;
            return;
        }
        const int n = (int)(end - self->Cursor08);
        copyN(c, self->Token12, self->Cursor08, n);
        self->Token12[n] = 0;
    }
    self->Cursor08 = end;
    if (self->Flag10 == 1) {
        r->edx = c.edx;
        return;
    }
    c.edx = (uint32_t)(uintptr_t)end;
    const char* comma = findChar(c, end, 0x2c);
    const char* semi = findChar(c, self->Cursor08, 0x3b);
    if (comma == 0) {
        if (semi != 0) {
            self->Cursor08 = semi;
        }
    } else if (semi == 0 || comma < semi) {
        self->Cursor08 = comma;
    } else {
        self->Cursor08 = semi;
    }
    self->Cursor08 = self->Cursor08 + 1;
    r->edx = c.edx;
}
GP4_IMPL(0x0045a490, TextParser_ReadToken, "regs(ecx:ptr[0x100]:{8:ptr[0x40]:u8{0x2c,0x3b,0x31,0x22,0x2e,0x41}, 0x10:u8{0,1,2}}, edx:u32) -> (edx)")

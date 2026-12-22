#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Parser_0045a580 {
    uint8_t Unknown00[8];
    const char* Cursor08;
    uint8_t Unknown0c[4];
    uint8_t Flag10;
    uint8_t Flag11;
};
#pragma pack(pop)

// Skips the rest of the current line and any run of line breaks (one \n and one \r each).
static void SkipLineBreaks(Parser_0045a580* self) {
    if (self->Flag10 != 0) return;
    while (*self->Cursor08 != '\n' && *self->Cursor08 != '\r') {
        self->Cursor08++;
    }
    uint8_t seen[2] = {0, 0};
    for (;;) {
        char c = *self->Cursor08;
        if (c == '\n') {
            if (seen[0]) break;
        } else if (c == '\r') {
            if (seen[1]) break;
        } else {
            break;
        }
        seen[c != '\n'] = 1;
        self->Cursor08++;
    }
}

// Reads a keyword token with the tokenizer 0x0045a330, skipping line breaks before and after it.
// FUNCTION: GP4 0x0045a580
int __fastcall TextParser_ReadKeyword(Parser_0045a580* self, void* /*edx*/) {
    SkipLineBreaks(self);
    int tok = gp4::thiscall_<0x0045a330, int>(self);
    SkipLineBreaks(self);
    return tok;
}
GP4_IMPL(0x0045a580, TextParser_ReadKeyword, "thiscall(ptr[0x20]:{8:ptr[0x40]:{0:u32{=0xffffffff,0,1,5,59}, 4:u32{=0x0a0d0a41,0x0d0a0a0a,0x41410a0d}, 8:u32{=0x0a0a0a0a}}, 0x10:u8{=0,1}, 0x11:u8{=0,1}}) -> i32")

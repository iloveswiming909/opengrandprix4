#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Parser_0045a230 {
    uint8_t Unknown00[8];
    const char* Cursor08;
    uint8_t Unknown0C[4];
    uint8_t Flag10;
};
#pragma pack(pop)

// Reads the next token: a raw dword when the flag at +0x10 is set, else calls the char reader on the
// cursor and advances it past the next ',' or ';'.
// FUNCTION: GP4 0x0045a230
uint32_t __fastcall FUN_0045a230(Parser_0045a230* self, void* /*edx*/) {
    if (self->Flag10 != 0) {
        const uint32_t* p = (const uint32_t*)self->Cursor08;
        uint32_t v = *p;
        self->Cursor08 = (const char*)(p + 1);
        return v;
    }
    uint32_t result = gp4::cdecl_<0x005dc0b2, uint32_t>(self->Cursor08);
    if (self->Flag10 == 1) {
        return result;
    }
    const char* comma = gp4::cdecl_<0x005db7d0, const char*>(self->Cursor08, 0x2c);
    const char* semi = gp4::cdecl_<0x005db7d0, const char*>(self->Cursor08, 0x3b);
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
    return result;
}
GP4_IMPL(0x0045a230, FUN_0045a230, "thiscall(ptr[0x20]:{8:ptr[0x40]:u8{0x2c,0x3b,0x41,0x00}, 0x10:u8{0,1,2}}) -> u32")

#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Parser_0045a3f0 {
    uint8_t Unknown00[8];
    const uint8_t* Cursor08;
    uint8_t Unknown0C[4];
    uint8_t Flag10;
};
#pragma pack(pop)

// Reads one float from the parser. Binary mode (flag at +0x10 set): takes the next 4 bytes at the cursor.
// Text mode: parses a number with the CRT atof, then (unless the flag is 1) moves the cursor to the
// nearest ',' or ';' and one past it.
// FUNCTION: GP4 0x0045a3f0
float __fastcall FUN_0045a3f0(Parser_0045a3f0* self) {
    if (self->Flag10 != 0) {
        const float v = *reinterpret_cast<const float*>(self->Cursor08);
        self->Cursor08 = self->Cursor08 + 4;
        return v;
    }
    const float result = gp4::x87::to_f32(gp4::cdecl_<0x005dc0bd, double>(self->Cursor08));
    if (self->Flag10 == 1) {
        return result;
    }
    const uint8_t* comma = gp4::cdecl_<0x005db7d0, const uint8_t*>(self->Cursor08, 0x2c);
    const uint8_t* semi = gp4::cdecl_<0x005db7d0, const uint8_t*>(self->Cursor08, 0x3b);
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
GP4_IMPL(0x0045a3f0, FUN_0045a3f0, "thiscall(ptr[0x20]:{8:ptr[0x40]:u8{0x2c,0x3b,0x31,0x2e,0x00}, 0x10:u8{0,1,2}}) -> f32")

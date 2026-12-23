#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005af300 {
    uint8_t Unknown00[0x30];
    uint32_t Stream30;
};
#pragma pack(pop)

// Searches the stream at +0x30 for `name`, 0x80 bytes at a time with a 0x40-byte overlap, and
// returns the stream position of the match, or -1 once a read returns nothing. A first argument
// of 1 rewinds the stream before the search.
// FUNCTION: GP4 0x005af300
int __fastcall FUN_005af300(Unknown_005af300* self, void* /*edx*/, char rewind, const char* name) {
    char block[0x80];
    if (rewind == 1) {
        gp4::cdecl_<0x004d4720, int>(self->Stream30, 0, 0);
    }
    char atEnd = 0;
    char* found;
    for (;;) {
        if (gp4::cdecl_<0x004d4790, uint32_t>(self->Stream30, block, 0x80) < 1) {
            atEnd = 1;
        }
        found = gp4::cdecl_<0x005db400, char*>(block, name);
        if (found != 0) {
            break;
        }
        gp4::cdecl_<0x004d4720, int>(self->Stream30, -0x40, 1);
        if (atEnd) {
            return -1;
        }
    }
    return gp4::cdecl_<0x004d4770, int>(self->Stream30) + (found - block) - 0x80;
}
GP4_IMPL(0x005af300, FUN_005af300, "thiscall(ptr[0x40]:{0x30:u32{=0x9edc80}}, i32{=0,1,2}, ptr[0x10]:{0:u8{=0x71,0x7a}, 1:u8{=0x71,0x7a,0}}) -> i32; gfields={0x009edc80:ptr[0x400]:{0*64/2:u8{=0x71,0x7a}, 1*64/2:u8{=0x6a,0}}, 0x009edc84:u32{=0x80,0x100,0x200}, 0x009edc8c:u32{=0x9,0x109}, 0x009edc90:u32{=0,1,2}, 0x009edc98:u32{=0x1000}}")

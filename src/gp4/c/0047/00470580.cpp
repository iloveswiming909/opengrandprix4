#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00470580 {
    uint8_t Unknown000[0xa5a];
    uint32_t Clear0a5a[5];                 // +0xa5a .. +0xa6d, cleared on every change
    uint8_t Unknown0a6e[0xc44 - 0xa6e];
    int32_t Char0c44;
    int32_t Digit0c48;
    int32_t Digit0c4c;
};
#pragma pack(pop)

// Remembers a new (char, digit, digit) triple at +0xc44/+0xc48/+0xc4c, clears the flag block at
// +0xa5a and sets one flag byte per non-blank digit: (value - '0') % 10 into the blocks at
// +0xa5a and +0xa64. Returns the last value computed (the quotient of the last digit, else the
// first digit argument).
// FUNCTION: GP4 0x00470580
int32_t __fastcall FUN_00470580(Unknown_00470580* self, void* /*edx*/, int32_t first, int32_t second,
                                int32_t third) {
    int32_t result = second;
    if (self->Digit0c48 != second || self->Digit0c4c != third) {
        self->Digit0c48 = second;
        self->Char0c44 = first;
        self->Digit0c4c = third;
        for (int i = 0; i < 5; i++) self->Clear0a5a[i] = 0;
        result = self->Char0c44;
        if (result != -1) {
            uint8_t* bytes = (uint8_t*)self;
            if ((char)result != ' ') {
                int32_t v = self->Digit0c48 - 0x30;
                result = v / 10;
                bytes[0xa5a + v % 10] = 1;
            }
            if ((char)self->Digit0c4c != ' ') {
                int32_t v = self->Digit0c4c - 0x30;
                result = v / 10;
                bytes[0xa64 + v % 10] = 1;
            }
        }
    }
    return result;
}
GP4_IMPL(0x00470580, FUN_00470580, "thiscall(ptr[0xc60]:{0xc44:i32{=-1,0x20,0x30,0x31,0x39,0x41}, 0xc48:i32{=0x20,0x30,0x35,0x39,0x41,-1}, 0xc4c:i32{=0x20,0x30,0x35,0x39,0x41,-1}}, i32{=-1,0x20,0x30,0x31,0x39}, i32{=0x20,0x30,0x35,0x39,0x41,-1}, i32{=0x20,0x30,0x35,0x39,0x41,-1}) -> i32")

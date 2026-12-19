#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004704c0 {
    uint8_t Unknown000[0x9cb];
    uint8_t Flags9cb[0x15];                // +0x9cb .. +0x9df, cleared on every change
    uint8_t Unknown9e0[0xc34 - 0x9e0];
    int32_t Value0c34;
    int32_t Char0c38;
    int32_t Digit0c3c;
    int32_t Digit0c40;
};
#pragma pack(pop)

// Remembers a new (value, char, digit, digit) set at +0xc34..+0xc40 when the two digits change,
// clears the flag block at +0x9cb and sets one flag byte per non-blank digit: (digit - '0') % 10
// into the blocks at +0x9cc and +0x9d6; '1' as the char sets flag +0x9cb.
// FUNCTION: GP4 0x004704c0
void __fastcall FUN_004704c0(Unknown_004704c0* self, void* /*edx*/, int32_t value, int32_t ch, int32_t digitA, int32_t digitB) {
    if (self->Digit0c3c == digitA && self->Digit0c40 == digitB) {
        return;
    }
    self->Digit0c3c = digitA;
    self->Char0c38 = ch;
    self->Digit0c40 = digitB;
    self->Value0c34 = value;
    for (int i = 0; i < 0x15; i++) {
        self->Flags9cb[i] = 0;
    }
    if (value == -1) {
        return;
    }
    if ((char)self->Char0c38 == '1') {
        self->Flags9cb[0] = 1;
    }
    if ((char)self->Digit0c3c != ' ') {
        int32_t v = self->Digit0c3c - 0x30;
        self->Flags9cb[1 + v % 10] = 1;
    }
    if ((char)self->Digit0c40 != ' ') {
        int32_t v = self->Digit0c40 - 0x30;
        self->Flags9cb[0xb + v % 10] = 1;
    }
}
GP4_IMPL(0x004704c0, FUN_004704c0, "thiscall(ptr[0xc60]:{0xc3c:i32{=-1,0x20,0x30,0x31,0x39,0x41}, 0xc40:i32{=0x20,0x30,0x35,0x39,0x41,-1}}, i32{=-1,0,1,5}, i32{=0x20,0x30,0x31,0x41}, i32{=0x20,0x30,0x35,0x39,0x41,-1}, i32{=0x20,0x30,0x35,0x39,0x41,-1}) -> void")

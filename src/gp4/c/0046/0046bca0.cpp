#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046bca0 {
    uint8_t Unknown00[4];
    uint32_t Remainder04;
    uint32_t Part08;
    uint32_t Part0c;
    uint32_t Part10;
    uint8_t Unknown14[0x2c - 0x14];
    uint32_t Total2c;
};
#pragma pack(pop)

// Splits the total at +0x2c into units of 3600000, 60000 and 6000 and the remainder.
// FUNCTION: GP4 0x0046bca0
void __fastcall FUN_0046bca0(Unknown_0046bca0* self) {
    uint32_t time = self->Total2c;
    if (time >= 3600000) {
        self->Part10 = time / 3600000;
        time %= 3600000;
    } else {
        self->Part10 = 0;
    }
    if (time >= 60000) {
        self->Part0c = time / 60000;
        time %= 60000;
    } else {
        self->Part0c = 0;
    }
    if (time >= 6000) {
        self->Part08 = time / 6000;
        self->Remainder04 = time % 6000;
    } else {
        self->Remainder04 = time;
        self->Part08 = 0;
    }
}
GP4_IMPL(0x0046bca0, FUN_0046bca0, "thiscall(ptr[0x40]:{*bytes,0x2c:u32{0,5999,6000,59999,60000,3599999,3600000,7265432}}) -> void")

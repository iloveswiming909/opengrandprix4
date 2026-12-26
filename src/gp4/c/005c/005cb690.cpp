#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cb690 {
    uint8_t Unknown00[0x18];
    int32_t Limit18;
    int32_t Count1c;
    int32_t Cursor20;
    uint16_t* Buffer24;
};
#pragma pack(pop)

// Inserts the wide char *arg into the buffer at +0x24 at the cursor +0x20: scans forward from the
// cursor for the NUL terminator (bounded by +0x18), shifts the tail one element right, writes the
// char and bumps +0x20 and +0x1c. A 0x5c ('\\') char is rejected. Returns +0x20 with al=0 on the
// reject path, else +0x1c with al = (+0x1c >= +0x18).
// FUNCTION: GP4 0x005cb690
int32_t __fastcall FUN_005cb690(Unknown_005cb690* self, void* /*edx*/, const int16_t* arg) {
    int32_t pos = self->Cursor20;
    if (*arg == 0x5c) {
        return pos & (int32_t)0xffffff00;
    }
    uint16_t* buf = self->Buffer24;
    int32_t i = pos;
    if (buf[i] != 0) {
        do {
            if (i >= self->Limit18) {
                break;
            }
            ++i;
        } while (buf[i] != 0);
    }
    if (i < self->Limit18) {
        if (i >= pos) {
            do {
                --i;
                buf[i + 2] = buf[i + 1];
            } while (i >= self->Cursor20);
        }
        buf[self->Cursor20] = (uint16_t)*arg;
        ++self->Cursor20;
        ++self->Count1c;
    }
    return (self->Count1c & (int32_t)0xffffff00) | (self->Count1c >= self->Limit18 ? 1 : 0);
}
GP4_IMPL(0x005cb690, FUN_005cb690,
         "thiscall(ptr[0x28]:{0x18:i32[0..8], 0x1c:i32[0..8], 0x20:i32[0..8], 0x24:ptr[0x40]:{0*0x20/2:u16{=0,1,0x30,0x31}}}, ptr[8]:{0:i16{=0x5c,0x30,0x31}}) -> i32")

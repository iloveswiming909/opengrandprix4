#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cb7d0 {
    uint8_t Unknown00[0x1c];
    int32_t Count1c;
    int32_t Position20;
    uint16_t* Text24;
};
#pragma pack(pop)

// Sets the cursor at +0x20: a position in [0, Count1c - margin) is stored as is (margin 4 when the flag is set, else 0);
// -1 moves it to the end of the zero-terminated text at +0x24, less the margin.
// FUNCTION: GP4 0x005cb7d0
void __fastcall FUN_005cb7d0(Unknown_005cb7d0* self, void* /*edx*/, int32_t position, uint8_t flag) {
    int32_t margin = 0;
    if (flag != 0) {
        margin = 4;
    }
    if (position >= 0 && position < self->Count1c - margin) {
        self->Position20 = position;
        return;
    }
    if (position == -1) {
        const uint16_t* text = self->Text24;
        self->Position20 = 0;
        if (text[0] != 0) {
            int32_t p;
            do {
                p = self->Position20 + 1;
                self->Position20 = p;
            } while (text[p] != 0);
        }
        if (margin > 0) {
            int32_t n = margin;
            int32_t p = self->Position20;
            do {
                p = p - 1;
                n = n - 1;
                self->Position20 = p;
            } while (n != 0);
        }
    }
}
GP4_IMPL(0x005cb7d0, FUN_005cb7d0, "thiscall(ptr[0x30]:{0x1c:i32[-2..8], 0x20:i32[0..8], 0x24:ptr[0x40]:u16{0,0,1,2,3,0x41}}, i32[-2..8], u8) -> void")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cb720 {
    uint8_t Unknown00[0x1c];
    int32_t Count1c;
    int32_t Position20;
    uint16_t* Text24;
};
#pragma pack(pop)

// Deletes the 16-bit character at the cursor +0x20 from the zero-terminated text at +0x24 (tail shifted down,
// terminator included) and decrements the length at +0x1c. The cursor must be below length (minus 4 when the
// byte argument is non-zero) and the length positive.
// FUNCTION: GP4 0x005cb720
void __fastcall FUN_005cb720(Unknown_005cb720* self, void* /*edx*/, int32_t flag) {
    int32_t reserve = 0;
    if ((uint8_t)flag != 0) {
        reserve = 4;
    }
    int32_t count = self->Count1c;
    int32_t position = self->Position20;
    if (position < count - reserve && count > 0) {
        int32_t offset = position * 2;
        uint16_t* text = self->Text24;
        uint16_t* slot = (uint16_t*)((uint8_t*)text + offset);
        if (*slot != 0) {
            uint16_t next;
            do {
                next = *(uint16_t*)((uint8_t*)text + offset + 2);
                offset += 2;
                *slot = next;
                text = self->Text24;
                slot = (uint16_t*)((uint8_t*)text + offset);
            } while (*slot != 0);
        }
        self->Count1c = self->Count1c - 1;
    }
}
GP4_IMPL(0x005cb720, FUN_005cb720, "thiscall(ptr[0x30]:{0x1c:i32[-2..8], 0x20:i32[0..8], 0x24:ptr[0x40]:u16{0,0,1,2,3,0x41}}, i32{=0,1,0x100}) -> void")

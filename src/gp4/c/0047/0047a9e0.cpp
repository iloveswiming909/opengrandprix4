#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_0047a9e0 {
    uint8_t Unknown000[0x28];
    int32_t Mode28;
    int32_t Count2c;
    uint8_t Unknown030[4];
    int32_t Flag34;
    uint8_t Unknown038[0x10e - 0x38];
    char Text10e[8][4];
    uint8_t Unknown12e[0x190 - 0x12e];
    const char* Source190;
};
#pragma pack(pop)

// Formats up to eight source bytes into the short text slots at +0x10e.
// FUNCTION: GP4 0x0047a9e0
void __fastcall FUN_0047a9e0(Unknown_0047a9e0* self) {
    char text[12];
    int i;
    for (i = 0; i < 8; i++) {
        self->Text10e[i][0] = 0;
    }
    if (self->Count2c > 8) {
        self->Count2c = 8;
    }
    if (self->Flag34 == 0) {
        for (i = 0; i < self->Count2c; i++) {
            gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x006433d0), (int)*self->Source190);
            strcat(self->Text10e[i], text);
            self->Source190++;
        }
    } else if (self->Mode28 >= 2) {
        for (i = 0; i < self->Count2c; i++) {
            gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x006433d0), (int)*self->Source190);
            strcat(self->Text10e[i], text);
            self->Source190++;
        }
    } else {
        for (i = 0; i < self->Count2c; i++) {
            int value = *self->Source190++;
            if (value != 0) {
                gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x006433d0), value);
            } else {
                char mark = GP4_ARRAY(const char, 0x00642de8)[i];
                gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x006433cc), (int)mark);
                strcat(self->Text10e[i], text);
                if (mark == '0') {
                    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x006433cc), '0');
                } else {
                    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x006433c8),
                                                 (int)GP4_ARRAY(const char, 0x00642df4)[i]);
                }
            }
            strcat(self->Text10e[i], text);
        }
    }
}
GP4_IMPL(0x0047a9e0, FUN_0047a9e0,
         "thiscall(ptr[0x198]:{0x28:i32{=0,1,2,3}, 0x2c:i32[-1..10], 0x34:i32{=0,1}, 0x190:ptr[0x20]:u8{=0,0,1,0x30,0x7f,0x80,0xff}}) -> void; gfields={0x00642de8*8/1:u8{=0x20,0x30,0x71}}")

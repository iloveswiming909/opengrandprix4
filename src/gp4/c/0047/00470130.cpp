#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00470130 {
    uint8_t Unknown00[0xadb];
    uint8_t Flag0adb;
    uint8_t Flag0adc;
    uint8_t Flag0add;
    uint8_t Flag0ade;
    uint8_t Flag0adf;
    uint8_t Flag0ae0;
    uint8_t Flag0ae1;
    uint8_t Flag0ae2;
    uint8_t Flag0ae3;
    uint8_t Flag0ae4;
    uint8_t Flag0ae5;
    uint8_t Flag0ae6;
    uint8_t Flag0ae7;
};
#pragma pack(pop)

// Clears the button flags at +0xadc..+0xae7, sets +0xadb, then sets one flag per bit of the mask unless it is -1.
// FUNCTION: GP4 0x00470130
void __fastcall Cockpit_MapButtonMask(Unknown_00470130* self, void* /*edx*/, uint32_t mask) {
    self->Flag0ae0 = 0;
    self->Flag0ae1 = 0;
    self->Flag0ae2 = 0;
    self->Flag0ae3 = 0;
    self->Flag0ae4 = 0;
    self->Flag0ae5 = 0;
    self->Flag0ae6 = 0;
    self->Flag0ae7 = 0;
    self->Flag0adc = 0;
    self->Flag0add = 0;
    self->Flag0ade = 0;
    self->Flag0adf = 0;
    self->Flag0adb = 1;
    if (mask != 0xffffffff) {
        if ((int8_t)mask < 0) self->Flag0ae6 = 1;
        if (mask & 0x40) self->Flag0ae7 = 1;
        if (mask & 0x20) self->Flag0adf = 1;
        if (mask & 0x10) self->Flag0ade = 1;
        if (mask & 8) self->Flag0adc = 1;
        if (mask & 4) self->Flag0add = 1;
        if (mask & 2) self->Flag0ae2 = 1;
        if (mask & 1) self->Flag0ae3 = 1;
        if (mask & 0x4000) self->Flag0ae5 = 1;
        if ((int8_t)(mask >> 8) < 0) self->Flag0ae4 = 1;
    }
}
GP4_IMPL(0x00470130, Cockpit_MapButtonMask, "thiscall(ptr[0xaf0]:bytes, u32{0xffffffff,0x80,0x40,0x20,0x10,8,4,2,1,0x4000,0x8000}) -> void")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00470200 {
    uint8_t Unknown00[0xace];
    uint8_t Flag0ace;
    uint8_t Flag0acf;
    uint8_t Flag0ad0;
    uint8_t Flag0ad1;
    uint8_t Flag0ad2;
    uint8_t Flag0ad3;
    uint8_t Flag0ad4;
    uint8_t Flag0ad5;
    uint8_t Flag0ad6;
    uint8_t Flag0ad7;
    uint8_t Unknown0ad8[0xc74 - 0xad8];
    int32_t Selected0c74;
};
#pragma pack(pop)

// Selects one of five paired flags (+0xace..+0xad7) according to `sel` (-1 = none, 0..4).
// FUNCTION: GP4 0x00470200
void __fastcall FUN_00470200(Unknown_00470200* self, void* /*edx*/, int32_t sel) {
    self->Selected0c74 = sel;
    self->Flag0acf = 1;
    self->Flag0ad1 = 1;
    self->Flag0ad3 = 1;
    self->Flag0ad5 = 1;
    self->Flag0ad7 = 1;
    self->Flag0ace = 0;
    self->Flag0ad0 = 0;
    self->Flag0ad2 = 0;
    self->Flag0ad4 = 0;
    self->Flag0ad6 = 0;
    if (sel != -1) {
        if (sel == 0) {
            self->Flag0ad6 = 1;
            self->Flag0ad7 = 0;
            return;
        }
        if (sel == 1) {
            self->Flag0ad4 = 1;
            self->Flag0ad5 = 0;
            return;
        }
        if (sel == 2) {
            self->Flag0ad2 = 1;
            self->Flag0ad3 = 0;
            return;
        }
        if (sel == 3) {
            self->Flag0ad0 = 1;
            self->Flag0ad1 = 0;
            return;
        }
        if (sel == 4) {
            self->Flag0acf = 0;
            self->Flag0ace = 1;
        }
    }
}
GP4_IMPL(0x00470200, FUN_00470200, "thiscall(ptr[0xc80]:bytes, i32[-2..6]) -> void")

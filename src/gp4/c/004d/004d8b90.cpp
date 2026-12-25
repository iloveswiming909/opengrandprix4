#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d8b90Entry {
    uint8_t Flag00;
    uint8_t Flag01;
    uint8_t Flag02;
    uint8_t Flag03;
    int32_t Field04;
    float Field08;
    int32_t Field0c;
    int32_t Field10;
    int32_t Field14;
    int32_t Field18;
    int32_t Field1c;
    int32_t Field20;
    int32_t Field24;
    uint8_t Unknown28[0x24];
    uint8_t Flag4c;
    uint8_t Flag4d;
    uint8_t Flag4e;
    uint8_t Flag4f;
    uint8_t Unknown50[0x20];
    int32_t Field70;
    uint8_t Unknown74[0x14];
};
struct Unknown_004d8b90 {
    uint8_t Unknown00[0x44];
    Unknown_004d8b90Entry* Entries44;
};
#pragma pack(pop)

// Resets entry `index` of the 0x88-byte-stride table at self+0x44 to its defaults.
// FUNCTION: GP4 0x004d8b90
int __fastcall FUN_004d8b90(Unknown_004d8b90* self, void* /*edx*/, int index) {
    Unknown_004d8b90Entry* e = self->Entries44 + index;
    e->Flag00 = 0;
    e->Flag01 = 1;
    e->Flag02 = 0;
    e->Flag03 = 0;
    e->Field04 = 0;
    e->Field08 = 1.0f;
    e->Field0c = -1;
    e->Field10 = -1;
    e->Field14 = 0;
    e->Field18 = 0;
    e->Field1c = 0;
    e->Field20 = 0;
    e->Field24 = 0;
    e->Flag4c = 0;
    e->Flag4d = 0;
    e->Flag4e = 0;
    e->Flag4f = 0;
    e->Field70 = 0;
    return index * 0x88;
}
GP4_IMPL(0x004d8b90, FUN_004d8b90,
         "thiscall(ptr[0x48]:{0x44:ptr[0x220]:bytes}, i32[0..3]) -> i32")

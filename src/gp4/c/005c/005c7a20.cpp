#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Entry_005c7a20 {
    uint32_t Zero00;
    uint32_t Value04;
    uint32_t Value08;
    uint32_t Value0c;
    uint16_t Value10;
    uint16_t Pad12;
};
struct Unknown_005c7a20 {
    int32_t Count;
    Entry_005c7a20* Entries;
    int32_t Pos;
    uint32_t Unknown0c;
    int32_t Total;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005c7a20
void __fastcall FUN_005c7a20(Unknown_005c7a20* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c, uint16_t d) {
    if (self->Count <= self->Pos) {
        self->Pos = 0;
    }
    if (a == 0) {
        self->Entries[self->Pos].Value04 = 0;
        return;
    }
    self->Entries[self->Pos].Value04 = a;
    self->Entries[self->Pos].Value08 = b;
    self->Entries[self->Pos].Value0c = c;
    self->Entries[self->Pos].Value10 = d;
    self->Entries[self->Pos].Zero00 = 0;
    self->Pos = self->Pos + 1;
    self->Total = self->Total + 1;
}
GP4_IMPL(0x005c7a20, FUN_005c7a20, "thiscall(ptr[0x100]:{0:i32[1..8], 4:ptr[0x200]:bytes, 8:i32[0..9], 0x10:i32[0..5]}, i32{=0,1,7,8,10}, i32, i32, i32) -> void")

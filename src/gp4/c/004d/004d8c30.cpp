#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d8c30Entry {
    uint8_t Flag00;
    uint8_t Flag01;
    uint8_t Flag02;
    uint8_t Flag03;
    uint32_t Field04;
    float Scale08;
    int32_t Field0c;
    int32_t Field10;
    uint32_t Field14;
    uint32_t Field18;
    uint32_t Field1c;
    uint32_t Field20;
    uint32_t Field24;
    int32_t Index28;
    uint8_t Unknown2c[0x20];
    uint8_t Flag4c;
    uint8_t Flag4d;
    uint8_t Flag4e;
    uint8_t Flag4f;
    uint8_t Unknown50[0x1c];
    uint32_t Field6c;
    uint32_t Field70;
    uint8_t Unknown74[0xc];
    uint32_t Field80;
    uint32_t Field84;
};
struct Unknown_004d8c30 {
    uint8_t Unknown00[0x38];
    int32_t Count38;
    uint8_t Unknown3c[8];
    Unknown_004d8c30Entry* Entries44;
};
#pragma pack(pop)

// Resets every 0x88-byte entry of the table at +0x44 (Count38 entries) to its defaults; the index field
// (+0x28) is the entry number unless the global byte at 0x00aa1b54 is set, then -1.
// FUNCTION: GP4 0x004d8c30
void __fastcall ObjectTable_ResetDefaults(Unknown_004d8c30* self, void* /*edx*/) {
    int32_t i = 0;
    if (self->Count38 > 0) {
        do {
            Unknown_004d8c30Entry* e = &self->Entries44[i];
            e->Flag00 = 0;
            e = &self->Entries44[i];
            e->Flag02 = 0;
            e = &self->Entries44[i];
            e->Flag01 = 1;
            e = &self->Entries44[i];
            e->Flag03 = 0;
            self->Entries44[i].Field0c = -1;
            self->Entries44[i].Field10 = -1;
            self->Entries44[i].Field18 = 0;
            self->Entries44[i].Field14 = 0;
            self->Entries44[i].Field04 = 0;
            self->Entries44[i].Field1c = 0;
            self->Entries44[i].Field20 = 0;
            self->Entries44[i].Field24 = 0;
            self->Entries44[i].Flag4c = 0;
            self->Entries44[i].Flag4d = 0;
            self->Entries44[i].Flag4e = 0;
            self->Entries44[i].Flag4f = 0;
            self->Entries44[i].Field70 = 0;
            self->Entries44[i].Field6c = 0;
            self->Entries44[i].Field80 = 0;
            self->Entries44[i].Field84 = 0;
            self->Entries44[i].Scale08 = 1.0f;
            if (GP4_GLOBAL(uint8_t, 0x00aa1b54) == 0) {
                self->Entries44[i].Index28 = i;
            } else {
                self->Entries44[i].Index28 = -1;
            }
            i++;
        } while (i < self->Count38);
    }
}
GP4_IMPL(0x004d8c30, ObjectTable_ResetDefaults, "thiscall(ptr[0x50]:{0x38:i32[-1..4], 0x44:ptr[0x300]:bytes}) -> void; gfields={0x00aa1b54:u8{=0,1}}")

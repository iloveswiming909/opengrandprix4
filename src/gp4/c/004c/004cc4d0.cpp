#include <gp4/gp4.h>
#include <gp4/types/Class_005f0db8.h>

// Resolves the linked renderer objects into +0x68..+0x80, chooses the word ids for the object's
// mode, then registers those ids through the slot object at +0x80 and rebuilds this object's list.
// FUNCTION: GP4 0x004cc4d0
int32_t __fastcall FUN_004cc4d0(Class_005f0db8* self, void* /*edx*/) {
    uint8_t* link = static_cast<uint8_t*>(self->link_058);
    self->field_068 = reinterpret_cast<uint32_t>(link);
    if (link == nullptr) return 1;

    uint8_t* owner = GP4_FIELD(uint8_t*, link, 0x6c);
    self->values_070[0] = reinterpret_cast<uint32_t>(owner);
    if (owner == nullptr) return 1;

    const uint32_t records = GP4_FIELD(uint32_t, owner, 0x258) + 0x14;
    self->values_070[1] = records;
    if (records == 0) return 1;

    uint8_t* slots = GP4_FIELD(uint8_t*, owner, 0x238);
    self->values_070[3] = reinterpret_cast<uint32_t>(slots);
    if (slots == nullptr) return 1;

    void* voices = GP4_FIELD(void*, slots, 8);
    self->values_070[4] = reinterpret_cast<uint32_t>(voices);
    if (voices == nullptr) return 1;

    const uint32_t helper = GP4_FIELD(uint32_t, owner, 0x248);
    self->values_070[2] = helper;
    if (helper == 0) return 1;

    if (GP4_FIELD(uint8_t, link, 0x8c) != 1) {
        self->words_084[6] = 0xd2;
        return 0;
    }

    if (GP4_FIELD(uint8_t, link, 0x8d) == 0xff) {
        self->words_084[0] = 0x41;
        self->words_084[1] = 0x40;
        self->words_084[2] = 0x1f;
        self->words_084[3] = 0x42;
        self->words_084[4] = 0x3b;
        self->words_084[5] = 0x3f;
        self->words_084[6] = 0x3c;
        self->field_096 = 0x3e;
    } else {
        self->words_084[0] = 0xd6;
        self->words_084[1] = 0xd5;
        self->words_084[2] = 0xd0;
        self->words_084[3] = 0xd7;
        self->words_084[4] = 0xd1;
        self->words_084[5] = 0xd3;
        self->words_084[6] = 0xd2;
        self->field_096 = 0xd4;
    }

    gp4::thiscall_<0x005a7820, int32_t>(voices, self->words_084[1], 2);
    gp4::thiscall_<0x005a7820, int32_t>(voices, self->words_084[2], 3);
    gp4::thiscall_<0x005a7820, int32_t>(voices, self->words_084[6], 2);
    gp4::thiscall_<0x005a7820, int32_t>(voices, self->words_084[4], 2);
    gp4::thiscall_<0x005a7820, int32_t>(voices, self->words_084[5], 2);
    gp4::thiscall_<0x005a7820, int32_t>(voices, self->words_084[0], 3);
    gp4::thiscall_<0x005a7820, int32_t>(voices, self->words_084[3], 2);
    gp4::thiscall_<0x005a7820, int32_t>(voices, self->field_096, 3);

    gp4::thiscall_<0x005a7640, int32_t>(voices, self->words_084[1], 0);
    gp4::thiscall_<0x005a7640, int32_t>(voices, self->words_084[2], 0);
    gp4::thiscall_<0x005a7640, int32_t>(voices, self->words_084[6], 0);
    gp4::thiscall_<0x005a7640, int32_t>(voices, self->words_084[4], 0);
    gp4::thiscall_<0x005a7640, int32_t>(voices, self->words_084[5], 0);
    gp4::thiscall_<0x005a7640, int32_t>(voices, self->words_084[0], 0);
    gp4::thiscall_<0x005a7640, int32_t>(voices, self->words_084[3], 0);
    gp4::thiscall_<0x005a7640, int32_t>(voices, GP4_FIELD(uint16_t, self, 0x92), 0);
    gp4::thiscall_<0x005a7640, int32_t>(voices, GP4_FIELD(uint16_t, self, 0x94), 0);
    gp4::thiscall_<0x005a7640, int32_t>(voices, self->field_096, 0);

    gp4::thiscall_<0x004d4bc0, int32_t>(self);

    int32_t child = gp4::thiscall_<0x005a79d0, int32_t>(voices, self->words_084[1]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, child);
    child = gp4::thiscall_<0x005a79d0, int32_t>(voices, self->words_084[2]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, child);
    child = gp4::thiscall_<0x005a79d0, int32_t>(voices, self->words_084[6]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, child);
    child = gp4::thiscall_<0x005a79d0, int32_t>(voices, self->words_084[4]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, child);
    child = gp4::thiscall_<0x005a79d0, int32_t>(voices, self->words_084[5]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, child);
    child = gp4::thiscall_<0x005a79d0, int32_t>(voices, self->words_084[0]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, child);
    child = gp4::thiscall_<0x005a79d0, int32_t>(voices, self->words_084[3]);
    gp4::thiscall_<0x004d4b80, int32_t>(self, child);
    child = gp4::thiscall_<0x005a79d0, int32_t>(voices, GP4_FIELD(uint16_t, self, 0x92));
    gp4::thiscall_<0x004d4b80, int32_t>(self, child);
    child = gp4::thiscall_<0x005a79d0, int32_t>(voices, GP4_FIELD(uint16_t, self, 0x94));
    gp4::thiscall_<0x004d4b80, int32_t>(self, child);
    child = gp4::thiscall_<0x005a79d0, int32_t>(voices, self->field_096);
    gp4::thiscall_<0x004d4b80, int32_t>(self, child);

    return 0;
}
GP4_IMPL(0x004cc4d0, FUN_004cc4d0, "thiscall(ptr[0x98]:{0x54:ptr[8]:{4:u16{=0}},0x58:nptr[0x90]:{0x6c:nptr[0x260]:{0x248:nptr[0x20]:bytes,0x258:u32{=0xffffffec,0,1,0x12345678},0x238:nptr[0x10]:{8:nptr[0x10]:{4:nptr[0x20]:{8:ptr[0x18]:{0:u32{=0x005f9a10},4:u16[0..8],6:u16[0..8],8:ptr[0x40]:{0*4/4:nptr[0x100]:{0x14:ptr[0x20]:{0:u32{=0x005f9c4c},6:u16[0..8],8:ptr[0x40]:{0x10:nptr[0x100]:bytes},0xc:ptr[0x20]:bytes},0x1c:ptr[0x100]:{0:ptr[0xd8]:{0xd0:u32{=0x005bc6e0}},0x54:u16,0x56:u8{0,1}}}},0xc:ptr[0x20]:bytes}}}}},0x8c:u8{=0,1,2},0x8d:u8{=0,1,0xff}},0x60:ptr[0x40]:bytes,0x64:u8{=0,1,4},0x65:u8}) -> i32")

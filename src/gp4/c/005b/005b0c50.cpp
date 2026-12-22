#include <gp4/gp4.h>

#pragma pack(push, 1)
// Five-byte entry of a record's first table.
struct Unknown_5b0c50_A {
    uint8_t Value0;
    uint8_t Value1;
    uint8_t Value2;
    uint8_t Flag3;
    uint8_t Flag4;
};
// Four-byte entry of a record's second table.
struct Unknown_5b0c50_B {
    uint8_t Value0;
    uint8_t Value1;
    uint8_t Flag2;
    uint8_t Flag3;
};
struct Unknown_5b0c50_Record {
    Unknown_5b0c50_A* TableA;
    Unknown_5b0c50_B* TableB;
    uint8_t Unknown08[8];
};
struct Unknown_5b0c50 {
    uint8_t Unknown00[8];
    int32_t CountA;
    int32_t CountB;
    uint8_t Unknown10[4];
    int32_t RecordCount;
    uint8_t Unknown18[8];
    Unknown_5b0c50_Record* Records;
    uint8_t Unknown24[0xc];
    uint32_t Stream30;
};
#pragma pack(pop)

// Kept out of line so that the seek routine's address is not folded away.
static __declspec(noinline) void SeekBack(uint32_t stream) {
    gp4::cdecl_<0x004d4720, int32_t>(stream, -4, 1);
}

// Reads the "PRES" section: checks the four-byte tag (seeking back when it differs), then for every
// record skips a dword and fills its first table, skips another dword and fills its second table.
// FUNCTION: GP4 0x005b0c50
void __fastcall FUN_005b0c50(Unknown_5b0c50* self, void* /*edx*/) {
    uint32_t value;
    gp4::cdecl_<0x004d4790, uint32_t>(self->Stream30, (uint32_t)&value, 4);
    if (value != GP4_GLOBAL(uint32_t, 0x009ed51c)) {
        SeekBack(self->Stream30);
        return;
    }
    for (int32_t r = 0; r < self->RecordCount; r++) {
        gp4::cdecl_<0x004d4790, uint32_t>(self->Stream30, (uint32_t)&value, 4);
        Unknown_5b0c50_Record* record = &self->Records[r];
        for (int32_t i = 0; i < self->CountA; i++) {
            Unknown_5b0c50_A* a = &record->TableA[i];
            a->Value0 = (uint8_t)gp4::cdecl_<0x005ac620, int32_t>(self->Stream30);
            a->Value1 = (uint8_t)gp4::cdecl_<0x005ac620, int32_t>(self->Stream30);
            a->Value2 = (uint8_t)gp4::cdecl_<0x005ac650, int16_t>(self->Stream30);
            a->Flag3 = gp4::cdecl_<0x005ac690, uint8_t>(self->Stream30) == 1;
            a->Flag4 = gp4::cdecl_<0x005ac690, uint8_t>(self->Stream30) == 1;
        }
        gp4::cdecl_<0x004d4790, uint32_t>(self->Stream30, (uint32_t)&value, 4);
        for (int32_t j = 0; j < self->CountB; j++) {
            Unknown_5b0c50_B* b = &record->TableB[j];
            b->Value0 = (uint8_t)gp4::cdecl_<0x005ac620, int32_t>(self->Stream30);
            b->Value1 = (uint8_t)gp4::cdecl_<0x005ac650, int16_t>(self->Stream30);
            b->Flag2 = gp4::cdecl_<0x005ac690, uint8_t>(self->Stream30) == 1;
            b->Flag3 = gp4::cdecl_<0x005ac690, uint8_t>(self->Stream30) == 1;
        }
    }
}
GP4_IMPL(0x005b0c50, FUN_005b0c50,
         "thiscall(ptr[0x40]:{8:i32[0..3], 0xc:i32[0..3], 0x14:i32[0..3], 0x20:ptr[0x30]:{0*3/16:ptr[0x20]:bytes, 4*3/16:ptr[0x20]:bytes}, 0x30:u32{=0x9edc80}}) -> void; globals=layout=crtw_009edc80; gfields={0x009edc80:ptr[0x1000]:{*bytes, 0:u32{=0x53455250,0x53455250,0x53455250,0}}, 0x009edc84:u32{=0x1000}}")

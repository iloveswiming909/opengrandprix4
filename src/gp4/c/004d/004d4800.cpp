#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d4800 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Vptr0C;
    uint8_t Flag10;
    uint8_t Unknown11[3];
    uint32_t Field14;
    uint32_t Field18;
    uint32_t Field1C;
    uint32_t Field20;
    uint32_t Field24;
    uint32_t Field28;
    uint32_t Field2C;
    uint32_t Field30;
    uint32_t Field34;
    float Scale38;
    float Big3C;
    uint16_t Field40;
    uint8_t Field42;
    uint8_t Unknown43;
    uint16_t Field44;
    uint16_t Field46;
    uint16_t Field48;
    uint16_t Field4A;
    uint16_t Field4C;
    uint16_t Field4E;
    uint8_t Field50;
    uint8_t Unknown51[3];
    uint32_t Table54;
    uint32_t Table58;
    uint32_t Table5C;
    int32_t* Array60;
    uint8_t Count64;
    uint8_t Field65;
    uint8_t Field66;
};
#pragma pack(pop)

// Base constructor: 0x005ac6b0(a, b) on this, 0x005a7360 on the sub-object at +0xc, then allocates a
// 0x10-byte voice slot table (0x005ac700), a 0x10-byte slot table (0x005a7ab0) and a zeroed array of
// `count` dwords; sets default fields. Returns this.
// FUNCTION: GP4 0x004d4800
Unknown_004d4800* __fastcall FUN_004d4800(Unknown_004d4800* self, void* /*edx*/, int32_t a, int32_t b,
                                          uint8_t voices, uint8_t slots, uint8_t count) {
    gp4::thiscall_<0x005ac6b0, uint32_t>(self, a, b);
    gp4::thiscall_<0x005a7360, int32_t>(&self->Vptr0C);
    self->Vptr00 = 0x005f0f38;
    self->Vptr0C = 0x005f0f30;
    gp4::cdecl_<0x005ae990, void>();
    self->Field30 = 0;
    self->Field2C = 0;
    self->Field34 = 0;
    self->Field20 = 0;
    self->Field24 = 0;
    self->Field28 = 0;
    self->Field50 = 0;
    self->Field40 = 0;
    self->Field14 = 0;
    self->Field18 = 0;
    self->Field1C = 0;
    void* mem = reinterpret_cast<void*>(gp4::cdecl_<0x00446a40, int32_t>(0x10));
    uint32_t table = 0;
    if (mem != nullptr) {
        table = gp4::thiscall_<0x005ac700, uint32_t>(mem, voices);
    }
    self->Table5C = table;
    mem = reinterpret_cast<void*>(gp4::cdecl_<0x00446a40, int32_t>(0x10));
    table = 0;
    if (mem != nullptr) {
        table = gp4::thiscall_<0x005a7ab0, uint32_t>(mem, slots);
    }
    self->Table54 = table;
    int32_t n = count;
    self->Array60 = reinterpret_cast<int32_t*>(gp4::cdecl_<0x00446a40, int32_t>(n * 4));
    self->Count64 = count;
    self->Field65 = 0;
    for (int32_t i = 0; i < n; i++) {
        self->Array60[i] = 0;
    }
    self->Field44 = 10000;
    self->Field46 = 10000;
    self->Field48 = 10000;
    self->Field4A = 10000;
    self->Field4C = 10000;
    self->Field4E = 10000;
    self->Field66 = 0xff;
    self->Table58 = 0;
    self->Flag10 = 1;
    *reinterpret_cast<uint32_t*>(&self->Big3C) = 0x4b189680;
    *reinterpret_cast<uint32_t*>(&self->Scale38) = 0x3f800000;
    self->Field42 = 0;
    return self;
}
GP4_IMPL(0x004d4800, FUN_004d4800, "thiscall(ptr[0x100]:bytes, i32, i32, u32{=0,2,3,7}, u32{=0,2,4,10,40}, u32{=0,2,4,10,40,45}) -> u32; allocfail=4")

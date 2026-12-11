#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b1eb0 {
    uint32_t Vptr00;
    uint8_t Unknown04[4];
    uint8_t Flag08;
    uint8_t Unknown09;
    uint16_t Count0a;
    uint32_t* Array0c;
    uint8_t* Array10;
    uint16_t Word14;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005b1eb0
Unknown_005b1eb0* __fastcall FUN_005b1eb0(Unknown_005b1eb0* self, void* /*edx*/, uint16_t count, uint8_t flag, int arg) {
    self->Flag08 = flag;
    self->Count0a = count;
    self->Vptr00 = 0x005f9e90;
    self->Array0c = (uint32_t*)gp4::cdecl_<0x00446a40, int>((uint32_t)count << 2);
    self->Array10 = (uint8_t*)gp4::cdecl_<0x00446a40, int>((uint32_t)self->Count0a);
    uint8_t i = 0;
    if (self->Count0a != 0) {
        do {
            uint32_t idx = i;
            i++;
            self->Array0c[idx] = 0;
            self->Array10[idx] = 0xff;
        } while ((uint16_t)i < self->Count0a);
    }
    self->Word14 = 0;
    gp4::thiscall_<0x005b21d0, int>(self, arg);
    return self;
}
GP4_IMPL(0x005b1eb0, FUN_005b1eb0, "thiscall(ptr[0x20]:bytes, u32[0..0x40], u32[0..0xff], i32{0,1,-1,0x1234}) -> i32")

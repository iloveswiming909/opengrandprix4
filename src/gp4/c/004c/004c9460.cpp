#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004c9460 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Vptr0c;
    uint8_t Unknown10[0x88];
    uint8_t Flag98;
    uint8_t Unknown99;
    uint16_t Value9a;
    uint32_t Field9c;
    uint16_t Valuea0;
    uint16_t Valuea2;
    uint32_t Fielda4;
    uint16_t Valuea8;
    uint32_t Fieldaa;
    uint32_t Fieldae;
};
#pragma pack(pop)

// Constructor: runs the base constructor 0x004d4800 with (arg0, arg1, 0, 0, 10), stores the two
// vtable pointers (0x005f0cc4 at +0, 0x005f0cbc at +0xc), calls the empty routine 0x005ae990 and
// initialises the state fields. Returns this.
// FUNCTION: GP4 0x004c9460
Unknown_004c9460* __fastcall FUN_004c9460(Unknown_004c9460* self, void* /*edx*/, uint32_t arg0, uint32_t arg1) {
    gp4::thiscall_<0x004d4800, int32_t>(self, arg0, arg1, 0u, 0u, 10u);
    self->Vptr00 = 0x005f0cc4;
    self->Vptr0c = 0x005f0cbc;
    gp4::cdecl_<0x005ae990, void>();
    self->Flag98 = 0;
    self->Valuea2 = 5000;
    self->Value9a = 5000;
    self->Field9c = 0;
    self->Valuea0 = 0;
    self->Fieldaa = 0xffffffff;
    self->Fieldae = 0xffffffff;
    self->Valuea8 = 0;
    self->Fielda4 = 0;
    return self;
}
GP4_IMPL(0x004c9460, FUN_004c9460, "thiscall(ptr[0x200]:bytes, i32, i32) -> u32")

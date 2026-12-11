#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d3cf0 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Vptr0c;
    uint8_t Unknown10[0x58];
    uint32_t Value68;
};
#pragma pack(pop)

// Constructor: base constructor 0x004d4800 with (arg0, arg1, 0, 0, 4), stamps the two vtable
// pointers and stores arg2 at +0x68. Returns this.
// FUNCTION: GP4 0x004d3cf0
Unknown_004d3cf0* __fastcall FUN_004d3cf0(Unknown_004d3cf0* self, void* /*edx*/, uint32_t arg0, uint32_t arg1, uint32_t arg2) {
    gp4::thiscall_<0x004d4800, int32_t>(self, arg0, arg1, 0u, 0u, 4u);
    self->Vptr00 = 0x005f0f20;
    self->Vptr0c = 0x005f0f18;
    self->Value68 = arg2;
    return self;
}
GP4_IMPL(0x004d3cf0, FUN_004d3cf0, "thiscall(ptr[0x200]:bytes, i32, i32, i32) -> u32")

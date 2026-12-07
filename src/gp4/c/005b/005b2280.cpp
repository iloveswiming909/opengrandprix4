#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b2280 { uint32_t Vptr00; uint8_t Unknown04[8]; uint32_t Vptr0C; };
#pragma pack(pop)

// Stores the two vtable words (0x005f9e9c at +0, 0x005f9e94 at +0xc), then tail-jumps to 0x005ab6f0 with this
// in ecx. Written as a call to that start, which returns straight to our caller.
// FUNCTION: GP4 0x005b2280
void __fastcall FUN_005b2280(Unknown_005b2280* self, void* /*edx*/) {
    self->Vptr00 = 0x005f9e9cu;
    self->Vptr0C = 0x005f9e94u;
    gp4::thiscall_<0x005ab6f0, void>(self);
}
GP4_IMPL(0x005b2280, FUN_005b2280, "thiscall(ptr[0x10]:bytes) -> void")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_464b00_Inner { uint8_t Unknown00[4]; uint32_t Unknown04; };
struct Unknown_464b00 { uint8_t Unknown00[8]; uint32_t Unknown08; Unknown_464b00_Inner* Unknown0C; };
#pragma pack(pop)

// FUNCTION: GP4 0x00464b00
int __fastcall FUN_00464b00(Unknown_464b00* self, void* /*edx*/) {
    int result = (int)self->Unknown08;
    if (self->Unknown08 != 0) {
        result = gp4::thiscall_<0x0044f350, int>((void*)self->Unknown0C->Unknown04, &self->Unknown08);
        self->Unknown08 = 0;
    }
    return result;
}
GP4_IMPL(0x00464b00, FUN_00464b00, "thiscall(ptr[0x20]:{8:u32{=0,1,5}, 0xc:ptr[0x10]:{4:ptr[0x40]:bytes}}) -> i32")

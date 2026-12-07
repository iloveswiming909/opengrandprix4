#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005aae10 { uint8_t Unknown00[0x56]; uint8_t Flag56; uint8_t Unknown57[0x4d]; uint32_t Value4a4; };
#pragma pack(pop)

// When the byte at +0x56 is 1 runs 0x005aa600 on the object first; then stores the argument at +0xa4. Returns 0.
// FUNCTION: GP4 0x005aae10
int32_t __fastcall FUN_005aae10(Unknown_005aae10* self, void* /*edx*/, uint32_t value) {
    if (self->Flag56 == 1) {
        gp4::thiscall_<0x005aa600, void>(self);
    }
    self->Value4a4 = value;
    return 0;
}
GP4_IMPL(0x005aae10, FUN_005aae10, "thiscall(ptr[0x100]:{0x1c:ptr[656]:layout=sound_005f9eb8, 0x3b:u8{=0}, 0x54:u16{=0xffff,0,1,2}, 0x56:u8{=0,1,2}}, i32) -> i32")

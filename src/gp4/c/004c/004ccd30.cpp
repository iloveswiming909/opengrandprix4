#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_004ccd30 { uint8_t Unknown00[0x94]; uint8_t Index94; };
#pragma pack(pop)

// Runs 0x004d4e40 on the object, then sets the byte at +0x94 to 0xff.
// FUNCTION: GP4 0x004ccd30
void __fastcall FUN_004ccd30(Object_004ccd30* self, void* /*edx*/) {
    gp4::thiscall_<0x004d4e40, int>(self);
    self->Index94 = 0xff;
}
GP4_IMPL(0x004ccd30, FUN_004ccd30, "thiscall(ptr[0x100]:{0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0,1,2,3}, 6:u16{=3}, 8:ptr[0xc]:{0*3/4:nptr[0x100]:{0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0}, 6:u16{=0}, 8:ptr[0x20]:bytes, 0xc:ptr[0x20]:bytes}, 0x60:ptr[0x20]:u32{=0}, 0x65:u8{=0}}}, 0xc:ptr[6]:{0*3/2:u16}}, 0x60:ptr[0x20]:{0*4/4:nptr[0x60]:{0x1c:ptr[0x40]:{0*4/4:ptr[0x100]:{0x3c:u32{=0x005a82b0}, 0x2c:u32{=0x005a82b0,0x005a8270}, 0x78:u32{=0x005a82b0,0x005a8270}, 0x80:u32{=0x005a82b0}}}, 0x3b:u8{=0,1}, 0x54:u16{=0xffff,1,2}, 0x56:u8{=0,1}}}, 0x65:u8{=0,1,2}, 0x94:u8}) -> void")

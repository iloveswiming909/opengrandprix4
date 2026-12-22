#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d2980 { uint32_t Vptr00; };
#pragma pack(pop)

// Destructor body of the 0x005fa7d4 class: stamps the vtable, destroys the member at +0x1a8 (0x005bd470), runs
// the empty member destructors 0x005ae990 for +0x164, +0x124 and +0xe4, then the base destructor body 0x005ce1a0.
// FUNCTION: GP4 0x005d2980
void __fastcall Class_005fa7d4_Destructor(Unknown_005d2980* self, void* /*edx*/) {
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    self->Vptr00 = 0x005fa7d4;
    gp4::thiscall_<0x005bd470, int>(base + 0x1a8);
    gp4::cdecl_<0x005ae990, void>();
    gp4::cdecl_<0x005ae990, void>();
    gp4::cdecl_<0x005ae990, void>();
    gp4::thiscall_<0x005ce1a0, void>(self);
}
#define H_ "nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}"
#define V_ "ptr[0x40]:{0x1c:u32{=0x005cb680}}"
GP4_IMPL(0x005d2980, Class_005fa7d4_Destructor, "thiscall(ptr[0x800]:{0xd0*4/4:" H_ ", 0x278:" H_ ", 0x304:u8{=0}, 0x300:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:" V_ ", 0x604:" V_ ", 0xbe4:" V_ ", 0x11c4:" V_ ", 0x17a4:" V_ "}, 0x318:u32{=0}, 0x2e0:u32{=0}, 0x774:u32{=0}, 0x31c:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:u32{=0}}}}) -> void")

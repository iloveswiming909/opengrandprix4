#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

// Destructor body of Class_005fa138 (called by the deleting destructor 0x005bd450).
// FUNCTION: GP4 0x005bd470
void __fastcall FUN_005bd470(Class_005fa138* self)
{
    *(uint32_t*)self = 0x005fa138;
    uint8_t* node = (uint8_t*)self->field_174;
    gp4::thiscall_<0x005be0e0, void>(self);
    void*& owned = GP4_FIELD(void*, self, 0x158);
    if (owned != 0) {
        gp4::thiscall_<0x005cfd20, void>(owned);
        gp4::cdecl_<0x00446a60, int>(owned);
        owned = 0;
    }
    while (node != 0) {
        uint8_t* cur = node;
        node = *(uint8_t**)(cur + 0x18);
        gp4::thiscall_<0x005cf810, void>(cur);
        gp4::cdecl_<0x00446a60, int>(cur);
    }
    self->field_174 = 0;
    gp4::thiscall_<0x005ceef0, void>(&self->member_0f4);
    gp4::thiscall_<0x005ae990, void>(&self->member_0e0);
    gp4::thiscall_<0x005ce1a0, void>(self);
}
#define V_ "ptr[0x40]:{0x1c:u32{=0x005cb680}}"
#define H_ "nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}"
#define N_ "ptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:"
GP4_IMPL(0x005bd470, FUN_005bd470, "thiscall(ptr[0x5e0]:{0xd0:" H_ ", 0x15c:u8{=0}, 0x158:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:" V_ ", 0x604:" V_ ", 0xbe4:" V_ ", 0x11c4:" V_ ", 0x17a4:" V_ "}, 0x170:u32{=0}, 0x138:u32{=0}, 0x5cc:u32{=0}, 0x174:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:nptr[0x40]:{0x10:" H_ ", 0x14:" H_ ", 0x18:u32{=0}}}}) -> void")

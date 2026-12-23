#include <gp4/gp4.h>

typedef void(__fastcall* Slot14Fn)(void* self, void* edx);

// Calls the empty routine, fills the settings (0x004cb590), calls the empty routine again and
// ends in the virtual method at vtable slot +0x14.
// FUNCTION: GP4 0x004cade0
void __fastcall FUN_004cade0(void* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    gp4::thiscall_<0x004cb590, int>(self);
    gp4::cdecl_<0x005ae990, void>();
    ((Slot14Fn)(*reinterpret_cast<void***>(self))[5])(self, 0);
}
GP4_IMPL(0x004cade0, FUN_004cade0, "thiscall(ptr[0x100]:{*bytes, 0:ptr[0x20]:{0x14:u32{=0x004cadd0}}}) -> void")

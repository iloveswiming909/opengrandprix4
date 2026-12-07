#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cb460 {
    const uint32_t* Vptr00;
    uint8_t Unknown04[0x20];
    void* Block24;
};
#pragma pack(pop)

// Destructor: sets the vtable pointer 0x005fa544, frees the block at +0x24 when set (0x00446a60), then runs the
// base destructor 0x005cad80.
// FUNCTION: GP4 0x005cb460
void __fastcall FUN_005cb460(Unknown_005cb460* self, void* /*edx*/) {
    self->Vptr00 = GP4_ARRAY(const uint32_t, 0x005fa544);
    if (self->Block24 != nullptr) {
        gp4::cdecl_<0x00446a60, int32_t>(self->Block24);
    }
    gp4::thiscall_<0x005cad80, void>(self);
}
GP4_IMPL(0x005cb460, FUN_005cb460, "thiscall(ptr[0x40]:{0x24:nptr[0x40]:bytes}) -> void")

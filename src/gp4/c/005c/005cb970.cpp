#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cb970 {
    const uint32_t* Vptr00;
    uint8_t Unknown04[0x24];
    void* Block28;
};
#pragma pack(pop)

// Destructor: sets the vtable pointer 0x005fa5b8, frees the block at +0x28 (0x00446a60), then runs the base
// destructor 0x005cad80.
// FUNCTION: GP4 0x005cb970
void __fastcall FUN_005cb970(Unknown_005cb970* self, void* /*edx*/) {
    self->Vptr00 = GP4_ARRAY(const uint32_t, 0x005fa5b8);
    gp4::cdecl_<0x00446a60, int32_t>(self->Block28);
    gp4::thiscall_<0x005cad80, void>(self);
}
GP4_IMPL(0x005cb970, FUN_005cb970, "thiscall(ptr[0x40]:{0x28:nptr[0x40]:bytes}) -> void")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005b1f60 {
    uint32_t Vptr00;
    uint8_t Unknown04[8];
    uint32_t Block0c;
    uint32_t Block10;
};
#pragma pack(pop)

// Destructor body: resets the vtable pointer and frees the two heap blocks at +0xc and +0x10
// (0x00446a60 = HeapFree on the process heap).
// FUNCTION: GP4 0x005b1f60
int32_t __fastcall FUN_005b1f60(Unknown_005b1f60* self, void* /*edx*/) {
    self->Vptr00 = 0x005f9e90;
    gp4::cdecl_<0x00446a60, int>(self->Block0c);
    return gp4::cdecl_<0x00446a60, int>(self->Block10);
}
GP4_IMPL(0x005b1f60, FUN_005b1f60, "thiscall(ptr[0x20]:{0xc:ptr[0x40]:bytes, 0x10:ptr[0x40]:bytes}) -> i32")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d4040_Item { uint8_t Unknown00[0x5e4]; };
struct Unknown_005d4040 {
    uint8_t Unknown00[0x78];
    int32_t Value78;
    uint8_t Unknown7c[0x64];
    uint8_t FlagE0;
    uint8_t Unknowne1[0x6ab];
    int32_t Current78c;
    uint8_t Unknown790[8];
    Unknown_005d4040_Item* Items798;
    uint8_t Unknown79c[0x78];
    int32_t Value814;
};
#pragma pack(pop)

// Clears the byte at +0xe0 and the global 0x00b47654; if an item is current (+0x78c != -1), calls
// 0x005c8d10 and 0x005d27c0 on it, then marks no item current.
// FUNCTION: GP4 0x005d4040
void __fastcall FUN_005d4040(Unknown_005d4040* self) {
    self->FlagE0 = 0;
    GP4_GLOBAL(int32_t, 0x00b47654) = 0;
    if (self->Current78c != -1) {
        gp4::thiscall_<0x005c8d10, int32_t>(&self->Items798[self->Current78c], self->Value78);
        gp4::thiscall_<0x005d27c0, int32_t>(&self->Items798[self->Current78c], self->Value814);
    }
    self->Current78c = -1;
}
GP4_IMPL(0x005d4040, FUN_005d4040, "thiscall(ptr[0x820]:{0*0x820/1:u8, 0x78c:u32{=0,1,0xffffffff}, 0x798:ptr[0xc00]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x38:u32{=0x005a82a0}}, 0x5e4:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x38:u32{=0x005a82a0}}}}) -> void; globals=fuzz:i32")

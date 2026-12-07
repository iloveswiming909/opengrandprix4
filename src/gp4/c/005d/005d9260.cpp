#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d9260 { uint8_t Unknown00[0x28]; int32_t Value28; uint8_t Unknown2c[0xd4]; };
#pragma pack(pop)

// FUNCTION: GP4 0x005d9260
uint8_t __fastcall FUN_005d9260(Unknown_005d9260* self, void* /*edx*/, int32_t /*unused*/) {
    gp4::thiscall_<0x005b7bf0, int32_t>(reinterpret_cast<void*>(0x00b2ea18), 2, self->Value28, 0, 0, 0);
    return 0;
}
GP4_IMPL(0x005d9260, FUN_005d9260, "thiscall(ptr[0x100]:bytes, i32) -> u8")

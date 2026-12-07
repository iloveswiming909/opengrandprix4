#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005da780 { uint8_t Unknown00[0x38]; int32_t Unknown38; uint8_t Unknown3C[4]; int32_t Unknown40; };
#pragma pack(pop)

// Sets the dwords at +0x38 and +0x40 to 1 and returns 1 (the +0x3c dword is left alone).
// FUNCTION: GP4 0x005da780
int32_t __fastcall FUN_005da780(Unknown_005da780* self, void* /*edx*/) {
    self->Unknown38 = 1;
    self->Unknown40 = 1;
    return 1;
}
GP4_IMPL(0x005da780, FUN_005da780, "thiscall(ptr[0x100]:bytes) -> i32")

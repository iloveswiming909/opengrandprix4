#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c8d10 { const uint32_t* Vptr00; };
#pragma pack(pop)

typedef int32_t (__fastcall *Unknown_005c8d10_Slot20)(Unknown_005c8d10* self, void* edx, int32_t a, int32_t b, int32_t c);

// Calls virtual slot 0x20 twice with (0, value, 0) then (1, value, 0) and returns the second result.
// FUNCTION: GP4 0x005c8d10
int32_t __fastcall FUN_005c8d10(Unknown_005c8d10* self, void* /*edx*/, int32_t value) {
    ((Unknown_005c8d10_Slot20)self->Vptr00[0x20 / 4])(self, nullptr, 0, value, 0);
    return ((Unknown_005c8d10_Slot20)self->Vptr00[0x20 / 4])(self, nullptr, 1, value, 0);
}
GP4_IMPL(0x005c8d10, FUN_005c8d10, "thiscall(ptr[0x10]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}}}, i32) -> i32")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005bbab0 { uint32_t Value00; uint8_t Unknown04[4]; void* Block08; };
#pragma pack(pop)

// Frees the heap block at +8 (0x00446a60 = HeapFree) when set, then clears the pointer.
// FUNCTION: GP4 0x005bbab0
int32_t __fastcall FUN_005bbab0(Unknown_005bbab0* self, void* /*edx*/) {
    int32_t result = 0;
    if (self->Block08 != nullptr) {
        result = gp4::cdecl_<0x00446a60, int>(self->Block08);
    }
    self->Block08 = nullptr;
    return result;
}
GP4_IMPL(0x005bbab0, FUN_005bbab0, "thiscall(ptr[0x20]:{8:nptr[0x40]:bytes}) -> i32")

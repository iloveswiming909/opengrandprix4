#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005d1f80 { uint8_t Unknown00[8]; Node_005d1f80* Next08; uint8_t Unknown0c[4]; int32_t Kind10; };
struct Unknown_005d1f80 { uint8_t Unknown00[0xc]; Node_005d1f80* Head0c; };
#pragma pack(pop)

// Returns 1 when some node of the list at +0xc (next at +8) has kind 0x0a at +0x10, else 0.
// FUNCTION: GP4 0x005d1f80
uint8_t __fastcall FUN_005d1f80(Unknown_005d1f80* self, void* /*edx*/) {
    for (Node_005d1f80* node = self->Head0c; node != nullptr; node = node->Next08) {
        if (node->Kind10 == 0xa) {
            return 1;
        }
    }
    return 0;
}
GP4_IMPL(0x005d1f80, FUN_005d1f80, "thiscall(ptr[0x20]:{0xc:nptr[0x20]:{0x8:nptr[0x20]:{0x8:nptr[0x20]:{0x8:u32{=0}, 0x10:u32{0x9,0xa,0xb}}, 0x10:u32{0x9,0xa,0xb}}, 0x10:u32{0x9,0xa,0xb}}}) -> u8")

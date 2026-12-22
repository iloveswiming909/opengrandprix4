#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005cbda0 { uint8_t Unknown00[0x18]; uint8_t Flag18; };
#pragma pack(pop)

// Copies "TRUE" (flag at +0x18 set) or "FALSE" (clear), with its terminator, into the buffer argument.
// FUNCTION: GP4 0x005cbda0
void __fastcall Class_005fa2f8_FormatBool(Unknown_005cbda0* self, void* /*edx*/, char* dest) {
    const char* src = self->Flag18 != 0 ? GP4_ARRAY(const char, 0x009ed678) : GP4_ARRAY(const char, 0x009ed670);
    int n = self->Flag18 != 0 ? 5 : 6;
    for (int i = 0; i < n; ++i) {
        dest[i] = src[i];
    }
}
GP4_IMPL(0x005cbda0, Class_005fa2f8_FormatBool, "thiscall(ptr[0x20]:{0x18:u8}, ptr[0x20]:bytes) -> void")

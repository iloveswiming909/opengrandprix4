#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0066b2f0 { uint32_t Field00; uint32_t Unknown04; uint32_t Unknown08; };
#pragma pack(pop)

// FUNCTION: GP4 0x00503070
int __cdecl FUN_00503070() {
    Unknown_0066b2f0* record = &GP4_GLOBAL(Unknown_0066b2f0, 0x0066b2f0);
    int result = 0;
    if (record->Field00 != 0) {
        do {
            result = gp4::stdcall_<0x00503f70, int>(record);
            record = record + 1;
        } while (record->Field00 != 0);
    }
    return result;
}
GP4_IMPL(0x00503070, FUN_00503070, "cdecl() -> i32; gfields={0x0066b2f0:u32{=0,1}, 0x0066b2fc:u32{=0,1}, 0x0066b308:u32{=0}}")

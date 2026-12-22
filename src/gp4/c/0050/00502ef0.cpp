#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0066b188 { uint32_t Field00; uint32_t Unknown04; uint32_t Unknown08; };
#pragma pack(pop)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00502ef0
int __cdecl MenuVarTbl_PushAllVarsToControls() {
    Unknown_0066b188* record = &GP4_GLOBAL(Unknown_0066b188, 0x0066b0c8);
    int result = 0;
    if (record->Field00 != 0) {
        do {
            result = gp4::stdcall_<0x00503f70, int>(record);
            record = record + 1;
        } while (record->Field00 != 0);
    }
    return result;
}
GP4_IMPL(0x00502ef0, MenuVarTbl_PushAllVarsToControls, "cdecl() -> i32; gfields={0x0066b0c8:u32{=0,1}, 0x0066b194:u32{=0,1}, 0x0066b1a0:u32{=0}}")

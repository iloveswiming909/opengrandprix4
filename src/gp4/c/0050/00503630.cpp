#include <gp4/gp4.h>

// Finds the argument in one of two 22-entry dword tables (chosen by g_nJoyCal_CurrentDevice) and passes
// the index (22 when absent) with id 0x1d7 to FUN_005b4b30, which also takes the index in eax.
// FUNCTION: GP4 0x00503630
void __stdcall FUN_00503630(int32_t value) {
    const int32_t* table = GP4_ARRAY(int32_t, 0x0066b8e0);
    if (GP4_GLOBAL(int32_t, 0x0082816c) == 0) {
        table = GP4_ARRAY(int32_t, 0x0066b880);
    }
    int32_t index = 0;
    do {
        if (table[index] == value) {
            break;
        }
        ++index;
    } while (index < 0x16);
    gp4::Regs c = {};
    c.eax = (uint32_t)index;
    c.ecx = (uint32_t)value;
    c.edx = (uint32_t)table;
    const uint32_t args[2] = {0x1d7, (uint32_t)index};
    gp4::call_regs_cdecl(0x005b4b30, c, args);
}
GP4_IMPL(0x00503630, FUN_00503630, "stdcall(i32[0..30]) -> void; gfields={0x0082816c:u32{=0,1}, 0x0066b880*22/4:u32[0..30], 0x0066b8e0*22/4:u32[0..30]}")

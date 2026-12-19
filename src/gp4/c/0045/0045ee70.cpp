#include <gp4/gp4.h>

// Returns element `index` of the dword array at 0x009fb3f8.
// FUNCTION: GP4 0x0045ee70
uint32_t __cdecl GetShader(int index) { return GP4_ARRAY(uint32_t, 0x009fb3f8)[index]; }
GP4_IMPL(0x0045ee70, GetShader, "cdecl(i32[0..15]) -> u32; globals=fuzz:i32")

#include <gp4/gp4.h>

#define g_nDriverSelect_SelectedDriverIndex GP4_GLOBAL(uint32_t, 0x00823694)

// FUNCTION: GP4 0x00503500
void __cdecl DriverSelect_FetchSelectedDriverIndexFromGui() {
    const uint32_t index = *reinterpret_cast<const uint32_t*>(
        static_cast<uintptr_t>(gp4::cdecl_<0x005b4bb0, int32_t>(1)));
    g_nDriverSelect_SelectedDriverIndex = index;
    if (index >= 0x16u) {
        g_nDriverSelect_SelectedDriverIndex = 0;
    }
}
GP4_IMPL(0x00503500, DriverSelect_FetchSelectedDriverIndexFromGui, "cdecl() -> void; gfields={0x00b2dd0c:ptr[0x700]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 0x20:i32[-1..4], 0x28:nptr[0x20]:u32{=0,1,2,3,4,5,6,7}}, 0x14:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,21,22,23,100}}}, 0x00b36b0c*8/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3ab10:i32[0..40]}")

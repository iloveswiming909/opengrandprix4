#include <gp4/gp4.h>

// Specular tables in the D3D scale: sets the parameter-set selector 0x0098675c to 2, the D3D-scale
// flag 0x009beb69 and clears the skip-table-B flag 0x009beb6a, then rebuilds the tables
// (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0050b5f7
void __cdecl Light_BuildSpecTables_D3D_Sets3and2(void) {
    GP4_GLOBAL(int32_t, 0x0098675c) = 2;
    GP4_GLOBAL(uint8_t, 0x009beb69) = 0xff;
    GP4_GLOBAL(uint8_t, 0x009beb6a) = 0;
    gp4::cdecl_<0x0050b27e, void>();
}
GP4_IMPL(0x0050b5f7, Light_BuildSpecTables_D3D_Sets3and2, "cdecl() -> void; globals=fuzz:i32; gfields={0x008911f6:u16, 0x008911f8:u16, 0x0098674c*4/4:u32{=2}, 0x0098673c:i32{=0x8000}, 0x00986740:i32{=0xffff8000}, 0x00986744:i32{=0x8000}, 0x00986748:i32{=0xffff8000}, 0x00986764:i32{=0x4000}, 0x009866ec*4/4:i32{=0}, 0x009866fc:i32{=0x8000}, 0x00986700:i32{=0xffff8000}, 0x00986704:i32{=0x8000}, 0x00986708:i32{=0xffff8000}, 0x0098670c*4/4:i32{=0x8000}, 0x0098671c*4/4:u32{=1}, 0x0098672c*4/4:i32{=0x8000}}; maxinsn=50000000; wall=3600")

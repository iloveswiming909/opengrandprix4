#include <gp4/gp4.h>

#define g_anGfxCfg_Settings_0x11f GP4_GLOBAL(int32_t, 0x00a662b8)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_anGfxCfg_Settings_0x11f.
// FUNCTION: GP4 0x00478120
int __cdecl GfxCfg_ApplyMenuToggleBytesAndSave() {
    if (g_anGfxCfg_Settings_0x11f != 0) {
        return g_anGfxCfg_Settings_0x11f;
    }
    GP4_GLOBAL(uint32_t, 0x00a66388) = GP4_GLOBAL(uint8_t, 0x007ad835) != 0;
    GP4_GLOBAL(uint32_t, 0x00a663cc) = GP4_GLOBAL(uint8_t, 0x007ad836) != 0;
    GP4_GLOBAL(uint32_t, 0x00a663ac) = GP4_GLOBAL(uint8_t, 0x007ad837) != 0;
    GP4_GLOBAL(uint32_t, 0x00a66368) = GP4_GLOBAL(uint8_t, 0x007ad838) != 0;
    GP4_GLOBAL(uint32_t, 0x00a663bc) = GP4_GLOBAL(uint8_t, 0x007ad839) != 0;
    GP4_GLOBAL(uint32_t, 0x00a664b4) = GP4_GLOBAL(uint8_t, 0x007ad83a) != 0;
    gp4::cdecl_<0x00478950, int>();
    return gp4::cdecl_<0x004b2cc0, int>(0, 0, 0);
}
GP4_IMPL(0x00478120, GfxCfg_ApplyMenuToggleBytesAndSave, "cdecl() -> i32; gfields={0x00a662b8:u32{=0,1}, 0x007ad835:u8{=0,1}, 0x007ad836:u8{=0,1}, 0x007ad837:u8{=0,1}, 0x007ad838:u8{=0,1}, 0x007ad839:u8{=0,1}, 0x007ad83a:u8{=0,1}}; maxinsn=100000000; wall=3600")

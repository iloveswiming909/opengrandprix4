#include <gp4/gp4.h>

// Snapshots renderer state (three dwords, three sign-extended words and the result of 0x00435521) into the
// block at 0x00a69878, then runs the pass 0x00493fe0.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005106a4
void __cdecl ViewBridge_SetCameraFromLive(void) {
    GP4_GLOBAL(uint32_t, 0x00a69878) = GP4_GLOBAL(uint32_t, 0x007a8dd4);
    GP4_GLOBAL(uint32_t, 0x00a6987c) = GP4_GLOBAL(uint32_t, 0x007a8dd8);
    GP4_GLOBAL(uint32_t, 0x00a69880) = GP4_GLOBAL(uint32_t, 0x007a8ddc);
    GP4_GLOBAL(int32_t, 0x00a69884) = GP4_GLOBAL(int16_t, 0x00679b5e);
    GP4_GLOBAL(int32_t, 0x00a69888) = GP4_GLOBAL(int16_t, 0x00679b5c);
    GP4_GLOBAL(int32_t, 0x00a6988c) = GP4_GLOBAL(int16_t, 0x00891510);
    gp4::Regs r = {};
    gp4::call_regs(0x00435521, r);
    GP4_GLOBAL(uint32_t, 0x00a69890) = r.eax;
    gp4::cdecl_<0x00493fe0, void>();
}
GP4_IMPL(0x005106a4, ViewBridge_SetCameraFromLive, "cdecl() -> void; globals=fuzz:i32; gfields={0x00645950:i32{0,1,2,-1}, 0x007a8dd4:u32{=0x32}, 0x007a8dd8:u32{=0xfffffd12}, 0x007a8ddc:u32{=0x28}, 0x00679b5e:i16{=0x4000,0x7000}, 0x00679b5c:i16{=0x4000,0x7000}, 0x00891510:i16{=0x4000,0x7000}, 0x00a6e21c:u8{0x00,0x80,0xc0,0x55}, 0x00a4f5b8:u32{=0,1}, 0x00a4dc28:ptr[0x24a8]:{8:ptr[16]:com=IDirect3DDevice8, 0x20d8:u8{=1}}, 0x00a533f8:f32{=10.0,4000.0}, 0x00a532a0:f32{=0.3,1.2}, 0x00a53290:f32{=0.3,1.2}, 0x00a4fbc0:f32{=0.2,2.0}, 0x00645958:f32{=0.2,2.0}, 0x00a51348*16/4:f32}")

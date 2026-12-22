#include <gp4/gp4.h>

// pushal wrapper: copies table entries selected by the stack index (dword, word and mixed tables at
// 0x00853f5c..) plus the result of 0x00435521 into the block at 0x00a69878 and runs the pass 0x00493fe0.
// pushal/popal keep every register, so r is returned untouched.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x005105ec
void __cdecl ViewBridge_SetCameraFromSlot_Stdcall(gp4::Regs* r) {
    (void)r;
    const int32_t index = GP4_REGS_ARG(0, int32_t);
    GP4_GLOBAL(uint32_t, 0x00a69878) = GP4_ARRAY(uint32_t, 0x00853f5c)[index];
    GP4_GLOBAL(uint32_t, 0x00a6987c) = GP4_ARRAY(uint32_t, 0x00853f68)[index];
    GP4_GLOBAL(uint32_t, 0x00a69880) = GP4_ARRAY(uint32_t, 0x00853f74)[index];
    GP4_GLOBAL(int32_t, 0x00a69884) = GP4_ARRAY(int16_t, 0x00853ffe)[index];
    GP4_GLOBAL(int32_t, 0x00a69888) = GP4_ARRAY(int16_t, 0x00853ff8)[index];
    GP4_GLOBAL(int32_t, 0x00a6988c) = GP4_ARRAY(int16_t, 0x00854004)[index];
    gp4::Regs c = {};
    gp4::call_regs(0x00435521, c);
    GP4_GLOBAL(uint32_t, 0x00a69890) = c.eax;
    GP4_GLOBAL(uint32_t, 0x00a69894) = *reinterpret_cast<uint32_t*>(0x00853fd4 + index * 2);
    GP4_GLOBAL(uint32_t, 0x00a69898) = *reinterpret_cast<uint32_t*>(0x00853fe0 + index * 2);
    GP4_GLOBAL(uint32_t, 0x00a6989c) = *reinterpret_cast<uint32_t*>(0x00853fec + index * 2);
    gp4::cdecl_<0x00493fe0, void>();
}
GP4_IMPL(0x005105ec, ViewBridge_SetCameraFromSlot_Stdcall, "regs(eax:u32, edx:u32, arg0:i32[0..2]) -> (eax, edx); pop=4; globals=fuzz:i32; gfields={0x00645950:i32{0,1,2,-1}, 0x00a6e21c:u8{0x00,0x80,0xc0,0x55}, 0x00a4f5b8:u32{=0,1}, 0x00a4dc28:ptr[0x24a8]:{8:ptr[16]:com=IDirect3DDevice8, 0x20d8:u8{=1}}, 0x00a533f8:f32{=10.0,4000.0}, 0x00a532a0:f32{=0.3,1.2}, 0x00a53290:f32{=0.3,1.2}, 0x00a4fbc0:f32{=0.2,2.0}, 0x00645958:f32{=0.2,2.0}, 0x00a51348*16/4:f32}")

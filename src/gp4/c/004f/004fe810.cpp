#include <gp4/gp4.h>

// Sets the finishing position of one row of the lap chart: converts the text into a short buffer
// (8 bytes), sets the colour from 0x00669ee8, then draws the text.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004fe810
void __stdcall LapChartGui_SetFinishPosRow(int row, int text) {
    char buf[8];
    gp4::stdcall_<0x004fdd40, void>(text, buf, 8, 0);
    int column = row - 0x23;
    gp4::cdecl_<0x005b4e30, void>(0x15e9, column, GP4_GLOBAL(uint32_t, 0x00669ee8));
    gp4::cdecl_<0x005b4620, void>(0x15e9, column, 0, buf);
}
GP4_IMPL(0x004fe810, LapChartGui_SetFinishPosRow, "stdcall(i32[35..50], ptr[0x20]:{0:u8{=0x41,0x42,0}, 1:u8{=0x41,0x0a,0x20,0}, 2:u8{=0x42,0x1f,0}}) -> void; gfields={0x00669ee8:u32, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b42cd0:ptr[0x400]:{0:ptr[0x50]:{0x20:u32{=0x005a8350}}, 0x30:i32{=0xf,0,1}, 0x3c4:i32[0..3], 0x3c8:ptr[0x10]:i32[0..0x38]}, 0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 8:i32[0..40], 0x18:i32[0..5], 0x20:i32[-1..4], 0x28:nptr[0x40]:i32[0..31], 0x30:u8}}, 0x00b36b0c*0x80/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3aacc*0x10/4:nptr[0x10]:{0:u32{=0}}, 0x00b36ac8:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff}, 0x00b3ab10:i32{=0,1,2,3,5,40,0xffd,0xffe,0xfff},0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}}}")

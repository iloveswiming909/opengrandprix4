#include <gp4/gp4.h>

// Draws the track information panel for one entry: 232-byte text records and 12-byte track records.
// FUNCTION: GP4 0x004ff760
void __stdcall FUN_004ff760(int32_t index) {
    gp4::cdecl_<0x005b4650, void>(0x1544);
    gp4::stdcall_<0x004ff7a0, void>(0x1544, GP4_ARRAY(char, 0x007ab760) + index * 0xe8,
                                    GP4_ARRAY(uint8_t, 0x007c3ae4) + index * 12, index);
}
GP4_IMPL(0x004ff760, FUN_004ff760, "stdcall(i32[0..3]) -> void; globals=layout=items_0054d7c0+script_0053afa7+script_0054d798+script_0052ad37; gfields={0x007ad8ac:u16{=0,1,0xffff}, 0x00838236*4/4:u32{=0x0066a0ec,0x0066a0f4}, 0x00838346*4/4:u32{=0x0066a0ec,0x0066a0f4}, 0x00836286:u32{=0x0066a0ec}, 0x0083841e:u32{=0x0066a0f4}, 0x00838422:u32{=0x0066a0ec}, 0x00838672:u32{=0x0066a0f4}, 0x00b2dd0c:nptr[0x58]:bytes, 0x00b42a3c:ptr[0x400]:{0x30:i32{=0xf,0xf,0xf,0}, 0x164:i32[0..6], 0x3c4:i32{=0,2,5,6,6,6}, 0x3c8:ptr[0x20]:i32[0..3], 0x3d4:ptr[0x40]:bytes}, 0x00b471c4:ptr[0x100]:{0x10*57/4:nptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,4,5}, 8:i32[0..40], 0x18:i32[0..5], 0x20:i32[-1..4], 0x28:ptr[0x40]:i32[0..31], 0x30:u8}}, 0x00b36b0c*0x80/4:nptr[0x10]:{0:u32{=0,0x12345678}}, 0x00b3aacc*0x10/4:nptr[0x10]:{0:u32{=0}}, 0x00b36ac8:i32{=0,1,2,3,5,40}, 0x00b3ab10:i32{=0,1,2,3,5,40}, 0x00b308e0*4/4:nptr[0x20]:{0x10:nptr[0x10]:{0:nptr[0x10]:{0:nptr[0x10]:{0:u32{=0}}}}}}")

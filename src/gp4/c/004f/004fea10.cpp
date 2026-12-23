#include <gp4/gp4.h>

#define g_apText_PtrByTextId GP4_ARRAY(const char*, 0x00835846)

// Formats the text 0x13f followed by the text 0x140 (when both byte pairs 0x0081d60a/0b and 0x0081d613/14 match)
// or 0x141, and shows the result in the text item 0x2db.
// FUNCTION: GP4 0x004fea10
void __cdecl FUN_004fea10() {
    char buffer[0x40];
    int32_t textId = 0x141;
    if (GP4_GLOBAL(uint8_t, 0x0081d60a) == GP4_GLOBAL(uint8_t, 0x0081d60b) &&
        GP4_GLOBAL(uint8_t, 0x0081d613) == GP4_GLOBAL(uint8_t, 0x0081d614)) {
        textId = 0x140;
    }
    gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x006604ac), GP4_GLOBAL(const char*, 0x00835d42),
                                 g_apText_PtrByTextId[textId]);
    gp4::cdecl_<0x005b4b50, void>(0x2db, buffer);
}
GP4_IMPL(0x004fea10, FUN_004fea10, "cdecl() -> void; gfields={0x0081d60a:u8{=0,1}, 0x0081d60b:u8{=0,1}, 0x0081d613:u8{=0,1}, 0x0081d614:u8{=0,1}, 0x00835d42:ptr[0x10]:{0:u8{=0x41,0x42,0}, 1:u8{=0x41,0}}, 0x00835d46:ptr[0x10]:{0:u8{=0x42,0x43,0}, 1:u8{=0x44,0}}, 0x00835d4a:ptr[0x10]:{0:u8{=0x45,0x46,0}, 1:u8{=0x47,0}}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=3,3,5}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x40]:bytes, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")

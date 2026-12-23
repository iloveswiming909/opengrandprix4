#include <gp4/gp4.h>

#define DAT_005f04d8 GP4_GLOBAL(float, 0x005f04d8)

// Colours the menu gauge control tagged `tag` with the 15-bit colour, then walks its item list: items of
// kind 1 and 4 get the value 0x28 - level, items of kind 3 the text "%1.1f" of level scaled.
// FUNCTION: GP4 0x00503550
void __stdcall FUN_00503550(int32_t tag, uint32_t level, uint32_t colour) {
    const int32_t id = gp4::stdcall_<0x004fd5b0, int32_t>(0x00668238, tag);
    if (id < 0) return;
    const uint32_t rgb = ((((colour & 0xfffffc00u) | 0xffff8000u) << 3 | (colour & 0x3e0u)) << 3 | (colour & 0x1fu)) << 3;
    gp4::cdecl_<0x005b46b0, void>(id, 3, rgb);
    for (const int32_t* item = reinterpret_cast<const int32_t*>(gp4::cdecl_<0x005b4d40, int32_t>(id)); *item != 0;
         ++item) {
        switch (gp4::cdecl_<0x005b4d60, uint32_t>(*item)) {
            case 1:
            case 4:
                gp4::cdecl_<0x005b4b30, void>(*item, static_cast<int32_t>(0x28 - level));
                break;
            case 3: {
                char text[24];
                gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0066b954),
                                             static_cast<double>(level) * DAT_005f04d8);
                gp4::cdecl_<0x005b4b50, void>(*item, static_cast<const char*>(text));
                break;
            }
        }
    }
}
GP4_IMPL(0x00503550, FUN_00503550, "stdcall(u32{=0,1,2,3}, u32[0..0x50], u32) -> void; gfields={0x00668238*8/4:u32{=1,2,3}, 0x00668258:u32{=0}, 0x00b2dd0c:ptr[0x2800]:bytes, 0x00b3d52c*4/4:ptr[0x400]:{0:ptr[0x80]:{0x20:u32{=0x005a8350}, 0x5c:u32{=0x005c9920}}, 0xd0*4/4:u32{=0}, 0x3c4:i32[0..4], 0x3c8:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}, 0x00b471c4:ptr[0x100]:{0x10*8/4:ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=0,1,2,3,4,5}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x40]:bytes, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")

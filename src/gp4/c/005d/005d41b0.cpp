#include <gp4/gp4.h>

// Opens the menu video item's Bink file into the embedded video object at +0xe0 (volume taken from
// 0x005bc210 on the object at 0x00b30498), then updates the item through 0x005ced80, whose st0 result
// is passed back to the caller.
// FUNCTION: GP4 0x005d41b0
double __fastcall MenuVideoItem_OpenVideo(uint8_t* self) {
    const float volume =
        gp4::thiscall_<0x005bc210, float>(GP4_ARRAY(uint8_t, 0x00b30498));
    gp4::thiscall_<0x005da020, int>(self + 0xe0,
        *reinterpret_cast<int32_t*>(self + 0x28), *reinterpret_cast<int32_t*>(self + 0x64),
        *reinterpret_cast<int32_t*>(self + 0x68), *reinterpret_cast<int32_t*>(self + 0x6c),
        *reinterpret_cast<int32_t*>(self + 0x70), *reinterpret_cast<int32_t*>(self + 0x74),
        *reinterpret_cast<const char**>(self + 0x2bc), volume);
    return gp4::thiscall_<0x005ced80, double>(self);
}
GP4_IMPL(0x005d41b0, MenuVideoItem_OpenVideo,
    "thiscall(ptr[0x930]:{0x124:ptr[0x800]:bytes,0x48:u32{=0},0x4c:u32{=0},0x88:f32{=1.0,0.5,3.0},0x90:f32{=2.0,-0.25},"
    "0x2bc:nptr[0x100]:{0x40:u8{=0}}}) -> f64; globals=layout=d3ddev_00b2e808; "
    "gfields={0x00b2e598:u32{=0x17,0x16}, 0x009ed5dc:u32{=0x009ed5e0,0x009edbb8}, "
    "0x009ed5d4:u32{=0x009ed5e0}}; emu=skip:win32 _BinkOpen@8+_BinkSetVolume@12")

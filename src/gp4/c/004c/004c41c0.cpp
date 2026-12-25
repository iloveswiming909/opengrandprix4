#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_0088ff46 GP4_GLOBAL(uint8_t, 0x0088ff46)
#define DAT_0088ff40 GP4_GLOBAL(uint32_t, 0x0088ff40)
#define DAT_007ad88e GP4_GLOBAL(uint8_t, 0x007ad88e)
#define DAT_00a532c0 GP4_GLOBAL(uint32_t, 0x00a532c0)
#define DAT_005f09dc GP4_GLOBAL(float, 0x005f09dc)
#define DAT_005f0c58 GP4_GLOBAL(float, 0x005f0c58)

// y moved down by a fraction of the screen height (0x00a532c0).
static __forceinline float OffsetByScreenHeight(float y, float fraction) {
    using namespace gp4::x87;
    return narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(DAT_00a532c0))) * ext_f32(fraction) +
                      ext_f32(y));
}

// Draws one warning icon (sprite kind 10); the callee leaves the icon's x edge in st0, unused here.
static __forceinline void AddIcon(uint8_t* self, int32_t x, float y, uint32_t uvOffset) {
    gp4::thiscall_<0x004bf160, float>(self, 10, x, y, self + uvOffset, 0);
}

// FUNCTION: GP4 0x004c41c0
void __fastcall CGP4TVOverlay_AddWarningIconColumn(uint8_t* self, void* /*edx*/, int32_t x, float y) {
    if (DAT_0088ff46 != 0)
        return;
    if (DAT_0088ff40 != 0 || DAT_007ad88e != 0)
        y = OffsetByScreenHeight(y, DAT_005f09dc);
    if (self[0x1b14] != 0) {
        AddIcon(self, x, y, 0x1930);
        y = OffsetByScreenHeight(y, DAT_005f0c58);
    }
    if (self[0x1b15] != 0) {
        AddIcon(self, x, y, 0x1950);
        y = OffsetByScreenHeight(y, DAT_005f0c58);
    }
    if (self[0x1b16] != 0) {
        AddIcon(self, x, y, 0x1970);
        y = OffsetByScreenHeight(y, DAT_005f0c58);
    }
    if (self[0x1b17] != 0) {
        AddIcon(self, x, y, 0x19b0);
        y = OffsetByScreenHeight(y, DAT_005f0c58);
    }
    if (self[0x1b18] != 0)
        AddIcon(self, x, y, 0x1990);
}
GP4_IMPL(0x004c41c0, CGP4TVOverlay_AddWarningIconColumn,
         "thiscall(ptr[0x1b20]:{0:ptr[0x2000]:{*bytes, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f7c:i32{=0,1,2}, 0x1f9c:u8{=0,1,0x80}}, 0x24:i32{=0,1,2}, 0x28:i32{=0,1,2}, 0x64:ptr[0x100]:bytes, 0x68:f32{=1.0,0.7,1.25,0.1}, 0xe40:u32, 0xe44:u32, 0xe48:u32, 0x1930*64/4:f32{=0.0,1.0,0.5,0.25,0.1}, 0x1b14:u8{=0,1}, 0x1b15:u8{=0,1}, 0x1b16:u8{=0,1}, 0x1b17:u8{=0,1}, 0x1b18:u8{=0,1}}, i32, f32{=0.0,2.5,-7.75,480.0,0.3,33554432.0}) -> void; globals=fuzz:i32; gfields={0x0088ff46:u8{=0,0,0,1}, 0x0088ff40:u32{=0,1}, 0x007ad88e:u8{=0,1}}")

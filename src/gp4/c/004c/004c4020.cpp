#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_00a532bc GP4_GLOBAL(uint32_t, 0x00a532bc)
#define DAT_00a532c0 GP4_GLOBAL(uint32_t, 0x00a532c0)
#define DAT_005f0c48 GP4_GLOBAL(double, 0x005f0c48)
#define DAT_005f0c50 GP4_GLOBAL(double, 0x005f0c50)

// Draws the car schematic (sprite kind 8), then one overlay part for each damage flag set.
// FUNCTION: GP4 0x004c4020
void __fastcall CGP4TVOverlay_AddDamageSchematic(uint8_t* self, void* /*edx*/, int32_t x, int32_t y, uint32_t flags) {
    using namespace gp4::x87;
    gp4::thiscall_<0x004bf160, float>(self, 8, x, y, self + 0x17b0, 1);
    gp4::thiscall_<0x0044d310, void>(*reinterpret_cast<void**>(self), 0, 4, 2);
    gp4::thiscall_<0x0044d310, void>(*reinterpret_cast<void**>(self), 0, 5, 2);
    gp4::thiscall_<0x0044d310, void>(*reinterpret_cast<void**>(self), 0, 6, 0);
    gp4::thiscall_<0x0044d290, void>(*reinterpret_cast<void**>(self), 0x8d, 0);
    gp4::thiscall_<0x0044d310, void>(*reinterpret_cast<void**>(self), 0, 1, 2);
    gp4::thiscall_<0x0044d310, void>(*reinterpret_cast<void**>(self), 0, 2, 2);
    gp4::thiscall_<0x0044d310, void>(*reinterpret_cast<void**>(self), 0, 3, 0);
    const uint32_t screenWidth = DAT_00a532bc;
    const uint32_t screenHeight = DAT_00a532c0;
    const float width = narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(screenWidth))) *
                                   ext(DAT_005f0c50) * ext_f32(*reinterpret_cast<float*>(self + 0x68)));
    const float height = narrow_f32(ext_i64(static_cast<int64_t>(static_cast<uint64_t>(screenHeight))) *
                                    ext(DAT_005f0c48));
    if (flags & 0x80)
        gp4::thiscall_<0x004c3c90, void>(self, x, y, width, height, 1);
    if (flags & 0x40)
        gp4::thiscall_<0x004c3c90, void>(self, x, y, width, height, 2);
    if (flags & 0x20)
        gp4::thiscall_<0x004c3c90, void>(self, x, y, width, height, 3);
    if (flags & 0x10)
        gp4::thiscall_<0x004c3c90, void>(self, x, y, width, height, 4);
    if (flags & 8)
        gp4::thiscall_<0x004c3c90, void>(self, x, y, width, height, 6);
    if (flags & 4)
        gp4::thiscall_<0x004c3c90, void>(self, x, y, width, height, 5);
    if ((flags & 2) || (flags & 0x8000))
        gp4::thiscall_<0x004c3c90, void>(self, x, y, width, height, 7);
    if ((flags & 1) || (flags & 0x4000))
        gp4::thiscall_<0x004c3c90, void>(self, x, y, width, height, 8);
}
GP4_IMPL(0x004c4020, CGP4TVOverlay_AddDamageSchematic, "thiscall(ptr[0x1a00]:{*bytes, 0:ptr[0x2000]:{*bytes, 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1f7c:i32{=0,1,2}, 0x1f9c:u8{=0,1,0x80}}, 0x24:i32{=0,1,2}, 0x28:i32{=0,1,2}, 0x64:ptr[0x100]:bytes, 0x68:f32{=1.0,0.5,1.3}, 0x17b0*82/4:f32{=0.0,1.0,0.25,0.5,3.0,100.0,-7.3,0.1}}, i32, i32, i32) -> void; gfields={0x00a532bc:u32{=640,800,1024,0x80000001}, 0x00a532c0:u32{=480,600,768}}")

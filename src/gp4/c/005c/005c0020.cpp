#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005c0020 { uint8_t Unknown00[0x158]; void* Object158; };
#pragma pack(pop)

// If an object is held at +0x158, runs FUN_005d0540 on it when the flag is set, else FUN_005d0200.
// FUNCTION: GP4 0x005c0020
void __fastcall FUN_005c0020(Unknown_005c0020* self, void* /*edx*/, uint8_t flag) {
    void* object = self->Object158;
    if (object != 0) {
        if (flag != 0) {
            gp4::thiscall_<0x005d0540, int>(object);
        } else {
            gp4::thiscall_<0x005d0200, int>(object);
        }
    }
}
GP4_IMPL(0x005c0020, FUN_005c0020, "thiscall(ptr[0x160]:{0x158:nptr[0x1da8]:layout=labelwheel_005d0200}, u32{=0,1,0x100,0x101}) -> void; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}}")

#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005b7320_Cam { uint8_t Unknown00[0x24]; float X24; float Y28; uint32_t Flag2c; uint32_t Raw30; uint32_t Raw34; };
struct Unknown_005b7320 { uint8_t Unknown00[8]; Unknown_005b7320_Cam* Cam08; uint8_t Unknown0c[0x26bc]; Unknown_005b7320_Cam* Other26c8; };
#pragma pack(pop)

// Forwards a pair of coordinates and the camera position (+0x24/+0x28) to 0x005b9ea0 on the object 0x00b475c8:
// scaled differences to the other camera when +0x2c is zero, else the raw values at +0x30/+0x34.
// FUNCTION: GP4 0x005b7320
void __fastcall FUN_005b7320(Unknown_005b7320* self, void* /*edx*/) {
    Unknown_005b7320_Cam* cam = self->Cam08;
    if (cam->Flag2c == 0) {
        Unknown_005b7320_Cam* other = self->Other26c8;
        const gp4::x87::Ext scale = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fa0cc));
        float y = gp4::x87::narrow_f32((gp4::x87::ext_f32(other->Y28) - gp4::x87::ext_f32(cam->Y28)) * scale);
        float x = gp4::x87::narrow_f32((gp4::x87::ext_f32(other->X24) - gp4::x87::ext_f32(cam->X24)) * scale);
        gp4::thiscall_<0x005b9ea0, int>((void*)0x00b475c8, x, y, cam->X24, cam->Y28, 0, 0, 0);
    } else {
        gp4::thiscall_<0x005b9ea0, int>((void*)0x00b475c8, cam->Raw30, cam->Raw34, cam->X24, cam->Y28, 0, 0, 0);
    }
}
GP4_IMPL(0x005b7320, FUN_005b7320, "thiscall(ptr[0x26d0]:{8:ptr[0x40]:{0x24:f32[-100..100], 0x28:f32[-100..100], 0x2c:u32{=0,1}, 0x30:f32[-100..100], 0x34:f32[-100..100]}, 0x26c8:ptr[0x40]:{0x24:f32[-100..100], 0x28:f32[-100..100]}}) -> void; globals=layout=d3ddev_00b2e808+viewstack_00b475c8")

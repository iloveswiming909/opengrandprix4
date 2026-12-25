#include <gp4/gp4.h>

// Runs 0x005c4d00 on the nine 12-byte entries at +0x2e4, then 0x005c44b0 on each node of the
// list at +0x104 (next pointer at node +0x3c).
// FUNCTION: GP4 0x005c53d0
void __fastcall FUN_005c53d0(uint8_t* self) {
    uint8_t* node = *reinterpret_cast<uint8_t**>(self + 0x104);
    uint8_t* entry = self + 0x2e4;
    int count = 9;
    do {
        gp4::thiscall_<0x005c4d00, void>(entry);
        entry += 0xc;
    } while (--count != 0);
    for (; node != 0; node = *reinterpret_cast<uint8_t**>(node + 0x3c)) {
        gp4::thiscall_<0x005c44b0, int>(node, self);
    }
}
GP4_IMPL(0x005c53d0, FUN_005c53d0, "thiscall(ptr[0x390]:{*bytes, 0x7c:u32{=0}, 0x84:f32{=1.0,2.0}, 0x88:f32{=1.0,2.0}, 0x90:f32{=640.0}, 0xf8:u32{=1,2}, 0x104:nptr[0x44]:{0xc:f32{=0.0}, 0x10:f32{=0.0}, 0x1c:f32{=0.0}, 0x20:f32{=0.0}, 0x30:ptr[16]:{*bytes, 15:u8{=0}}, 0x34:u32{=0}, 0x3c:nptr[0x44]:{0xc:f32{=0.0}, 0x10:f32{=0.0}, 0x1c:f32{=0.0}, 0x20:f32{=0.0}, 0x30:ptr[16]:{*bytes, 15:u8{=0}}, 0x3c:u32{=0}}}, 0x2b8:f32{=1.0}, 0x2c0:f32{=640.0}, 0x2e4*9/0xc:nptr[0x5e0]:{0:u32{=0x005fa138}}, 0x2e8*9/0xc:nptr[0x5e0]:{0:u32{=0x005fa138}}, 0x2ec*9/0xc:u32{=0,1}, 0x384:u32{=0,1}}) -> void; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off")

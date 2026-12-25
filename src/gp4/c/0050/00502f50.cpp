#include <gp4/gp4.h>

// FUNCTION: GP4 0x00502f50
void __cdecl FUN_00502f50() {
    if (*gp4::cdecl_<0x005b4bb0, int*>(0x1fc) != 0) {
        gp4::cdecl_<0x005b4da0, void>(0x604, 1);
    } else {
        gp4::cdecl_<0x005b4da0, void>(0x604, 0);
    }
}
GP4_IMPL(0x00502f50, FUN_00502f50, "cdecl() -> void; gfields={0x00b2dd0c:ptr[0x2800]:{0x26c8:u32{=0}},0x00b3ed3c:u32{=0}, 0x00b471c4:ptr[0x808]:{0x800:ptr[0x40]:{4:u32{=3}, 0x24:ptr[8]:{0:u32{=0,1,0xffffffff}}}}}")

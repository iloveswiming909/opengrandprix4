#include <gp4/gp4.h>

#define DAT_009fb3e4 GP4_GLOBAL(void*, 0x009fb3e4)

// Queues a fixed set of render states and texture stage states on the D3D device object, then
// runs 0x0044cb50 on it (tail call).
// FUNCTION: GP4 0x00448130
int __cdecl FUN_00448130()
{
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, 0x8d, 1);
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, 0x91, 0);
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, 0x93, 0);
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, 0x92, 0);
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, 0x94, 0);
    gp4::thiscall_<0x0044d310, int>(DAT_009fb3e4, 0, 0xb, 0);
    gp4::thiscall_<0x0044d310, int>(DAT_009fb3e4, 0, 0xd, 1);
    gp4::thiscall_<0x0044d310, int>(DAT_009fb3e4, 0, 0xe, 1);
    gp4::thiscall_<0x0044d310, int>(DAT_009fb3e4, 1, 0xb, 1);
    gp4::thiscall_<0x0044d310, int>(DAT_009fb3e4, 1, 0xd, 1);
    gp4::thiscall_<0x0044d310, int>(DAT_009fb3e4, 1, 0xe, 1);
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, 0x2f, 0);
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, 0x1d, 0);
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, 7, 1);
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, 0x17, 4);
    return gp4::thiscall_<0x0044cb50, int>(DAT_009fb3e4);
}
GP4_IMPL(0x00448130, FUN_00448130, "cdecl() -> i32; gfields={0x009fb3e4:ptr[0x2000]:{0x34*8/4:i32{=0,1,2}, 0x8c:i32{=0,1,2,3}, 0x434*8/1:u8, 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0x58a:u8{=0xff,0xff,3}, 0xe74:u8[0..200], 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}}}")

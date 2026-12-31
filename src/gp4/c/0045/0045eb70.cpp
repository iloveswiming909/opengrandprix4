#include <gp4/gp4.h>

typedef void(__thiscall* DrawMethod_t)(void** self, void* device);

#define g_apSceneItems GP4_ARRAY(void**, 0x009fb3f8)  // 20 entries, some empty
#define g_pItemDevice GP4_GLOBAL(void*, 0x009fb44c)

// Resets the device's cached state before the first method of each item in the table runs on it.
// FUNCTION: GP4 0x0045eb70
void __cdecl FUN_0045eb70() {
    for (int i = 0; i < 20; i++) {
        if (g_apSceneItems[i] == 0) continue;
        gp4::thiscall_<0x0044a980, void>(g_pItemDevice);
        gp4::thiscall_<0x0044cc80, int>(g_pItemDevice);
        gp4::thiscall_<0x0044d440, int>(g_pItemDevice);
        void** item = g_apSceneItems[i];
        ((DrawMethod_t)*(void**)*item)(item, g_pItemDevice);
    }
}
GP4_IMPL(0x0045eb70, FUN_0045eb70,
         "cdecl() -> void; gfields={0x009fb3f8*3/0x24:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x0045ef40,0x004614b0}}},"
         " 0x009fb44c:ptr[0x2ba0]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1},"
         " 0x674*256/8:u32{=0,1}, 0xe78*256/4:u32{=0,1}, 0x1778*256/8:u32{=0,1}, 0x1fa8:ptr[0x50]:bytes,"
         " 0x434*256/1:i8[-1..1], 0x1278*256/1:i8[-1..1], 0x1f9c*8/1:u8[0..3], 0x1fa4:u8[0..1], 0x1fac:u8[0..1],"
         " 0xe74:u8[0..6], 0x1f78:u8[0..6], 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x559:u8{=0,1,2},"
         " 0x55c:u32{=0,1}, 0x560:u32{=0,1}, 0x564:u32{=0,1}, 0x568:u32{=0,1}, 0x678*3/8:u8{=0,1,2},"
         " 0x1f7c*8/4:u32{=0}, 0x574*256/1:u8{=0xff,0xff,0,1}}}")

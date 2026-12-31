#include <gp4/gp4.h>

#define g_abLight_SpecTableA_256x256 GP4_ARRAY(uint8_t, 0x00996768)
#define g_abLight_SpecTableB_256x256 GP4_ARRAY(uint8_t, 0x009a6768)
#define DAT_00a66288 GP4_GLOBAL(uint32_t, 0x00a66288)
#define DAT_00a6628c GP4_GLOBAL(uint32_t, 0x00a6628c)
#define DAT_00a66290 GP4_GLOBAL(uint32_t, 0x00a66290)

// Uploads the specular tables to the three lightmap textures: B and A at full scale, A again at half.
// FUNCTION: GP4 0x004a9380
int32_t __cdecl D3D_UploadSpecularLightmaps() {
    gp4::cdecl_<0x004a92c0, int>(DAT_00a66288, g_abLight_SpecTableB_256x256, 1.0f);
    gp4::cdecl_<0x004a92c0, int>(DAT_00a66290, g_abLight_SpecTableA_256x256, 1.0f);
    gp4::cdecl_<0x004a92c0, int>(DAT_00a6628c, g_abLight_SpecTableA_256x256, 0.5f);
    return 0;
}
GP4_IMPL(0x004a9380, D3D_UploadSpecularLightmaps,
         "cdecl() -> i32; maxinsn=120000000; wall=3600; gfields={0x00a66288:nptr[16]:com=IDirect3DTexture8{w=256,"
         "h=256,levels=1,fmt=23|24|25|26}, 0x00a6628c:nptr[16]:com=IDirect3DTexture8{w=256,h=256,levels=1,"
         "fmt=23|24|25|26}, 0x00a66290:nptr[16]:com=IDirect3DTexture8{w=256,h=256,levels=1,fmt=23|24|25|26},"
         " 0x00996768*4096/16:u32, 0x009a6768*4096/16:u32}")

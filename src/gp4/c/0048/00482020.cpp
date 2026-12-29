#include <gp4/gp4.h>

#define DAT_009fa95c GP4_GLOBAL(int32_t, 0x009fa95c)

const uint32_t kFmtR5G6B5 = 0x17;
const uint32_t kFmtD16 = 0x50;

#pragma pack(push, 1)
struct TextureSlot_00482020 {
    uint8_t Unknown00[0x18];
    uint32_t Width18;
    uint32_t Height1c;
    uint8_t Unknown20[0x2c];
};
struct TextureManager_00482020 {
    uint8_t Unknown00[0x24];
    TextureSlot_00482020* Slots24;
};
struct RenderEngine_00482020 {
    uint8_t Unknown00[4];
    TextureManager_00482020* Textures04;
};
struct RenderTextureOwner_00482020 {
    uint8_t Unknown00[4];
    void* RenderTextures04;
    uint8_t Unknown08[4];
    RenderEngine_00482020* Engine0c;
    uint8_t Unknown10[0xc];
    int32_t RenderTexture1c;
    uint32_t Width20;
    uint32_t Height24;
};
#pragma pack(pop)
static_assert(sizeof(TextureSlot_00482020) == 0x4c, "slot stride");

// Allocates the object's 256x256 render texture (with its own surface unless the option at 0x009fa95c is 1) and
// reads back the size it got. A handle without a texture reads through a null slot, as the original does.
// The index -1 path faults in the original.
// FUNCTION: GP4 0x00482020
void __fastcall FUN_00482020(RenderTextureOwner_00482020* self, void* /*edx*/) {
    self->RenderTexture1c = -1;
    self->RenderTexture1c = gp4::thiscall_<0x0045e2d0, int32_t>(self->RenderTextures04, 0x100, 0x100, kFmtR5G6B5,
                                                                kFmtD16, DAT_009fa95c == 1 ? 0 : 1);
    TextureManager_00482020* textures = self->Engine0c->Textures04;
    const int32_t index = gp4::thiscall_<0x0045e770, int32_t>(self->RenderTextures04, self->RenderTexture1c);
    const TextureSlot_00482020* slot = index == -1 ? nullptr : &textures->Slots24[index];
    self->Width20 = slot->Width18;
    self->Height24 = slot->Height1c;
}
GP4_IMPL(0x00482020, FUN_00482020,
         "thiscall(ptr[0x30]:{*bytes, "
         "0xc:ptr[0x10]:{4:ptr[0x40]:{0x24:ptr[0x260]:bytes}}, "
         "4:ptr[0x118]:{8:u32{=0,1,3,7,8},0xc:ptr[0xe0]:{0x18*8/0x1c:u32[0..7]}@heap, 0x10:u32{=1}, 0x14:ptr[0x20]:bytes@heap, 0x104:u8{=0,1}, 0x108:u32{=8}, 0x10c:u32{=8,4}, 0x110:ptr[0x100]:{0*8/1:u8{=0,1}}, "
         "4:ptr[0x10]:{4:ptr[0x900]:{8:u32[0..7], 0x20:u8{=0,1}, 0x30:u32{=0xffffffff,0xffffffff,0,1,2,3,4,5,6,7}, 0x3c:u32{=1,3,0x1000}, 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15,0x16}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}, 0x24:ptr[0x260]:bytes@heap, "
         "4:ptr[0x2ba0]:{0:u32{=0x005f04b8}, "
         "4:ptr[0x940]:{0x24:ptr[0x260]:{8*8/0x4c:u8{=0,1}, 0x28*8/0x4c:u32{=0}, 0x74:u32{=0x100}, 0x40*8/0x4c:ptr[16]:com=IDirect3DSurface8, "
         "0x44*8/0x4c:nptr[0x10]:{0:ptr[0x40]:{0x14:u32{=0x005a8350}, 0x18:u32{=0x005a82b0}}}, 0x90:nptr[0x10]:{0:ptr[0x40]:{0x14:u32{=0x005b73b0}, 0x24:u32{=0x005b73b0}, 0x28:u32{=0x005a82b0}}}, 0x48*8/0x4c:u32{=0xffffffff}}}, "
         "8:ptr[16]:com=IDirect3DDevice8, 0x1c*6/4:u32[0..640], 0x34*256/4:u32{=0,1,2}, 0x434*256/1:u8{0,0x80}, 0x534*8/4:u32{=0,1}, 0x554:u32{=2,3}, 0x559:u8{=0,1,2,8}, 0x55c*4/4:u32[0..4], 0x570:u32{=0xffffffff,0,1}, "
         "0x574*256/1:u8{=0xff,0xff,0xff,0,1,2}, 0x674*8/8:u32{=0,1,2}, 0x678*8/8:u8[0..255], 0xe74:u8[0..3], "
         "0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:u8{0,0x80}, 0x1378*256/4:u32{=0xffffffff,0xffffffff,0,1,2}, 0x1778*8/8:u32{=0,1,2}, 0x177c*8/8:u8[0..7], 0x177d*8/8:u8[0..31], 0x1f78:u8[0..3], "
         "0x1f7c*8/4:u32{=0,0x1000}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8{=0,1,0x80}, 0x1fb0:u32{=0,0x1000}, 0x1fc0:u32{=0,0x14}, 0x1fd0:u32{=0,0x2000}, 0x1fd4:u32{=0,1}, "
         "0x1fd8*16/4:f32{=0.0,1.0,-1.0,0.5}, 0x2018*16/4:f32{=0.0,1.0,-1.0,0.5,3.25}, "
         "0x2058:f32{=1.0,0.5}, 0x205c*4/4:f32{=0.0,0.25}, 0x206c:f32{=1.0,2.0}, 0x2070*4/4:f32{=0.0,0.25}, 0x2080:f32{=1.0,-1.0}, 0x2084:f32{=0.0}, 0x2088*3/4:f32{=0.0,3.0,-7.5}, 0x2094:f32{=1.0}, "
         "0x2098*16/4:f32{=0.0,1.0,-1.0,0.5,3.25}, 0x20d8:u8{=1,2}, 0x20e0*26/4:f32{=0.25,1.0,-2.0,3.5}, 0x24a4:u8{=0}, 0x24a8:u32{=0}, 0x24ac:u32{=0x400}, 0x24b0:ptr[0x1800]:bytes, 0x24b4:ptr[0x100]:bytes, "
         "0x24b8:u8{=0,1}, 0x24b9:u8{=1,1,0}, 0x24ba:u8{=0,1}, 0x24bc:u32{=0,1}, 0x24c0:u32{=0}}}}}}) -> void; "
         "globals=layout=d3ddev_00b2e808; gfields={0x009fa95c:u32{=0,1,2}}; "
         "comfail=off:IDirect3DDevice8::GetDeviceCaps+IDirect3DDevice8::GetDisplayMode+IDirect3DDevice8::GetCreationParameters+IDirect3DDevice8::GetDirect3D+"
         "IDirect3DDevice8::CreateTexture+IDirect3DTexture8::GetSurfaceLevel+IDirect3DCubeTexture8::GetCubeMapSurface+"
         "IDirect3DSurface8::GetDesc+IDirect3DSurface8::LockRect+IDirect3DTexture8::GetLevelDesc+IDirect3DCubeTexture8::GetLevelDesc; maxinsn=64000000; wall=3600")

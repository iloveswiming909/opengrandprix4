#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#define DAT_00b2e810 GP4_GLOBAL(uint8_t*, 0x00b2e810)

#pragma pack(push, 1)
struct Unknown_5d9cb0 {
    void* Unknown00;                  // object with a virtual draw method at slot +0x10
    uint8_t Unknown04[4];
    IDirect3DVertexBuffer8* Unknown08;
    uint8_t Unknown0c[0x24];
    uint8_t Unknown30;
    uint8_t Unknown31[3];
    uint32_t Unknown34;               // primitive count
};
#pragma pack(pop)

typedef void(__fastcall* DrawFn_5d9cb0)(void*, void*, int32_t, int32_t, int32_t);

// FUNCTION: GP4 0x005d9cb0
void __fastcall FUN_005d9cb0(Unknown_5d9cb0* self) {
    if (self->Unknown30 != 0) {
        GP4_D3D_DEVICE->SetRenderState(7, 0);
        gp4::thiscall_<0x005b8490, void>(reinterpret_cast<void*>(0x00b2dd20), 2);
        GP4_D3D_DEVICE->SetStreamSource(0, self->Unknown08, 0x18);
        GP4_D3D_DEVICE->SetVertexShader(0x142);
        GP4_D3D_DEVICE->DrawPrimitive(4, 0, self->Unknown34);
        return;
    }
    if (self->Unknown00 != 0) {
        uint8_t* queue = DAT_00b2e810;
        IDirect3DDevice8* device = *reinterpret_cast<IDirect3DDevice8**>(queue + 8);
        if (device->LightEnable(0, 1) >= 0) {
            *reinterpret_cast<uint32_t*>(queue + 0x534) = 1;
        }
        GP4_D3D_DEVICE->SetRenderState(7, 1);
        gp4::thiscall_<0x005b8490, void>(reinterpret_cast<void*>(0x00b2dd20), 1);
        gp4::thiscall_<0x005b8290, void>(reinterpret_cast<void*>(0x00b2dd20), 0);
        gp4::thiscall_<0x0044d290, int32_t>(DAT_00b2e810, 0x89, 1);
        gp4::thiscall_<0x0044d290, int32_t>(DAT_00b2e810, 0x8b, 0xffffff);
        gp4::thiscall_<0x0044c970, void>(DAT_00b2e810);
        gp4::thiscall_<0x0044ad60, int32_t>(DAT_00b2e810, 0);
        gp4::thiscall_<0x0044a980, int32_t>(DAT_00b2e810);
        void* object = self->Unknown00;
        (*reinterpret_cast<DrawFn_5d9cb0**>(object))[4](object, 0, -1, 0, 0);
        gp4::thiscall_<0x0044c4c0, int32_t>(DAT_00b2e810, 0);
        gp4::thiscall_<0x0044c980, void>(DAT_00b2e810);
        GP4_D3D_DEVICE->SetRenderState(7, 0);
        GP4_D3D_DEVICE->SetRenderState(0x89, 0);
        gp4::thiscall_<0x0044d290, int32_t>(DAT_00b2e810, 0x8b, 0);
        gp4::thiscall_<0x005b8490, void>(reinterpret_cast<void*>(0x00b2dd20), 99);
        gp4::thiscall_<0x005b8290, void>(reinterpret_cast<void*>(0x00b2dd20), 99);
        GP4_D3D_DEVICE->SetRenderState(0x91, 1);
        GP4_D3D_DEVICE->SetRenderState(0x92, 1);
        GP4_D3D_DEVICE->SetRenderState(0x94, 1);
        GP4_D3D_DEVICE->SetRenderState(0x93, 1);
        GP4_D3D_DEVICE->SetTextureStageState(0, 0xb, 0);
        GP4_D3D_DEVICE->SetRenderState(0x1c, 0);
    }
}
GP4_IMPL(0x005d9cb0, FUN_005d9cb0, "thiscall(ptr[0x40]:{0:nptr[8]:{0:ptr[0x20]:{0x10:u32{=0x005a8350}}}, 8:ptr[16]:com=IDirect3DVertexBuffer8, 0x30:u8{=0,0,1}, 0x34:u32[0..100]}) -> void; globals=layout=d3ddev_00b2e808; gfields={0x00b2e810:ptr[0x24d0]:{8:ptr[16]:com=IDirect3DDevice8, 0xe74:u8{=0,1}}, 0x00b2dd24:i32{=0,1,2,3,4}}")

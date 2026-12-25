#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Matrix_004b01e0 { float M[16]; };
struct Light_004b01e0 { uint8_t Unknown00[0x40]; float DirectionX; float DirectionY; float DirectionZ; uint8_t Unknown4c[0x68 - 0x4c]; };
struct Engine_004b01e0 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;
    uint8_t Unknown0c[0x2058 - 0xc];
    Matrix_004b01e0 View;
    Matrix_004b01e0 Projection;
    uint8_t HasLight;
    uint8_t Unknown20d9[7];
    Light_004b01e0 Light;
    uint8_t Unknown2148[0x2420 - 0x2148];
    Matrix_004b01e0 InverseView;
    Matrix_004b01e0 TextureMatrix;
};
struct Target_004b01e0;
struct TargetVtbl_004b01e0 {
    void* Slot00;
    void* Slot04;
    unsigned long (__stdcall* Release)(Target_004b01e0*);
    void* Slot0c;
    void* Slot10;
    long (__stdcall* BeginScene)(Target_004b01e0*, void*, void*);
};
struct Target_004b01e0 { TargetVtbl_004b01e0* Vtbl; };
struct Scene_004b01e0 {
    uint32_t Unknown00;
    Engine_004b01e0* Engine;
    uint8_t Unknown08[4];
    Target_004b01e0* Target;
    uint8_t Unknown10[4];
    void* Surface;
    uint8_t Viewport[0x6c - 0x18];
    uint32_t Value6c;
    Matrix_004b01e0 View;
    Matrix_004b01e0 Projection;
    uint8_t Unknownf0[0x138 - 0xf0];
    uint32_t Value138;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004b01e0
uint8_t __fastcall FUN_004b01e0(Scene_004b01e0* self, void* /*edx*/, uint32_t value, uint32_t color, uint32_t value138) {
    self->Value138 = value138;
    gp4::thiscall_<0x0044d290, int>(self->Engine, 0x1c, 0);
    self->Value6c = value;
    self->View = self->Engine->View;
    self->Projection = self->Engine->Projection;
    uint8_t result = 0;
    if (self->Target != 0) {
        if (self->Target->Vtbl->BeginScene(self->Target, self->Surface, self->Viewport) >= 0) {
            result = (uint8_t)gp4::thiscall_<0x0044ad60, int>(self->Engine, 0);
            gp4::thiscall_<0x0044cb20, int>(self->Engine, 0, 0, 3, color, 1.0f, 0);
            Engine_004b01e0* engine = self->Engine;
            engine->Projection = self->Projection;
            engine->Device->SetTransform(3,(const D3DMATRIX*)&self->Projection);
            engine = self->Engine;
            engine->View = self->View;
            Matrix_004b01e0 inverse = self->View;
            gp4::stdcall_<0x0055c8fa, int>(&inverse, 0, &inverse);
            engine->InverseView = inverse;
            Light_004b01e0 light;
            uint8_t hasLight = engine->HasLight;
            inverse.M[14] = 0.0f;
            inverse.M[13] = 0.0f;
            inverse.M[12] = 0.0f;
            if (hasLight) light = engine->Light;
            float angle = gp4::x87::narrow_f32(gp4::x87::fpatan(
                gp4::x87::fchs(gp4::x87::ext_f32(light.DirectionX)),
                gp4::x87::fchs(gp4::x87::ext_f32(light.DirectionZ))));
            Matrix_004b01e0 rotation;
            gp4::stdcall_<0x0055ce65, int>(&rotation, angle);
            gp4::stdcall_<0x0055c3ee, int>(&inverse, &inverse, &rotation);
            Matrix_004b01e0 texture = { { 0.5f, 0, 0, 0, 0, 0, 0, 0, 0, 0.5f, 1.0f, 0, 0.5f, 0, 0, 1.0f } };
            Matrix_004b01e0 scale;
            gp4::stdcall_<0x0055ccbb, int>(&scale, 0.85f, 0.85f, 0.85f);
            gp4::stdcall_<0x0055c3ee, int>(&texture, &inverse, &texture);
            gp4::stdcall_<0x0055c3ee, int>(&texture, &scale, &texture);
            engine->TextureMatrix = texture;
            engine->Device->SetTransform(2,(const D3DMATRIX*)&self->View);
        } else {
            self->Target->Vtbl->Release(self->Target);
            self->Target = 0;
        }
    }
    if (self->Target == 0) {
        result = gp4::cdecl_<0x00499ee0, uint8_t>(0, -1);
        gp4::cdecl_<0x00499dc0, uint8_t>();
    }
    return result;
}
GP4_IMPL(0x004b01e0, FUN_004b01e0, "thiscall(ptr[0x140]:{4:ptr[0x24c0]:{8:ptr[0x10]:com=IDirect3DDevice8,0x34*64/4:i32{=0,1,2},0x434*64/1:u8,0x574*64/1:u8{0xff,0,1,2},0xe74:u8,0x2058*32/4:f32{=0.0,1.0,0.5,-2.0},0x20d8:u8{=1,2},0x2120*3/4:f32{=0.0,1.0,0.5,-2.0}},0xc:nptr[0x10]:com=IDirectInputDevice8A,0x14:ptr[0x40]:bytes,0x18:u32{=0x14},0x1c:u32{=0x10}}, u32, u32, u32) -> u8; gfields={0x00a562ee:u8{=0,1},0x00a53348:ptr[0x60]:bytes,0x00a4dc28:ptr[0x24c0]:{8:ptr[0x10]:com=IDirect3DDevice8}}")

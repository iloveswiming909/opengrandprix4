#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_004b04b0_Engine {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device8;
    uint8_t Unknown0c[0x2058 - 0xc];
    D3DMATRIX View2058;
    D3DMATRIX Projection2098;
    uint8_t Unknown20d8;
    uint8_t Unknown20d9[0x20e0 - 0x20d9];
    D3DLIGHT8 Light20e0;
    uint8_t Unknown2148[0x2420 - 0x2148];
    D3DMATRIX InverseView2420;
    D3DMATRIX Texture2460;
};

struct Unknown_004b04b0 {
    uint8_t Unknown00[4];
    Unknown_004b04b0_Engine* Engine04;
    uint8_t Unknown08[4];
    void* Surface0c;
    uint8_t Unknown10[0x70 - 0x10];
    D3DMATRIX View70;
    D3DMATRIX ProjectionB0;
};
#pragma pack(pop)

typedef void (__stdcall* EndSceneFn_004b04b0)(void* self);

// FUNCTION: GP4 0x004b04b0
void __fastcall FUN_004b04b0(Unknown_004b04b0* self)
{
    if (self->Surface0c != 0) {
        gp4::thiscall_<0x0044c4c0, int>(self->Engine04, 0);
    } else {
        gp4::cdecl_<0x00499f20, int>();
    }
    if (self->Surface0c != 0) {
        void* surface = self->Surface0c;
        (*reinterpret_cast<EndSceneFn_004b04b0**>(surface))[6](surface);
    }

    Unknown_004b04b0_Engine* engine = self->Engine04;
    D3DMATRIX camera;
    D3DMATRIX rotation;
    D3DMATRIX scaling;
    D3DMATRIX texture;
    D3DLIGHT8 light;

    engine->View2058 = self->View70;
    camera = self->View70;
    gp4::stdcall_<0x0055c8fa, int>(&camera, 0, &camera);
    engine->InverseView2420 = camera;

    camera.m[3][0] = 0.0f;
    camera.m[3][1] = 0.0f;
    camera.m[3][2] = 0.0f;
    if (engine->Unknown20d8 != 0) {
        light = engine->Light20e0;
    }
    const float* lightWords = reinterpret_cast<const float*>(&light);
    float heading = gp4::x87::narrow_f32(gp4::x87::fpatan(
        gp4::x87::fchs(gp4::x87::ext_f32(lightWords[16])),
        gp4::x87::fchs(gp4::x87::ext_f32(lightWords[18]))));
    gp4::stdcall_<0x0055ce65, int>(&rotation, heading);
    gp4::stdcall_<0x0055c3ee, int>(&camera, &camera, &rotation);
    gp4::stdcall_<0x0055ccbb, int>(&scaling, 0x3f59999a, 0x3f59999a, 0x3f59999a);

    texture.m[0][0] = 0.5f; texture.m[0][1] = 0.0f; texture.m[0][2] = 0.0f; texture.m[0][3] = 0.0f;
    texture.m[1][0] = 0.0f; texture.m[1][1] = 0.0f; texture.m[1][2] = 0.0f; texture.m[1][3] = 0.0f;
    texture.m[2][0] = 0.0f; texture.m[2][1] = 0.5f; texture.m[2][2] = 1.0f; texture.m[2][3] = 0.0f;
    texture.m[3][0] = 0.5f; texture.m[3][1] = 0.0f; texture.m[3][2] = 0.0f; texture.m[3][3] = 1.0f;
    gp4::stdcall_<0x0055c3ee, int>(&texture, &camera, &texture);
    gp4::stdcall_<0x0055c3ee, int>(&texture, &scaling, &texture);

    engine->Texture2460 = texture;
    engine->Device8->SetTransform(2, &self->View70);
    self->Engine04->Projection2098 = self->ProjectionB0;
    self->Engine04->Device8->SetTransform(3, &self->ProjectionB0);
}
GP4_IMPL(0x004b04b0, FUN_004b04b0, "thiscall(ptr[0xf0]:{0x70*32/4:f32{=0.25,1.0,-2.0,3.5}, 4:ptr[0x2500]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x20d8:u8{=1}, 0x24b9:u8{=0},0x20e0:f32{=0.25,1.0,-2.0,3.5}, 0x2120:f32{=0.25,1.0,-2.0,3.5,0.0}, 0x2128:f32{=0.5,1.0,-2.0,3.5,0.0}}, 0xc:nptr[0x10]:{0:ptr[0x40]:{0x18:u32{=0x0046b3c0}}}}) -> void; gfields={0x006459f0:u32{=0xffffffff}, 0x00a4dc28:ptr[0x2500]:{0x24b9:u8{=0}}}")

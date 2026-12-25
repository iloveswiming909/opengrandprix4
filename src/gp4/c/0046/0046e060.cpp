#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct D3DEngine_0046e060 {
    uint8_t Unknown00[4];
    void* Manager04;
};
struct CSkyDome_0046e060 {
    float Field00;
    float Field04;
    float Field08;
    float Field0c;
    float Field10;
    float Field14;
    float Field18;
    float Field1c;
    int32_t Count20;
    int32_t Count24;
    int32_t Ready28;
    int32_t Value2c;
    void* Textures30[0x80];
    uint8_t Colour230;
    uint8_t Colour231;
    uint8_t Colour232;
    uint8_t Colour233;
    uint8_t Unknown234[0x74];
    int32_t Field2a8;
};
#pragma pack(pop)

// Sky dome initialisation: sets the dome parameters, creates the sky vertex buffers, fills them and
// creates the 64 sky textures. Always returns 0.
// FUNCTION: GP4 0x0046e060
int32_t __fastcall FUN_0046e060(CSkyDome_0046e060* self, void* /*edx*/, int32_t value, int32_t count,
                                float nearValue, float farValue) {
    using namespace gp4::x87;
    self->Value2c = value;
    self->Count20 = count;
    Ext radius = ext_f32(GP4_GLOBAL(float, 0x00645908)) + ext_f32(GP4_GLOBAL(float, 0x00645908)) +
                 ext_f32(GP4_GLOBAL(float, 0x005f051c));
    if ((fcom(ext_f32(GP4_GLOBAL(float, 0x005f0774)), radius) & 0x4100) == 0) {
        radius = ext_f32(GP4_GLOBAL(float, 0x005f0774));
    }
    self->Field00 = narrow_f32(radius);
    if (nearValue == GP4_GLOBAL(float, 0x005f06b0)) {
        self->Field04 = 100.0f;
    } else {
        self->Field04 = nearValue;
    }
    if (farValue == GP4_GLOBAL(float, 0x005f06b0)) {
        self->Field08 = 600.0f;
    } else {
        self->Field08 = farValue;
    }
    self->Field0c = 1.0f;
    self->Field10 = 1.0f;
    self->Field14 = 1.0f;
    self->Field18 = 1.0f;
    self->Field1c = 1.0f;
    if (count > 1) {
        self->Count20 = 1;
    }
    self->Colour230 = 0x19;
    self->Colour231 = 0x19;
    self->Field2a8 = 0;
    self->Colour232 = 0xa0;
    self->Colour233 = 0x13;

    char message[100];
    int32_t i;
    for (i = 0; i < self->Count20; i++) {
        uint32_t* buffer = &GP4_GLOBAL(uint32_t, 0x00a49ad4) + i * 2;
        if (*buffer != 0) {
            gp4::cdecl_<0x005db088, int>(message, GP4_ARRAY(const char, 0x00641110), i);
            goto failed;
        }
        if (gp4::thiscall_<0x0044f0a0, int>(GP4_GLOBAL(D3DEngine_0046e060*, 0x00a4dc28)->Manager04, 0x2400, 0x208,
                                            0x142, 0, buffer, GP4_ARRAY(const char, 0x00641108)) < 0) {
            gp4::cdecl_<0x005db088, int>(message, GP4_ARRAY(const char, 0x006410a8), i);
            goto failed;
        }
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0064107c));
    }
    for (i = 0; i < self->Count20; i++) {
        if (gp4::thiscall_<0x0046e560, int>(self, i) == 0) {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00641188));
            return 0;
        }
    }
    self->Count24 = 0x40;
    {
        const int32_t format = GP4_GLOBAL(uint32_t, 0x009fa994) != 0 ? 0x15 : 0x1a;
        for (i = 0; i < 0x40; i++) {
            if (gp4::cdecl_<0x00464b20, int>(GP4_GLOBAL(void*, 0x00a6c0fc), 0x40, 0x40, 1, 0, format, 1,
                                             &self->Textures30[i]) < 0) {
                GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00641154));
                return 0;
            }
        }
    }
    self->Ready28 = 1;
    return 0;

failed:
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(message);
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x006411bc));
    return 0;
}
GP4_IMPL(0x0046e060, FUN_0046e060,
    "thiscall(ptr[0x300]:bytes, i32, i32{=0xffffffff,0,1,2}, f32{=0,-1.0,1.0,250.0}, f32{=0,-1.0,1.0,900.0}) -> i32; maxinsn=200000000; wall=1800; comfail=off:IDirect3DDevice8::CreateTexture+IDirect3DDevice8::GetDisplayMode; gfields={0x00645908:f32{=-10.0,0,1.0,100.0,5000.0}, 0x009fa994:u32{=0,1}, 0x00a6c0fc:nptr[4]:com=IDirect3DDevice8,0x00a53348:ptr[0x54]:{0x3c:f32[-8..8],0x40:i32,0x4c:i32,0x50:i32}, 0x00a49ad4:u32{=0,0,0,0x00a80100}, 0x00a4dc28:ptr[0x10]:{4:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[4]:com=IDirect3DDevice8}, 0xb80:u32{=4}, 0xb90:ptr[0x40]:{0x0*3/0xc:u32{=0x0064107c}, 0x8*3/0xc:u32{=0,0,0x00a80100}}, 0xb98:u32{=0xffffffff,0,1}}}}")

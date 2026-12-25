#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <string.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i64;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct LightQueueDevice {
    uint8_t Unknown00[8];
    IDirect3DDevice8* device;
    uint8_t Unknown0c[0x534 - 0xc];
    uint32_t lightEnabled;
    uint8_t Unknown538[0x20d8 - 0x538];
    uint8_t lightSet;
    uint8_t Unknown20d9[7];
    uint32_t light[0x1a];
};

struct WeatherParams {
    float v[9];
};

struct WeatherManager {
    uint32_t Unknown00;
    LightQueueDevice* device;      // 0x04
    void* fogTarget;               // 0x08
    void* shaderOverride;          // 0x0c
    void* skyDome;                 // 0x10
    uint32_t Unknown14;
    WeatherParams params;          // 0x18
    float lightLevel;              // 0x3c
    uint32_t fogFactorColour;      // 0x40
    uint32_t directionalColour;    // 0x44
    uint32_t ambientColour;        // 0x48
    uint32_t skyColour;            // 0x4c
    uint32_t farSkyColour;         // 0x50
    float sunDirection[3];         // 0x54
    uint8_t Unknown60[8];
    uint32_t light[0x1a];          // 0x68, D3DLIGHT8
    float wetness;                 // 0xd0
    uint8_t Unknownd4[4];
    uint8_t fogDirty;              // 0xd8
    uint8_t Unknownd9[3];
    uint32_t fogCounter;           // 0xdc
    uint32_t fogCounterLimit;      // 0xe0
    uint32_t fogCounterNext;       // 0xe4
};
#pragma pack(pop)

static __forceinline uint32_t Ftol(const Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return c.eax;
}

static __forceinline uint32_t PackColour(uint32_t r, uint32_t g, uint32_t b) {
    return (((r | 0xffffff00u) << 8 | g) << 8) | b;
}

static __forceinline bool Less(const Ext& a, const Ext& b) {
    return (gp4::x87::fcom(a, b) & 0x500) == 0x100;
}

#define k_one GP4_GLOBAL(float, 0x005f0428)

// FUNCTION: GP4 0x004c8070
void __fastcall CWeatherManager_ApplyLightingParams(WeatherManager* self, void* /*edx*/,
                                                    const WeatherParams* params, int apply) {
    self->params = *params;
    float* const p = self->params.v;   // [0] cloud, [1] wet, [2] dark

    Ext wet = ext_f32(self->params.v[5]) * ext_f32(GP4_GLOBAL(float, 0x005f08f0));
    if (Less(wet, ext_f32(GP4_GLOBAL(float, 0x005f04d8))))
        wet = ext_f32(GP4_GLOBAL(float, 0x005f04d8));
    else if (Less(ext_f32(k_one), wet))
        wet = ext_f32(k_one);
    self->wetness = narrow_f32(wet);

    const Ext t = ext_f32(k_one) - ext_f32(p[2]);
    Ext amb = (ext_f32(GP4_GLOBAL(float, 0x00a7180c)) * t + ext_f32(GP4_GLOBAL(float, 0x00a71808))) *
                  ext_f32(p[0]) +
              ext_f32(GP4_GLOBAL(float, 0x00a71804));
    float ambient;
    if (Less(ext_f32(k_one), amb))
        ambient = 1.0f;
    else
        ambient = narrow_f32(amb);
    Ext fog = ext_f32(GP4_GLOBAL(float, 0x00a71800)) * ext_f32(p[2]);
    if (Less(ext_f32(k_one), fog))
        fog = ext_f32(k_one);
    ambient = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x00a71810)) * ext_f32(ambient));
    Ext dir = (ext_f32(k_one) - fog) * ext_f32(p[0]) * ext_f32(GP4_GLOBAL(float, 0x00a71814));
    if (Less(ext_f32(k_one), ext_f32(ambient)))
        ambient = 1.0f;
    if (Less(ext_f32(k_one), dir))
        dir = ext_f32(k_one);
    const float darkness = p[2];
    self->lightLevel = darkness;

    const uint32_t ambByte = Ftol(ext_f32(ambient) * ext_f32(GP4_GLOBAL(float, 0x005f0448)));
    const uint32_t dirByte = Ftol(dir * ext_f32(GP4_GLOBAL(float, 0x005f0448)));
    const uint32_t ambAgain = Ftol(ext_i64((int64_t)ambByte));
    const uint32_t ambientColour = PackColour(ambAgain, ambAgain, ambAgain);
    const uint32_t dirAgain = Ftol(ext_i64((int64_t)dirByte));
    const uint32_t dirColour = PackColour(dirAgain, dirAgain, dirAgain);

    Ext w = ext_f32(k_one) - ext_f32(GP4_GLOBAL(float, 0x00a7181c)) * ext_f32(p[1]);
    float sun[3];
    memcpy(sun, &self->params.v[6], sizeof(sun));
    if (Less(w, ext_f32(GP4_GLOBAL(float, 0x00a71818))))
        w = ext_f32(GP4_GLOBAL(float, 0x00a71818));
    uint32_t bright = Ftol((w * ext_f32(p[0]) + ext_f32(k_one)) * ext_f32(GP4_GLOBAL(float, 0x005f0508)));
    if (bright > 0xff)
        bright = 0xff;
    self->fogFactorColour = PackColour(bright, bright, bright);
    const float skyLevel = narrow_f32(ext_i64((int64_t)(self->fogFactorColour & 0xff)) * ext_f32(darkness) +
                                      t * ext_f32(GP4_GLOBAL(float, 0x005f0448)));

    const Ext mid = (ext_f32(GP4_GLOBAL(float, 0x00a71820)) + ext_f32(k_one)) *
                    ext_f32(GP4_GLOBAL(float, 0x005f0424));
    uint32_t r, g, b, farR, farG, farB;
    const int split = gp4::x87::fcom(ext_f32(p[0]), ext_f32(GP4_GLOBAL(float, 0x00a71820)));
    if ((split & 0x4100) == 0x100 || (split & 0x4100) == 0x4000) {
        const uint32_t grey = Ftol(ext_f32(GP4_GLOBAL(float, 0x00a71824)) * ext_f32(p[0]) * ext_f32(skyLevel));
        r = g = b = farR = farG = farB = grey;
    } else {
        Ext q, base;
        if (Less(mid, ext_f32(p[0]))) {
            q = (ext_f32(p[0]) - mid) / (ext_f32(k_one) - mid);
            base = (ext_f32(k_one) - q) * ext_f32(GP4_GLOBAL(float, 0x005f0cb8));
            r = Ftol(ext_f32(GP4_GLOBAL(float, 0x00a71828)) * q + base);
            g = Ftol(ext_f32(GP4_GLOBAL(float, 0x00a7182c)) * q + base);
            b = Ftol(ext_f32(GP4_GLOBAL(float, 0x00a71830)) * q + base);
        } else {
            q = (ext_f32(p[0]) - ext_f32(GP4_GLOBAL(float, 0x00a71820))) /
                (mid - ext_f32(GP4_GLOBAL(float, 0x00a71820)));
            base = ext_f32(GP4_GLOBAL(float, 0x00a71820)) * ext_f32(skyLevel) * (ext_f32(k_one) - q);
            r = g = b = Ftol(q * ext_f32(GP4_GLOBAL(float, 0x005f0cb8)) + base);
        }
        farR = Ftol(ext_f32(GP4_GLOBAL(float, 0x00a71834)) * q + base);
        farG = Ftol(ext_f32(GP4_GLOBAL(float, 0x00a71838)) * q + base);
        farB = Ftol(ext_f32(GP4_GLOBAL(float, 0x00a7183c)) * q + base);
    }
    const uint32_t sky = PackColour(r, g, b);
    const uint32_t farSky = PackColour(farR, farG, farB);
    if (sky != self->skyColour || farSky != self->farSkyColour) {
        self->skyColour = sky;
        self->farSkyColour = farSky;
        gp4::thiscall_<0x0046f3d0, void>(self->skyDome);
    }

    const float blend = narrow_f32(ext_f32(k_one) -
                                   (ext_f32(k_one) - ext_f32(self->lightLevel)) * ext_f32(p[0]) * ext_f32(p[0]));
    if (self->shaderOverride) {
        gp4::thiscall_<0x0045f940, void>(self->shaderOverride, blend);
    } else {
        const float inverse = narrow_f32(ext_f32(k_one) - ext_f32(blend));
        void* shader = (void*)gp4::cdecl_<0x0045ee70, uint32_t>(5);
        gp4::thiscall_<0x0045fb20, void>(shader, blend, inverse);
    }

    if (self->directionalColour != dirColour || self->ambientColour != ambientColour ||
        self->sunDirection[0] != sun[0] || self->sunDirection[1] != sun[1] || self->sunDirection[2] != sun[2]) {
        if (self->fogDirty) {
            self->fogCounter = self->fogCounterNext;
        } else {
            self->fogDirty = 1;
            self->fogCounterLimit = 0x80;
            self->fogCounterNext = 0;
            self->fogCounter = 0;
        }
        self->directionalColour = dirColour;
        self->ambientColour = ambientColour;
        memcpy(self->sunDirection, sun, sizeof(sun));
        if ((uint8_t)apply) {
            gp4::thiscall_<0x00454010, void>(self->fogTarget, dirColour, self->sunDirection, ambientColour, 1, 0);
            self->fogDirty = 0;
        }
    }

    const Ext range = gp4::x87::fsqrt(gp4::x87::ext(GP4_GLOBAL(double, 0x005f0cb0)));
    D3DLIGHT8* const light = (D3DLIGHT8*)self->light;
    memset(self->light, 0, sizeof(self->light));
    float zero[3] = {0.0f, 0.0f, 0.0f};
    self->light[0] = 3;
    memcpy(&self->light[13], zero, sizeof(zero));
    memcpy(&self->light[16], self->sunDirection, 12);
    float* const f = (float*)self->light;
    f[12] = 1.0f;
    self->light[23] = 0;
    self->light[22] = 0;
    self->light[21] = 0;
    f[19] = narrow_f32(range);

    const Ext scale = ext_f32(GP4_GLOBAL(float, 0x005f0514));
    Ext red = gp4::x87::ext_i32(*((const uint8_t*)&self->directionalColour + 2)) * scale;
    if (Less(ext_f32(k_one), red))
        red = ext_f32(k_one);
    Ext green = gp4::x87::ext_i32(*((const uint8_t*)&self->directionalColour + 1)) * scale;
    if (Less(ext_f32(k_one), green))
        green = ext_f32(k_one);
    Ext blue = ext_i64((int64_t)(self->directionalColour & 0xff)) * scale;
    if (Less(ext_f32(k_one), blue))
        blue = ext_f32(k_one);
    f[1] = narrow_f32(red);
    f[4] = 1.0f;
    f[2] = narrow_f32(green);
    f[8] = 1.0f;
    f[12] = 1.0f;
    f[3] = narrow_f32(blue);
    const float specular = narrow_f32(ext_f32(k_one) - ext_f32(p[2]));
    self->light[9] = 0;
    self->light[10] = 0;
    self->light[11] = 0;
    f[5] = specular;
    f[6] = specular;
    f[7] = specular;

    gp4::thiscall_<0x0044d290, int>(self->device, 0x8b, self->ambientColour);
    LightQueueDevice* dev = self->device;
    if (dev->device->SetLight(0, light) >= 0) {
        dev->lightSet = 1;
        memcpy(dev->light, self->light, sizeof(dev->light));
    }
    gp4::thiscall_<0x0044d290, int>(self->device, 0x8b, self->ambientColour);
    dev = self->device;
    if (dev->device->LightEnable(0, 0) >= 0)
        dev->lightEnabled = 0;
    gp4::thiscall_<0x0044d290, int>(self->device, 0x89, 0);
}
GP4_IMPL(0x004c8070, CWeatherManager_ApplyLightingParams,
         "thiscall(ptr[0x100]:{*bytes, 4:ptr[0x2150]:{8:ptr[16]:com=IDirect3DDevice8}, 8:ptr[0x200]:bytes, 0xc:nptr[0x200]:{*bytes, 0x1b0:u32{=0}},0x10:ptr[0x100]:{0x20:u32{=0}}, 0x44:u32{=0,0xffffffff}, 0xd8:u8{=0,1}}, ptr[0x40]:{0*9/4:f32[-0.25..1.25]}, i32{=0,1}) -> void; gfields={0x00a71800*16/4:f32[0.0..1.5], 0x00a71820:f32[0.125..0.75], 0x00a71828*6/4:f32[0.0..255.0], 0x009fb40c:ptr[0x70]:bytes}")

#include <gp4/gp4.h>
#include <gp4/x87.h>

namespace x = gp4::x87;

#pragma pack(push, 1)
struct HazeVec3 { float X, Y, Z; };
struct HazeMatrix { float M[4][4]; };

// One heat-haze sprite.
struct HazeSprite {
    uint8_t Unknown00[4];
    uint8_t Active;         // +0x04
    uint8_t Unknown05[3];
    float Opacity;          // +0x08
    uint8_t DrawOrder;      // +0x0c
    uint8_t Unknown0d[3];
    HazeVec3 Position;      // +0x10
    HazeVec3 Facing;        // +0x1c
    float Width;            // +0x28
    float Height;           // +0x2c
    float WaveHeight;       // +0x30
    float WaveDecay;        // +0x34
    float Yaw;              // +0x38
    float Pitch;            // +0x3c
    uint8_t Hidden;         // +0x40
    uint8_t Unknown41[0x17];
    HazeVec3 BoundsCentre;  // +0x58
    float BoundsRadius;     // +0x64
};

struct HazeManager {
    uint8_t Unknown00[8];
    void* Textures;         // +0x08, the texture owner of 0x0045e4b0 / 0x0045e770 / 0x0045e4d0
    uint8_t Unknown0c[4];
    uint8_t TextureCount;   // +0x10
    uint8_t Unknown11[3];
    HazeSprite* Sprites[16];// +0x14
    uint8_t SpriteCount;    // +0x54
    uint8_t Unknown55[3];
    int32_t TextureIds[8];  // +0x58
};

struct HazeCamera {
    uint8_t Frustum[0x90];
    float Value90;          // +0x90
    uint8_t Unknown94[0x18];
    HazeVec3 Eye;           // +0xac
    HazeVec3 Direction;     // +0xb8
};

struct HazeSortEntry {
    uint8_t Sprite;
    uint8_t Unknown01[3];
    float Key;
};
#pragma pack(pop)

typedef uint32_t(__stdcall* timeGetTime_t)();
typedef void(__cdecl* HazeDrawScene_t)(HazeMatrix* view, HazeMatrix* projection, int32_t texture, float opacity);

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)   // 0.0
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)   // 0.5
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)   // 1.0
#define DAT_005f04d8 GP4_GLOBAL(float, 0x005f04d8)
#define DAT_005f04e4 GP4_GLOBAL(float, 0x005f04e4)
#define DAT_005f065c GP4_GLOBAL(float, 0x005f065c)
#define DAT_005f06ac GP4_GLOBAL(float, 0x005f06ac)
#define DAT_005f06b0 GP4_GLOBAL(float, 0x005f06b0)   // -1.0
#define DAT_005f06b4 GP4_GLOBAL(float, 0x005f06b4)
#define DAT_005f07c0 GP4_GLOBAL(double, 0x005f07c0)
#define DAT_005f07c8 GP4_GLOBAL(double, 0x005f07c8)
#define DAT_005f07e8 GP4_GLOBAL(double, 0x005f07e8)
#define DAT_005f07f8 GP4_GLOBAL(double, 0x005f07f8)
#define DAT_005f0880 GP4_GLOBAL(float, 0x005f0880)
#define DAT_005f0afc GP4_GLOBAL(float, 0x005f0afc)
#define DAT_0064ab84 GP4_GLOBAL(float, 0x0064ab84)   // wave speed
#define DAT_0064ab88 GP4_GLOBAL(float, 0x0064ab88)   // distance where the haze ends
#define DAT_0064ab8c GP4_GLOBAL(float, 0x0064ab8c)   // distance where the fade-out starts
#define DAT_0064ab90 GP4_GLOBAL(float, 0x0064ab90)   // distance where the fade-in ends
#define DAT_0064ab94 GP4_GLOBAL(float, 0x0064ab94)   // distance where the haze starts
#define DAT_0064ab98 GP4_GLOBAL(float, 0x0064ab98)
#define DAT_0064ab9c GP4_GLOBAL(float, 0x0064ab9c)
#define DAT_00a5ea40 GP4_ARRAY(HazeSortEntry, 0x00a5ea40)
#define DAT_00a5eac0 GP4_GLOBAL(uint32_t, 0x00a5eac0)   // time of the previous call
#define DAT_00a5eac4 GP4_GLOBAL(float, 0x00a5eac4)      // wave phase
#define g_bView_ModeForRenderer GP4_GLOBAL(uint8_t, 0x00a6e21c)

static inline x::Ext F(float value) { return x::ext_f32(value); }

// Status-word tests of the original's compares.
static inline bool Less(const x::Ext& a, const x::Ext& b) { return (x::fcom(a, b) & 0x500) == 0x100; }
static inline bool LessOrUnordered(const x::Ext& a, const x::Ext& b) { return (x::fcom(a, b) & 0x100) != 0; }
static inline bool Greater(const x::Ext& a, const x::Ext& b) { return (x::fcom(a, b) & 0x4100) == 0; }
static inline bool Equal(const x::Ext& a, const x::Ext& b) { return (x::fcom(a, b) & 0x4400) == 0x4000; }
static inline bool LessOrEqual(const x::Ext& a, const x::Ext& b) {
    const uint16_t status = x::fcom(a, b) & 0x4100;
    return status == 0x100 || status == 0x4000;
}

static x::Ext Power(const x::Ext& base, double exponent) {
    gp4::Regs r = {};
    r.st_in = 2;
    r.st_out = 1;
    x::set_in_st(r, 0, x::ext(exponent));
    x::set_in_st(r, 1, base);
    gp4::call_regs(0x005dbcd0, r);
    return x::out_st(r, 0);
}

// Advances the wave phase by the time since the previous call, modulo DAT_005f07c0 (CRT fmod 0x005dd8fa).
static float AdvancePhase() {
    const uint32_t now = GP4_IAT(timeGetTime_t, 0x005f036c)();
    const uint32_t last = DAT_00a5eac0;
    uint32_t elapsed = now - last;
    if (now <= last) {
        elapsed--;
    }
    DAT_00a5eac0 = now;
    gp4::Regs r = {};
    r.st_in = 2;
    r.st_out = 1;
    x::set_in_st(r, 1, x::ext_i64(static_cast<int64_t>(static_cast<uint64_t>(elapsed))) * F(DAT_005f0880) *
                               F(DAT_0064ab84) + F(DAT_00a5eac4));
    x::set_in_st(r, 0, x::ext(DAT_005f07c0));
    gp4::call_regs(0x005dd8fa, r);
    const float phase = x::narrow_f32(x::out_st(r, 0));
    DAT_00a5eac4 = phase;
    return phase;
}

static inline void HideSprite(HazeSprite* sprite) {
    sprite->Opacity = 0.0f;
    sprite->Hidden = 1;
}

// Culls one sprite and computes its opacity, wave height and sort key. Returns true when it is visible.
static bool MeasureSprite(HazeSprite* sprite, const HazeCamera* camera, const HazeVec3& eye,
                          const HazeVec3& direction, float strength, float* key) {
    HideSprite(sprite);
    if (sprite->Active == 0 || Equal(F(strength), F(DAT_005f0420))) {
        HideSprite(sprite);
        return false;
    }
    const int inside = gp4::cdecl_<0x00446620, int>(camera, &sprite->BoundsRadius, &sprite->BoundsCentre, 0, 0, 0);
    sprite->Hidden = inside == 0;
    if (sprite->Hidden != 0) {
        return false;
    }

    float waveScale;
    x::Ext distanceScale;
    if (g_bView_ModeForRenderer == 0x80) {
        waveScale = 0.8f;
        distanceScale = F(DAT_0064ab98);
    } else {
        waveScale = 1.5f;
        distanceScale = F(DAT_0064ab9c);
    }

    const x::Ext dx = F(eye.X) - F(sprite->Position.X);
    const x::Ext dy = F(eye.Y) - F(sprite->Position.Y);
    const x::Ext dz = F(eye.Z) - F(sprite->Position.Z);
    const x::Ext range = x::fsqrt(dz * dz + dy * dy + dx * dx);

    x::Ext bias = F(camera->Value90) * F(DAT_005f065c);
    if (Less(bias, F(DAT_005f06ac)) && Greater(F(DAT_005f06b4), bias)) {
        bias = F(DAT_005f06b4);
    } else if (!Less(bias, F(DAT_005f06ac))) {
        bias = range;   // the original duplicates the range here
    }
    const float distance = x::narrow_f32((bias + range) * distanceScale);

    float depthRatio = 0.0f;
    if (!LessOrUnordered(F(distance), F(DAT_0064ab94))) {
        depthRatio = x::narrow_f32((F(distance) - F(DAT_0064ab94)) / (F(DAT_0064ab88) - F(DAT_0064ab94)));
    }

    const x::Ext facing = x::fabs(F(sprite->Facing.Y) * F(DAT_005f06b0) * F(direction.Y) +
                                  F(sprite->Facing.Z) * F(DAT_005f06b0) * F(direction.Z) +
                                  F(sprite->Facing.X) * F(DAT_005f06b0) * F(direction.X));
    float facingFade = x::narrow_f32(facing);
    if (LessOrEqual(facing, F(DAT_005f0420)) || !LessOrUnordered(F(distance), F(DAT_0064ab88)) ||
        LessOrEqual(F(distance), F(DAT_0064ab94))) {
        HideSprite(sprite);
        return false;
    }

    float distanceFade;
    if (Less(F(distance), F(DAT_0064ab90))) {
        distanceFade = x::narrow_f32((F(distance) - F(DAT_0064ab94)) / (F(DAT_0064ab90) - F(DAT_0064ab94)));
    } else if (Greater(F(distance), F(DAT_0064ab8c))) {
        distanceFade = x::narrow_f32(F(DAT_005f0428) - (F(distance) - F(DAT_0064ab8c)) /
                                                           (F(DAT_0064ab88) - F(DAT_0064ab8c)));
    } else {
        distanceFade = 1.0f;
    }
    if (LessOrEqual(F(facingFade), F(DAT_005f04e4))) {
        HideSprite(sprite);
        return false;
    }

    facingFade = x::narrow_f32(Power(F(facingFade), DAT_005f07e8));
    sprite->Opacity = x::narrow_f32(Power(F(distanceFade), DAT_005f07c8) * F(facingFade) * F(strength));
    *key = x::narrow_f32(F(facingFade) * F(depthRatio));

    x::Ext wave = F(distance) * F(waveScale) * F(DAT_005f0afc);
    if (Less(F(DAT_005f0428), wave)) {
        wave = F(DAT_005f0428);
    }
    sprite->WaveHeight = x::narrow_f32(wave * F(sprite->Opacity));
    if (Less(F(sprite->Opacity), F(DAT_005f0428))) {
        sprite->Opacity = x::narrow_f32(Power(F(sprite->Opacity), DAT_005f07f8));
    }
    sprite->WaveDecay = 1.0f;
    return true;
}

// Rebuilds one sprite's mesh, then draws the scene behind it into its texture: the view looks from the eye along
// the (flattened) view direction and the projection window is the sprite's rectangle in that view.
static void RenderSprite(HazeManager* self, HazeSprite* sprite, int order, float phase, const HazeVec3& eye,
                         HazeVec3& direction, const HazeVec3& up, HazeDrawScene_t drawScene) {
    sprite->DrawOrder = static_cast<uint8_t>(order);
    const int image = gp4::thiscall_<0x0045e770, int>(self->Textures, self->TextureIds[order]);
    gp4::thiscall_<0x004a6940, void>(self, sprite, image, phase);
    sprite->Hidden = 0;
    sprite->Yaw = x::narrow_f32(x::fpatan(F(direction.X), F(direction.Z)));

    const x::Ext dz = F(sprite->Position.Z) - F(eye.Z);
    const x::Ext dy = F(sprite->Position.Y) - F(eye.Y);
    HazeVec3 toSprite;
    toSprite.X = x::narrow_f32(F(sprite->Position.X) - F(eye.X));
    toSprite.Y = x::narrow_f32(dy);
    toSprite.Z = x::narrow_f32(dz);
    const float range = x::narrow_f32(x::fsqrt(F(toSprite.X) * F(toSprite.X) + dy * dy + dz * dz));
    sprite->Pitch = x::narrow_f32(x::fpatan(F(eye.Y) - F(sprite->Position.Y), F(range)));

    gp4::stdcall_<0x0055bad9, int>(&toSprite, &toSprite);
    const float nearPlane = x::narrow_f32((F(toSprite.Y) * F(direction.Y) + F(toSprite.Z) * F(direction.Z) +
                                           F(toSprite.X) * F(direction.X)) * F(range));

    direction.Y = 0.0f;
    gp4::stdcall_<0x0055bad9, int>(&direction, &direction);
    HazeVec3 target;
    target.X = x::narrow_f32(F(direction.X) + F(eye.X));
    target.Y = x::narrow_f32(F(direction.Y) + F(eye.Y));
    target.Z = x::narrow_f32(F(direction.Z) + F(eye.Z));

    HazeMatrix view;
    gp4::stdcall_<0x0055d435, int>(&view, &eye, &target, &up);

    HazeVec3 centre = sprite->Position;
    gp4::stdcall_<0x0055bdef, int>(&centre, &centre, &view);

    const float left = x::narrow_f32(F(centre.X) - F(sprite->Width) * F(DAT_005f0424));
    const float top = x::narrow_f32(F(sprite->Height) * F(DAT_005f0424) + F(centre.Y));
    const float right = x::narrow_f32(F(sprite->Width) * F(DAT_005f0424) + F(centre.X));
    const float bottom = x::narrow_f32(F(centre.Y) - F(sprite->Height) * F(DAT_005f0424));

    HazeMatrix projection;
    gp4::stdcall_<0x0055d67d, int>(&projection, left, right, bottom, top, nearPlane, 9000.0f);

    drawScene(&view, &projection, self->TextureIds[order], sprite->Opacity);
}

// Updates and renders the heat-haze sprites: advances the wave phase, culls every sprite and computes its opacity,
// sorts the visible ones by key (comparator 0x004a6f60) and, for the first TextureCount of them, renders the scene
// behind the sprite through the callback; the others are hidden. The two matrices and four dwords passed by value
// are not read.
// FUNCTION: GP4 0x004a6fa0
void __fastcall FUN_004a6fa0(HazeManager* self, void* /*edx*/, float strength, HazeMatrix /*matrix1*/,
                             HazeMatrix /*matrix2*/, uint32_t /*unused33*/, uint32_t /*unused34*/,
                             uint32_t /*unused35*/, uint32_t /*unused36*/, const HazeCamera* camera,
                             HazeDrawScene_t drawScene) {
    if (self->TextureCount == 0) {
        for (int i = 0; i < self->SpriteCount; i++) {
            HideSprite(self->Sprites[i]);
        }
        return;
    }
    if (gp4::thiscall_<0x0045e4b0, uint8_t>(self->Textures) == 0) {
        return;
    }

    const HazeVec3 up = {0.0f, 1.0f, 0.0f};
    HazeVec3 direction = camera->Direction;
    const HazeVec3 eye = camera->Eye;
    const float phase = AdvancePhase();

    float level = strength;
    if (Greater(F(DAT_005f0420), F(strength)) || Less(F(strength), F(DAT_005f04d8))) {
        level = 0.0f;
    }

    uint8_t visible = 0;
    for (uint8_t i = 0; i < self->SpriteCount; i++) {
        float key;
        if (MeasureSprite(self->Sprites[i], camera, eye, direction, level, &key)) {
            DAT_00a5ea40[visible].Sprite = i;
            DAT_00a5ea40[visible].Key = key;
            visible++;
        }
    }

    gp4::cdecl_<0x005daeba, void>(DAT_00a5ea40, static_cast<uint32_t>(visible), 8, GP4_ARRAY(void, 0x004a6f60));

    for (uint8_t order = 0; order < visible; order++) {
        HazeSprite* sprite = self->Sprites[DAT_00a5ea40[order].Sprite];
        if (order >= self->TextureCount) {
            HideSprite(sprite);
        } else {
            RenderSprite(self, sprite, order, phase, eye, direction, up, drawScene);
        }
    }
    gp4::thiscall_<0x0045e4d0, void>(self->Textures);
}

// The callback in the spec is a small test stub given as code dwords: it copies the view matrix to 0x00a51f58, the
// projection to 0x00a50ac8, the texture to 0x00a4df50 and the opacity to 0x00645a78 (the globals where the game's
// own callback 0x00499f80 -> 0x0049a1a0 puts them), so the oracle compares every argument of the last call.
GP4_IMPL(0x004a6fa0, FUN_004a6fa0,
         "thiscall(ptr[0x80]:{"
         "4:ptr[0x8]:{4:ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb80:u32{=2}, "
         "0xb90:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98:i32{=-1,0,1}, 0xb84:u32{=2}, "
         "0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb9c:i32{=-1,0,1}}}, "
         "8:ptr[0x48]:{0xc:ptr[0x100]:{0x18*8/0x1c:u32[0..100]}, 0x18:u32[0..3], 0x1c:u32{=0,1,2,3,7,8}}, "
         "0x10:u8{=0,1,1,2,2,4,8}, "
         "0x14*4/4:ptr[0x70]:{4:u8{=0,1,1,1,1,1}, 8:f32{=0.5,0.0}, 0xc:u8, "
         "0x10:f32{=3.5,-20.25,14.0,40.0}, 0x14:f32{=0.5,3.75,-6.0}, 0x18:f32{=9.0,-17.5,30.125,55.0}, "
         "0x1c:f32{=0.6,-0.45,0.8,0.0001,0.0}, 0x20:f32{=0.1,-0.2,0.0,0.0}, 0x24:f32{=0.7,-0.65,0.9,0.0,0.0}, "
         "0x28:f32{=1.0,2.5,3.25}, 0x2c:f32{=2.0,0.3,1.7}, 0x30:f32{=0.5,1.7}, 0x34:f32{=0.9,1.1}, 0x40:u8{=0,1}, "
         "0x44:nptr[0x10]:com=IDirect3DVertexBuffer8, 0x48:ptr[0x10]:com=IDirect3DIndexBuffer8, "
         "0x58:f32{=3.5,-20.25,14.0}, 0x5c:f32{=0.5,3.75}, 0x60:f32{=9.0,-17.5,30.0}, 0x64:f32{=1.0,5.0,25.0}, "
         "0x68:u8{=0,0,1}}, "
         "0x54:u8{=0,1,2,3,4,4,4}, 0x58*8/4:i32[0..7]}, "
         "f32{=1.0,0.75,0.4,3.0,0.6,2.0,0.0,-1.0,0.00001}, "
         "i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, "
         "i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, "
         "i32, i32, i32, i32, "
         "ptr[0xd0]:{0*20/4:f32{=0.3,-0.4,0.8,-0.9,0.1}, "
         "0xc*5/0x10:f32{=-100.0,-60.0,-200.0,-90.0,-150.0,-80.0,-120.0,40.0}, "
         "0x90:f32{=0.0,1.0,1.5,2.0,3.0,5.0,8.0,12.0,20.0,30.0,45.0,60.0,90.0,150.0,400.0,700.0,1000.0,1500.0,2500.0,5000.0,10000.0,30000.0,100000.0}, "
         "0xac:f32{=0.0,2.5,-4.0}, 0xb0:f32{=1.0,6.5,-2.0}, 0xb4:f32{=0.0,-3.25,8.0}, "
         "0xb8:f32{=0.6,-0.3,0.8}, 0xbc:f32{=0.1,-0.25,0.0}, 0xc0:f32{=0.75,-0.5,0.9}}, "
         "ptr[0x40]:{0:u32{=0x748b5756}, 4:u32{=0x58bf0c24}, 8:u32{=0xb900a51f}, 0xc:u32{=0x00000010}, "
         "0x10:u32{=0x748ba5f3}, 0x14:u32{=0xc8bf1024}, 0x18:u32{=0xb900a50a}, 0x1c:u32{=0x00000010}, "
         "0x20:u32{=0x448ba5f3}, 0x24:u32{=0x50a31424}, 0x28:u32{=0x8b00a4df}, 0x2c:u32{=0xa3182444}, "
         "0x30:u32{=0x00645a78}, 0x34:u32{=0xccc35e5f}}) -> void; "
         "gfields={0x00a5da34:f32{=0.0526,0.3}, 0x00a5da38:f32{=0.0526,0.7}, 0x00a5b460:f32{=0.0,0.25}, "
         "0x00a5b464:f32{=0.0,0.5}, 0x00a5b468:f32{=0.0526,1.3}, 0x00a5b46c:f32{=0.0526,0.9}, "
         "0x00a5da40*256/16:f32{=0.5,-1.25,3.0,0.1}, 0x00a5da44*256/16:f32{=0.7,-0.3,2.0}, "
         "0x00a5da48*256/16:f32{=-0.9,0.35,1.0}, "
         "0x0064ab84:f32{=1.0,0.35,20.0}, 0x0064ab88:f32{=100.0,70.0,60000.0}, 0x0064ab8c:f32{=40.0,55.0}, "
         "0x0064ab90:f32{=20.0,30.0}, 0x0064ab94:f32{=2.0,12.0}, 0x0064ab98:f32{=1.0,0.6,0.05,300.0}, "
         "0x0064ab9c:f32{=1.0,1.5,0.05,300.0}, 0x00a5ea40*32/4:i32, 0x00a5eac0:u32{0,1000,0xffffffff}, 0x00a5eac4:f32{=0.0,3.5,200.25}, "
         "0x00a6e21c:u8{=0x80,0,1}}")

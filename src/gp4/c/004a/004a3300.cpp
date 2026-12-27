#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>
#include <gp4/types/Class_005f0548.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::ext_i64;
using gp4::x87::fchs;
using gp4::x87::fcom;
using gp4::x87::fpatan;
using gp4::x87::narrow_f32;

const uint32_t kMaxPicked = 0x200;
const int kFaceCount = 6;
const uint32_t kLess = 0x100;       // C0 of the x87 status word
const uint32_t kLessMask = 0x500;   // C0 | C2

#pragma pack(push, 1)
struct Vec3_004a3300 { float x, y, z; };

// Bounding sphere record of a scene node, 0x3c bytes.
struct Bounds_004a3300 {
    uint8_t Unknown00[4];
    float Radius04;
    Vec3_004a3300 Centre08;
    uint8_t Unknown14[0x28];
};
// Draw record of a scene node, 0x14 bytes.
struct Item_004a3300 {
    uint32_t Flags00;            // 4: always queued, 8: picked for the reflection, 0x40: translucent
    uint8_t Unknown04[0xc];
    float Alpha10;
};
struct NodeTables_004a3300 {
    Item_004a3300* Items00;
    Bounds_004a3300* Bounds04;
};
// Scene node, 0x34 bytes (the array at Class_005f0548::object_1b4).
struct Node_004a3300 {
    uint8_t Unknown00[8];
    NodeTables_004a3300* Tables08;
    int32_t Index0c;
    uint8_t Unknown10[4];
    uint32_t HasBounds14;
    uint8_t Unknown18[0x1c];
};
// Grid cursor, one per car, 0x34 bytes (FUN_004b38d0 starts it, FUN_004b3a10 advances it).
struct GridCursor_004a3300 {
    Vec3_004a3300 Position00;
    float Range0c;
    uint32_t Node10;
    uint8_t Unknown14[0x20];
};
struct CubeFace_004a3300 {
    Vec3_004a3300 Forward;
    Vec3_004a3300 Up;
};
struct Car_004a3300 {
    uint8_t Unknown00[0x364];
    Vec3_004a3300 Position364;
};
struct Weather_004a3300 {
    uint8_t Unknown00[0x18];
    float Unknown18;
    uint8_t Unknown1c[4];
    float Unknown20;
    uint8_t Unknown24[0x18];
    float Blend3c;
    uint8_t Unknown40;
    uint8_t LevelA41;
    uint8_t Unknown42[0xf];
    uint8_t LevelB51;
};
struct Shader_004a3300 {
    uint8_t Unknown00[0x62];
    uint8_t Flag62;
    uint8_t Unknown63;
    uint32_t Ambient64;
    uint32_t Ambient68;
};
struct Frustum_004a3300 { uint32_t Data[0x31]; };
#pragma pack(pop)

#define g_pD3DEngine GP4_GLOBAL(Class_005f04b8*, 0x00a4dc28)
#define g_pWeatherManager GP4_GLOBAL(Weather_004a3300*, 0x00a53348)
#define g_pSkyDome GP4_GLOBAL(void*, 0x00a53980)
#define arrCars GP4_ARRAY(Car_004a3300*, 0x00a51fd8)
#define g_anHorizonNodeIdx GP4_ARRAY(int32_t, 0x00a4fbc8)
#define g_nHorizonNodes GP4_GLOBAL(uint8_t, 0x00a51978)
#define g_pScene GP4_GLOBAL(Class_005f0548*, 0x00a58b30)
#define g_pSceneGrid GP4_GLOBAL(void*, 0x00a58b1c)
#define g_aGridCursors GP4_ARRAY(GridCursor_004a3300, 0x00a58658)
#define g_nPicked GP4_GLOBAL(uint32_t, 0x00a58ad0)
#define g_aPickedDistance GP4_ARRAY(float, 0x00a565b0)
#define g_aPickedNode GP4_ARRAY(uint32_t, 0x00a56f30)
#define g_aPickedOrder GP4_ARRAY(uint32_t, 0x00a57730)
#define g_aCubeFaces GP4_ARRAY(CubeFace_004a3300, 0x00a57f30)
#define g_anTargets GP4_ARRAY(int32_t, 0x0064a908)
#define g_nInitFlags GP4_GLOBAL(uint8_t, 0x00a58454)
#define g_vEyeOffset GP4_GLOBAL(Vec3_004a3300, 0x00a58b10)
#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)   // 0.0
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)   // 1.0
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)   // 255.0
#define DAT_005f08f0 GP4_GLOBAL(float, 0x005f08f0)
#define DAT_0064a968 GP4_GLOBAL(float, 0x0064a968)
#define DAT_0064a96c GP4_GLOBAL(float, 0x0064a96c)
#define DAT_0064a970 GP4_GLOBAL(float, 0x0064a970)
#define DAT_0064a974 GP4_GLOBAL(float, 0x0064a974)
#define DAT_0064b2a4 GP4_GLOBAL(float, 0x0064b2a4)

// The engine's matrices lie in the padding of the shared type.
#define ENGINE_WORLD(engine) GP4_FIELD(D3DMATRIX, engine, 0x2018)
#define ENGINE_VIEW(engine) GP4_FIELD(D3DMATRIX, engine, 0x2058)
#define ENGINE_PROJECTION(engine) GP4_FIELD(D3DMATRIX, engine, 0x2098)
#define ENGINE_INVERSE_VIEW(engine) GP4_FIELD(D3DMATRIX, engine, 0x2420)
#define ENGINE_REFLECTION(engine) GP4_FIELD(D3DMATRIX, engine, 0x2460)

static __declspec(noinline) uint32_t Truncate(const Ext& value) {
    gp4::Regs r{};
    r.st_in = 1;
    gp4::x87::set_in_st(r, 0, value);
    gp4::call_regs(0x005daabc, r);   // __ftol
    return r.eax;
}

static __forceinline bool Less(const Ext& a, const Ext& b) {
    return (fcom(a, b) & kLessMask) == kLess;
}

static __forceinline uint32_t OpaqueGrey(uint32_t level) {
    return (((level | 0xffffff00u) << 8 | level) << 8) | level;
}

static __forceinline void SetRenderState(int state, uint32_t value) {
    gp4::thiscall_<0x0044d290, void>(g_pD3DEngine, state, value);   // DeviceQueueRenderState
}

static __forceinline void DisableLight0() {
    Class_005f04b8* engine = g_pD3DEngine;
    if (engine->device_008->LightEnable(0, 0) >= 0) {
        engine->lightEnabled_534[0] = 0;
    }
}

static __forceinline void DisableDepthAndFog() {
    SetRenderState(7, 0);      // D3DRS_ZENABLE
    SetRenderState(0x1c, 0);   // D3DRS_FOGENABLE
}

static __forceinline void SetWorld(const D3DMATRIX* world) {
    Class_005f04b8* engine = g_pD3DEngine;
    IDirect3DDevice8* device = engine->device_008;
    ENGINE_WORLD(engine) = *world;
    device->SetTransform(0x100, world);
}

static __forceinline void SetProjection(const D3DMATRIX* projection) {
    Class_005f04b8* engine = g_pD3DEngine;
    IDirect3DDevice8* device = engine->device_008;
    ENGINE_PROJECTION(engine) = *projection;
    device->SetTransform(3, projection);
}

// Sets the view matrix and derives the reflection texture matrix from its rotation, turned to light 0.
static __declspec(noinline) void SetView(Class_005f04b8* engine, const D3DMATRIX* view) {
    D3DMATRIX inverse, rotation, scale, texture;
    D3DLIGHT8 light;

    ENGINE_VIEW(engine) = *view;
    inverse = *view;
    gp4::stdcall_<0x0055c8fa, int>(&inverse, 0, &inverse);           // D3DXMatrixInverse
    ENGINE_INVERSE_VIEW(engine) = inverse;
    if (engine->lightCached_20d8 != 0) {
        light = engine->light0_20e0;
    }
    inverse.m[3][2] = 0.0f;
    inverse.m[3][1] = 0.0f;
    inverse.m[3][0] = 0.0f;
    const float angle = narrow_f32(fpatan(fchs(ext_f32(light.Direction.x)), fchs(ext_f32(light.Direction.z))));
    gp4::stdcall_<0x0055ce65, int>(&rotation, angle);
    gp4::stdcall_<0x0055c3ee, int>(&inverse, &inverse, &rotation);   // D3DXMatrixMultiply

    texture.m[0][0] = 0.5f;
    texture.m[0][1] = 0.0f;
    texture.m[0][2] = 0.0f;
    texture.m[0][3] = 0.0f;
    texture.m[1][0] = 0.0f;
    texture.m[1][1] = 0.0f;
    texture.m[1][2] = 0.0f;
    texture.m[1][3] = 0.0f;
    texture.m[2][0] = 0.0f;
    texture.m[2][1] = 0.5f;
    texture.m[2][2] = 1.0f;
    texture.m[2][3] = 0.0f;
    texture.m[3][0] = 0.5f;
    texture.m[3][1] = 0.0f;
    texture.m[3][2] = 0.0f;
    texture.m[3][3] = 1.0f;
    gp4::stdcall_<0x0055ccbb, int>(&scale, 0.85f, 0.85f, 0.85f);
    gp4::stdcall_<0x0055c3ee, int>(&texture, &inverse, &texture);
    gp4::stdcall_<0x0055c3ee, int>(&texture, &scale, &texture);
    IDirect3DDevice8* device = engine->device_008;
    ENGINE_REFLECTION(engine) = texture;
    device->SetTransform(2, view);
}

// Switches the scene's colour override (black) and passes it on to every material record.
static __forceinline void SetColourOverride(Class_005f0548* scene, uint8_t enabled) {
    scene->flag_23c = enabled;
    if (scene->flag_23c != 0) {
        GP4_FIELD(uint32_t, scene, 0x240) = 0;
        GP4_FIELD(uint32_t, scene, 0x250) = 0;
        GP4_FIELD(uint32_t, scene, 0x244) = 0;
        GP4_FIELD(uint32_t, scene, 0x248) = 0;
        GP4_FIELD(uint32_t, scene, 0x24c) = 0;
    }
    for (uint32_t i = 0; i < scene->field_1ec; i++) {
        gp4::thiscall_<0x00464fb0, void>(scene->records + i * 0x1cc);
    }
}

static __forceinline Node_004a3300* FindNode(Class_005f0548* scene, uint32_t index) {
    return index < scene->group_1b0 ? static_cast<Node_004a3300*>(scene->object_1b4) + index : nullptr;
}

static __forceinline bool IsCulled(const Frustum_004a3300* frustum, uint32_t node) {
    return gp4::thiscall_<0x00458490, uint8_t>(g_pScene, frustum, node) != 0;
}

static __forceinline void DrawNode(Class_005f0548* scene, uint32_t node) {
    typedef void(__fastcall * Draw_t)(Class_005f0548*, void*, uint32_t, const void*, int);
    static_cast<const Draw_t*>(scene->vtable)[4](scene, 0, node, 0, 0);
}

// Walks the scene grid around the car and lists the flagged nodes closer to the eye than `rangeSq`,
// sorted by distance. Returns whether any was found.
static __declspec(noinline) int PickNodes(int car, const Vec3_004a3300* eye, float range, float rangeSq) {
    GridCursor_004a3300* cursor = &g_aGridCursors[car];
    cursor->Range0c = range;
    Vec3_004a3300 centre = arrCars[car]->Position364;
    float radius;
    cursor->Position00 = centre;
    int found = gp4::cdecl_<0x004b38d0, int8_t>(g_pSceneGrid, cursor);
    if (found == 0) {
        return 0;
    }
    g_nPicked = 0;
    do {
        if (gp4::thiscall_<0x00457710, uint8_t>(g_pScene, cursor->Node10) != 0) {
            const uint32_t index = cursor->Node10;
            Node_004a3300* node = FindNode(g_pScene, index);
            if (node->HasBounds14 != 0) {
                Bounds_004a3300* bounds = &node->Tables08->Bounds04[node->Index0c];
                radius = bounds->Radius04;
                centre = bounds->Centre08;
            }
            const Ext dz = ext_f32(centre.z) - ext_f32(eye->z);
            const Ext dy = ext_f32(centre.y) - ext_f32(eye->y);
            const Ext dx = ext_f32(centre.x) - ext_f32(eye->x);
            const Ext distance = dx * dx + dy * dy + dz * dz
                - ext_f32(radius) * ext_f32(radius) * ext_f32(DAT_005f0424);
            if (Less(distance, ext_f32(rangeSq))) {
                const uint32_t n = g_nPicked;
                g_aPickedDistance[n] = narrow_f32(distance);
                g_aPickedNode[n] = index;
                g_aPickedOrder[n] = n;
                g_nPicked = n + 1;
            }
        }
        if (g_nPicked >= kMaxPicked) {
            break;
        }
    } while (gp4::cdecl_<0x004b3a10, uint8_t>(g_pSceneGrid, cursor) != 0);
    if (g_nPicked == 0) {
        return 0;
    }
    gp4::cdecl_<0x005daeba, void>(g_aPickedOrder, g_nPicked, 4, 0x004a2c10);   // qsort by distance
    return found;
}

// Draws the picked nodes that are in the frustum, fading out those beyond the near part of the range.
static __declspec(noinline) void DrawPicked(const Frustum_004a3300* frustum, float range) {
    const Ext fade = ext_f32(DAT_0064a974) * ext_f32(range);
    const Ext solid = ext_f32(range) - fade;
    const float fadeSq = narrow_f32(fade * fade);
    const float solidSq = narrow_f32(solid * solid);
    for (uint32_t i = 0; i < g_nPicked; i++) {
        const uint32_t slot = g_aPickedOrder[i];
        const float distance = g_aPickedDistance[slot];
        const uint32_t index = g_aPickedNode[slot];
        if (IsCulled(frustum, index)) {
            continue;
        }
        Ext alpha;
        bool translucent;
        const uint32_t order = fcom(ext_f32(distance), ext_f32(solidSq)) & 0x4100;
        if (order == 0x100 || order == 0x4000) {
            alpha = ext_f32(DAT_005f0428);
            translucent = false;
        } else {
            alpha = ext_f32(DAT_005f0428) - (ext_f32(distance) - ext_f32(solidSq)) / ext_f32(fadeSq);
            translucent = true;
            if ((fcom(alpha, ext_f32(DAT_005f0420)) & 0x4100) != 0) {
                continue;
            }
        }
        Node_004a3300* node = FindNode(g_pScene, index);
        node->Tables08->Items00[node->Index0c].Alpha10 = narrow_f32(alpha);
        Item_004a3300* item = &node->Tables08->Items00[node->Index0c];
        if (Less(ext_f32(item->Alpha10), ext_f32(DAT_005f0428))) {
            item->Flags00 |= 0x40;
        } else {
            item->Flags00 &= ~0x40u;
        }
        Class_005f0548* scene = g_pScene;
        if (!translucent) {
            node = FindNode(scene, index);
            if ((node->Tables08->Items00[node->Index0c].Flags00 & 4) == 0) {
                DrawNode(scene, index);
                continue;
            }
        }
        gp4::thiscall_<0x0044bd00, void>(g_pD3DEngine, scene, index);
    }
    gp4::thiscall_<0x0044c080, void>(g_pD3DEngine);
}

static __declspec(noinline) void RenderCubeMap(int target, const int32_t* textures, Vec3_004a3300& eye, int car,
                                               uint32_t& range, int face) {
    if ((g_nInitFlags & 1) == 0) {
        g_nInitFlags |= 1;
        g_vEyeOffset.x = 0.0f;
        g_vEyeOffset.y = -0.25f;
        g_vEyeOffset.z = 0.0f;
        gp4::cdecl_<0x005daa79, int>(0x004a4210);                    // atexit
    }
    eye.x = g_vEyeOffset.x + eye.x;
    eye.y = g_vEyeOffset.y + eye.y;
    eye.z = g_vEyeOffset.z + eye.z;
    if (!gp4::thiscall_<0x0044b400, uint8_t>(g_pD3DEngine, g_anTargets[(int8_t)target], 0, 0, 0, 1.0f, 0, 0)) {
        return;   // BeginRenderToRenderTarget failed
    }

    const Ext rangeExt = ext_i64((int64_t)(uint64_t)range);
    const float rangeF = narrow_f32(rangeExt);
    const float rangeSq = narrow_f32(rangeExt * ext_f32(rangeF));
    if (range != 0) {
        range = PickNodes(car, &eye, rangeF, rangeSq);
    }

    int8_t currentFace;
    int8_t endFace;
    if ((uint8_t)face == 0xff) {
        currentFace = 0;
        endFace = kFaceCount;
    } else {
        currentFace = (int8_t)face;
        endFace = (int8_t)(face + 1);
    }

    const D3DMATRIX savedWorld = ENGINE_WORLD(g_pD3DEngine);
    const D3DMATRIX savedView = ENGINE_VIEW(g_pD3DEngine);
    const D3DMATRIX savedProjection = ENGINE_PROJECTION(g_pD3DEngine);
    DisableLight0();
    SetRenderState(0x89, 1);   // D3DRS_LIGHTING

    Weather_004a3300* weather = g_pWeatherManager;
    const Ext brightness = (ext_f32(DAT_005f0428) - ext_f32(weather->Unknown20)) * ext_f32(weather->Unknown18)
        * ext_f32(DAT_005f08f0);
    const float light = Less(ext_f32(DAT_005f0428), brightness) ? 1.0f : narrow_f32(brightness);
    const Ext scaledLight = ext_f32(light) * ext_f32(DAT_0064b2a4);
    const float skyLight = narrow_f32(scaledLight);
    uint32_t level = Truncate(scaledLight * ext_f32(DAT_0064a968) * ext_f32(DAT_005f0448));
    if (level > 0xff) {
        level = 0xff;
    }
    const uint32_t ambient = OpaqueGrey(level);

    const uint8_t savedOverride = g_pScene->flag_23c;
    SetColourOverride(g_pScene, 1);
    Shader_004a3300* shader = gp4::cdecl_<0x0045ee70, Shader_004a3300*>(0xb);   // GetShader
    shader->Flag62 = 0;
    shader->Ambient68 = ambient;
    SetRenderState(0x8b, ambient);   // D3DRS_AMBIENT
    shader->Ambient64 = ambient;

    weather = g_pWeatherManager;
    const Ext blend = ext_f32(weather->Blend3c);
    const Ext grey = ext_i32(weather->LevelB51) * (ext_f32(DAT_005f0428) - blend) + ext_i32(weather->LevelA41) * blend;
    const uint32_t clearColour = OpaqueGrey(Truncate(grey * ext_f32(DAT_0064a96c)));

    D3DMATRIX projection;
    gp4::stdcall_<0x0055d5e9, int>(&projection, 1.5707964f, 1.0f, 0.3f, 8000.0f);   // D3DXMatrixPerspectiveFov
    SetProjection(&projection);

    D3DMATRIX identity;
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            identity.m[row][col] = row == col ? 1.0f : 0.0f;
        }
    }

    for (; currentFace < endFace; currentFace++) {
        gp4::thiscall_<0x0044bcd0, uint8_t>(g_pD3DEngine, (int)currentFace);
        gp4::thiscall_<0x0044cb20, int>(g_pD3DEngine, 0, 0, 3, clearColour, 1.0f, 0);   // D3DEngine_Clear

        const CubeFace_004a3300* cubeFace = &g_aCubeFaces[currentFace];
        Vec3_004a3300 lookAt = cubeFace->Forward;
        lookAt.x = lookAt.x + eye.x;
        Vec3_004a3300 up = cubeFace->Up;
        lookAt.y = lookAt.y + eye.y;
        lookAt.z = lookAt.z + eye.z;
        D3DMATRIX view;
        gp4::stdcall_<0x0055d435, int>(&view, &eye, &lookAt, &up);   // D3DXMatrixLookAt
        Frustum_004a3300 frustum;
        gp4::cdecl_<0x00446240, int>(&frustum, &view, &projection);  // ViewFrustum_BuildFromViewProj
        SetView(g_pD3DEngine, &view);

        DisableLight0();
        DisableDepthAndFog();
        if (currentFace != 3) {
            gp4::cdecl_<0x004a2c60, void>(&eye, textures, (int)currentFace, light);
        }
        DisableDepthAndFog();
        SetWorld(&identity);
        if (currentFace != 3) {
            const Ext sky = ext_f32(skyLight) * ext_f32(DAT_0064a970);
            const float skyGrey = Less(ext_f32(DAT_005f0428), sky) ? 1.0f : narrow_f32(sky);
            gp4::thiscall_<0x0046ece0, int>(g_pSkyDome, &frustum, skyGrey, skyGrey, 1);   // CSkyDome_Render
        }
        DisableLight0();
        DisableDepthAndFog();
        if (currentFace != 2) {
            SetRenderState(0x89, 0);
            gp4::cdecl_<0x004a3000, void>(eye);
        }
        SetRenderState(0x89, 0);
        if (currentFace != 3 && currentFace != 2) {
            for (int i = 0; i < g_nHorizonNodes; i++) {
                if (!IsCulled(&frustum, g_anHorizonNodeIdx[i])) {
                    DrawNode(g_pScene, g_anHorizonNodeIdx[i]);
                }
            }
        }
        SetRenderState(7, 1);
        SetRenderState(0xe, 1);   // D3DRS_ZWRITEENABLE
        if (range != 0) {
            DrawPicked(&frustum, rangeF);
        }
    }

    gp4::thiscall_<0x0044c4c0, int>(g_pD3DEngine, 1);   // D3DEngine_EndRender
    shader->Ambient68 = 0;
    SetColourOverride(g_pScene, savedOverride);
    shader->Flag62 = 1;
    SetWorld(&savedWorld);
    SetView(g_pD3DEngine, &savedView);
    SetProjection(&savedProjection);
}

// Renders a car's reflection cube map: the environment around `eye` (sky, horizon, and the scene nodes within
// `range` of the car) into the cube render target `target`. `face` selects one cube face, -1 all six.
// As in the original, `eye` is moved by the global offset and `range` becomes the found flag in their argument slots.
// FUNCTION: GP4 0x004a3300
void __cdecl FUN_004a3300(int target, const int32_t* textures, Vec3_004a3300 eye, int car, uint32_t range, int face) {
    RenderCubeMap(target, textures, eye, car, range, face);
}
GP4_IMPL(0x004a3300, FUN_004a3300,
         "cdecl(i32[0..3], nptr[0x28]:{0xc*6/4:i32{=0xffffffff,0,1,2}}, f32[-20.0..20.0], f32[-5.0..5.0], f32[-20.0..20.0], i32[0..21], u32{=0,5,40,60,200}, i32{=0xffffffff,0xffffffff,0,1,2,3,4,5}) -> void; "
         "gfields={0x00a58454:u8{=0,1,1}, 0x00a58b10*3/4:f32{=0.0,-0.25,0.5}, 0x0064a908*4/4:u32[0..3], "
         "0x00a4dc28:ptr[0x2ba0]:{0:u32{=0x005f04b8}, "
         "4:ptr[0x940]:{0x24:ptr[0x260]:{8*8/0x4c:u8{=0,1}, 0x28*8/0x4c:u32{=0x100}, 0x38*8/0x4c:u32{=0,0x1000,0x2000}, 0x40*8/0x4c:ptr[16]:com=IDirect3DSurface8, 0x44*8/0x4c:nptr[0x10]:{0:ptr[0x40]:{0x14:u32{=0x005b73b0}, 0x24:u32{=0x005b73b0}, 0x28:u32{=0x005a82b0}}}, 0x48*8/0x4c:u32{=0xffffffff}}}, "
         "8:ptr[16]:com=IDirect3DDevice8, 0x1c*6/4:u32[0..640], 0x34*256/4:u32{=0,1,2}, 0x434*256/1:u8{0,0x80}, 0x534*8/4:u32{=0,1}, 0x554:u32{=2,3}, 0x559:u8{=0,1,2,8}, 0x55c*4/4:u32[0..4], 0x570:u32{=0xffffffff,0,1}, "
         "0x574*256/1:u8{=0xff,0xff,0xff,0,1,2}, 0x674*256/8:u32{=0,1,2}, 0x678*256/8:u8[0..255], 0xe74:u8[0..6], "
         "0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:u8{0,0x80}, 0x1378*256/4:u32{=0xffffffff,0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1,2}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f78:u8[0..6], "
         "0x1f7c*8/4:u32{=0,0x1000}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8{=0,1,0x80}, 0x1fb0:u32{=0,0x1000}, 0x1fc0:u32{=0,0x14}, 0x1fd0:u32{=0,0x2000}, 0x1fd4:u32{=0,1}, "
         "0x1fd8*16/4:f32{=0.0,1.0,-1.0,0.5}, 0x2018*16/4:f32{=0.0,1.0,-1.0,0.5,3.25}, "
         "0x2058:f32{=1.0,0.5}, 0x205c*4/4:f32{=0.0,0.25}, 0x206c:f32{=1.0,2.0}, 0x2070*4/4:f32{=0.0,0.25}, 0x2080:f32{=1.0,-1.0}, 0x2084:f32{=0.0}, 0x2088*3/4:f32{=0.0,3.0,-7.5}, 0x2094:f32{=1.0}, "
         "0x2098*16/4:f32{=0.0,1.0,-1.0,0.5,3.25}, 0x20d8:u8{=1,2}, 0x20e0*26/4:f32{=0.25,1.0,-2.0,3.5}, 0x24a0:u32, 0x24a4:u8{=0}, 0x24a8:u32{=0}, 0x24ac:u32{=0x400}, 0x24b0:ptr[0x1800]:bytes, 0x24b4:ptr[0x100]:bytes, "
         "0x24b8:u8{=0,1}, 0x24b9:u8{=1,1,0}, 0x24ba:u8{=0,1}, 0x24bc:u32{=0,1}, 0x24c0:u32{=0}}, "
         "0x00a53348:ptr[0x100]:{0x18:f32{=0.0,0.3,0.9,2.0,5.0}, 0x20:f32{=0.0,0.25,0.75}, 0x3c:f32{=0.0,0.3,1.0}, 0x41:u8, 0x51:u8}, "
         "0x0064b2a4:f32{=0.4,1.0,1.5}, 0x0064a968:f32{=0.35,1.0,1.75}, 0x0064a96c:f32{=0.5,0.8,1.0}, 0x0064a970:f32{=0.6,1.0,1.4}, 0x0064a974:f32{=0.2,0.5,0.9}, "
         "0x009fb424:ptr[0x70]:bytes, 0x00a51fd8*22/4:ptr[0x374]:{0x364:f32[-20.0..20.0], 0x368:f32[-5.0..5.0], 0x36c:f32[-20.0..20.0]}, "
         "0x00a57f30:f32{=1.0,2.0}, 0x00a57f34*2/4:f32{=0.0}, 0x00a57f3c*3/4:f32{=0.0}, 0x00a57f40:f32{=1.0,0.5}, "
         "0x00a57f48:f32{=-1.0,-2.0}, 0x00a57f4c*2/4:f32{=0.0}, 0x00a57f54*3/4:f32{=0.0}, 0x00a57f58:f32{=1.0,0.5}, "
         "0x00a57f60*3/4:f32{=0.0}, 0x00a57f64:f32{=1.0,2.0}, 0x00a57f6c*3/4:f32{=0.0}, 0x00a57f74:f32{=-1.0,-0.5}, "
         "0x00a57f78*3/4:f32{=0.0}, 0x00a57f7c:f32{=-1.0,-2.0}, 0x00a57f84*3/4:f32{=0.0}, 0x00a57f8c:f32{=1.0,0.5}, "
         "0x00a57f90*3/4:f32{=0.0}, 0x00a57f98:f32{=1.0,2.0}, 0x00a57f9c*3/4:f32{=0.0}, 0x00a57fa0:f32{=1.0,0.5}, "
         "0x00a57fa8*3/4:f32{=0.0}, 0x00a57fb0:f32{=-1.0,-2.0}, 0x00a57fb4*3/4:f32{=0.0}, 0x00a57fb8:f32{=1.0,0.5}, "
         "0x00a58b1c:ptr[0x2018]:{4:ptr[0x40]:{0:u16{=5,3,0,5}, 2:u16{=0}, 4*8/2:u16{=0,1,2,3,3,0x4001,0x8002,9}}, 0x2008:f32{=-100.0}, 0x200c:f32{=100.0}, 0x2010:f32{=-100.0}, 0x2014:f32{=100.0}}, "
         "0x00a51978:u8[0..3], 0x00a4fbc8*4/4:i32{=0,1,2,3,0xffffffff}, "
         "0x00a58b2c:u32{=0,0x1000,0x1000}, 0x00a58ae0*6/4:i32{=0xffffffff,0,1,2}, 0x00a58440:i32{=0xffffffff,0,1,2,3}, 0x00a56db0*96/4:f32{=0.0,1.0,-2.5,7.25}, 0x0064a960*2/4:f32{=0.0,1.0,2.5}, "
         "0x00a53980:ptr[0x100]:{0x28:u32{=0,1,1}, 0x2c:ptr[0x24b0]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*0x100/4:u32{=0,1}, 0x8c:u32{=0,1,2,3}, 0x434*0x100/1:i8, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x574*0x100/1:u8{=0xff,0,1,2}, 0x674*0x100/8:u32{=0,1}, 0xe74:u8{=0,1,2}, "
         "0xe78*0x100/4:u32{=0,1,2}, 0x1278*0x100/1:i8, 0x1378*0x100/4:u32{=0xffffffff,0,1,2}, 0x1778*0x100/8:u32{=0,1}, 0x177c*0x100/8:u8{=0,1,2}, 0x177d*0x100/8:u8{=0,1,2,3}, 0x1f78:u8{=0,1,2}, 0x1f7c*8/4:u32{=0,1,0x1234}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:u32{=0x00a49a80}, 0x1fac:u8{=0,1,0x80}, 0x1fb0:u32{=0x1111,0x2222}, 0x1fc0:u32{=0x18,0x20}, 0x2018*16/4:f32{=0.0,1.0,-1.0}}, 0x30*16/4:u32{=0,1,0x1234}}, "
         "0x009fa980:u32{=0,1}, 0x00a49ad4:u32{=0x1111,0x2222}, 0x00a49ad8:u32{=0,2,4,8}, 0x00a49adc:u32{=0x1111,0x2222}, 0x00a49ae0:u32{=0,2,4}, 0x00a49470*48/4:f32[-50.0..50.0], 0x00a49778*48/4:f32[-50.0..50.0], "
         "0x00a58b30:ptr[0x298]:{0:u32{=0x005f0548}, "
         "0x1ac:ptr[0x2000]:{4:u32{=0}, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1,2}, 0x434*256/1:u8{0,0x80}, 0x574*256/1:u8{=0xff,0xff,0,1,2}, 0xe74:u8[0..6]}, "
         "0x1b0:u32{=4}, "
         "0x1b4:ptr[0xd0]:{"
         "8:ptr[0x10]:{0:ptr[0x50]:{0*4/0x14:u32{=8,0xc,0x108,9,0x10c,0x48}, 0x10*4/0x14:f32{=1.0,0.5,0.0}}, 4:ptr[0xf0]:{0*60/4:f32[-30.0..30.0], 0*4/0x3c:f32{=0.5,1.0,20.0}, 4*4/0x3c:f32{=0.5,5.0,20.0}, 0x38*4/0x3c:u8{=1}}}, 0xc:u32[0..3], 0x10:u32[0..1], 0x14:u32{=1}, "
         "0x3c:ptr[0x10]:{0:ptr[0x50]:{0*4/0x14:u32{=8,0xc,0,9,0x48}, 0x10*4/0x14:f32{=1.0,0.5,0.0}}, 4:ptr[0xf0]:{0*60/4:f32[-30.0..30.0], 0*4/0x3c:f32{=0.5,1.0,20.0}, 4*4/0x3c:f32{=0.5,5.0,20.0}, 0x38*4/0x3c:u8{=1}}}, 0x40:u32[0..3], 0x44:u32[0..1], 0x48:u32{=0,1}, "
         "0x70:ptr[0x10]:{0:ptr[0x50]:{0*4/0x14:u32{=8,0xc,0x108,9,0x10c,0x48}, 0x10*4/0x14:f32{=1.0,0.5,0.0}}, 4:ptr[0xf0]:{0*60/4:f32[-60.0..60.0], 0*4/0x3c:f32{=0.5,1.0,20.0}, 4*4/0x3c:f32{=0.5,5.0,20.0}, 0x38*4/0x3c:u8{=1}}}, 0x74:u32[0..3], 0x78:u32[0..1], 0x7c:u32{=1}, "
         "0xa4:ptr[0x10]:{0:ptr[0x50]:{0*4/0x14:u32{=8,0xc,0,8,0x48}, 0x10*4/0x14:f32{=1.0,0.5,0.0}}, 4:ptr[0xf0]:{0*60/4:f32[-60.0..60.0], 0*4/0x3c:f32{=0.5,1.0,20.0}, 4*4/0x3c:f32{=0.5,5.0,20.0}, 0x38*4/0x3c:u8{=1}}}, 0xa8:u32[0..3], 0xac:u32[0..1], 0xb0:u32{=0,1}}, "
         "0x1bc:ptr[0xf0]:{0*60/4:f32[-30.0..30.0]}, 0x1c0:ptr[0x260]:{0*0x98/4:f32{=0.0,1.0,-1.0,2.5}, 0x90*4/0x94:u8{=0,1}}, 0x1e4:ptr[0x40]:bytes, 0x1e8:u32[0..4], 0x1ec:u32[0..2], "
         "0x1f0:ptr[0x398]:{4*2/0x1cc:ptr[0x298]:{0x23c:u8{=0,1}, 0x240:u32, 0x244*3/4:f32, 0x250:u32}, 0x170*2/0x1cc:u32{=0}, 0x1a0*9/4:f32, 0x36c*9/4:f32}, "
         "0x1f8:u8{=0,1}, 0x1fc:u32[0..3], 0x23c:u8{=0,1}, 0x240*5/4:u32, 0x294:u8{=0}}}; "
         "comfail=off:IDirect3DSurface8::GetDesc")

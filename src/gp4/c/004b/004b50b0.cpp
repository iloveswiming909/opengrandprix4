#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>
#include <gp4/types/Class_005f0504.h>

const int32_t kVertexStride = 0x28;
const int32_t kNoTexture = -1;
const int32_t kLastGroupKey = 0x19;
const int32_t kSplitKey = 0x63;      // the quads from here on belong to the second pass only

#pragma pack(push, 1)
// Texture record of the handle manager's pool_024, 0x4c bytes.
struct TextureRecord_004b50b0 {
    uint8_t Unknown00[0x38];
    IDirect3DBaseTexture8* Texture38;
    uint8_t Unknown3c[0x10];
};
#pragma pack(pop)

typedef int32_t(__fastcall* DrawNode_004b50b0)(void* self, void* edx, int32_t node, int32_t a, int32_t b);

// Per vertex buffer: the buffer, its vertex count and one group key per quad (6 vertices).
#define g_pVertices0 GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a67660)
#define g_pVertices1 GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a67664)
#define g_pVertices2 GP4_GLOBAL(IDirect3DVertexBuffer8*, 0x00a67668)
#define g_nVertices0 GP4_GLOBAL(int32_t, 0x00a67638)
#define g_nVertices1 GP4_GLOBAL(int32_t, 0x00a66d0c)
#define g_nVertices2 GP4_GLOBAL(int32_t, 0x00a66978)
#define g_pKeys0 GP4_GLOBAL(int32_t*, 0x00a6767c)
#define g_pKeys1 GP4_GLOBAL(int32_t*, 0x00a67688)
#define g_pKeys2 GP4_GLOBAL(int32_t*, 0x00a67694)
// Group key -> texture record index, -1 for none.
#define g_aBaseTexture0 GP4_ARRAY(int32_t, 0x0065e430)
#define g_aBaseTexture1 GP4_ARRAY(int32_t, 0x0065e498)
#define g_aSecondTexture0 GP4_ARRAY(int32_t, 0x0065e500)
#define g_aSecondTexture1 GP4_ARRAY(int32_t, 0x0065e568)
// The three visible ranges of the scene node list.
#define g_aNodes GP4_ARRAY(int32_t, 0x00a502e8)
#define g_nFirst0 GP4_GLOBAL(uint32_t, 0x00a53ab0)
#define g_nFirst1 GP4_GLOBAL(uint32_t, 0x00a53ab4)
#define g_nFirst2 GP4_GLOBAL(uint32_t, 0x00a53ab8)
#define g_nCount0 GP4_GLOBAL(uint32_t, 0x00a53abc)
#define g_nCount1 GP4_GLOBAL(uint32_t, 0x00a53ac0)
#define g_nCount2 GP4_GLOBAL(uint32_t, 0x00a53ac4)
#define DAT_00a676a4 GP4_GLOBAL(uint32_t, 0x00a676a4)
#define DAT_00a676a8 GP4_GLOBAL(uint32_t, 0x00a676a8)
#define DAT_00a676ac GP4_GLOBAL(uint32_t, 0x00a676ac)
#define g_pTrackModel GP4_GLOBAL(void*, 0x00a512b4)
#define g_pWeatherManager GP4_GLOBAL(void*, 0x00a53348)
#define g_nPasses GP4_GLOBAL(int32_t, 0x0065e42c)
#define DAT_0065e3d0 GP4_GLOBAL(uint8_t, 0x0065e3d0)
#define DAT_0065e3d1 GP4_GLOBAL(uint8_t, 0x0065e3d1)
#define DAT_00a67644 GP4_GLOBAL(uint8_t, 0x00a67644)
#define DAT_00a67645 GP4_GLOBAL(uint8_t, 0x00a67645)
#define g_nBaseStage GP4_GLOBAL(uint32_t, 0x00a67648)
#define g_bNoSecondStage GP4_GLOBAL(uint32_t, 0x009fa994)
#define DAT_009fa9ec GP4_GLOBAL(uint32_t, 0x009fa9ec)

static __forceinline void SetRenderState(Class_005f04b8* engine, int32_t state, int32_t value) {
    gp4::thiscall_<0x0044d290, void>(engine, state, value);          // DeviceQueueRenderState
}

static __forceinline void SetStageState(Class_005f04b8* engine, int32_t stage, int32_t type, int32_t value) {
    gp4::thiscall_<0x0044d310, void>(engine, stage, type, value);    // D3DEngine_SetTextureStageState
}

static void DrawTriangles(Class_005f04b8* engine, int32_t startVertex, int32_t triangles) {
    gp4::thiscall_<0x0044d440, void>(engine);                        // D3DStateCache_Flush
    engine->device_008->DrawPrimitive(4, static_cast<uint32_t>(startVertex), static_cast<uint32_t>(triangles));
}

static void SetStream(Class_005f04b8* engine, IDirect3DVertexBuffer8* vertices) {
    const uint32_t handle = reinterpret_cast<uint32_t>(vertices);
    if (handle != engine->field_1fb0[0] || engine->field_1fc0[0] != kVertexStride) {
        engine->field_1fb0[0] = handle;
        engine->field_1fc0[0] = kVertexStride;
        engine->device_008->SetStreamSource(0, vertices, kVertexStride);
    }
}

static IDirect3DBaseTexture8* FindTexture(Class_005f0504* handles, int32_t record) {
    if (record == kNoTexture) {
        return nullptr;
    }
    return static_cast<const TextureRecord_004b50b0*>(handles->pool_024)[record].Texture38;
}

static void SetTexture(Class_005f04b8* engine, uint32_t stage, IDirect3DBaseTexture8* texture) {
    if (engine->textureFlags_1f9c[stage] < 0 || engine->stageTexture_1f7c[stage] != texture) {
        engine->stageTexture_1f7c[stage] = texture;
        engine->textureFlags_1f9c[stage] = 1;
        engine->texturesDirty_1fa4 = 1;
    }
}

static void SetSecondTexture(Class_005f04b8* engine, Class_005f0504* handles, int32_t record) {
    SetTexture(engine, 1, FindTexture(handles, record));
}

// First buffer, first pass: one draw call per run of equal keys. The key 0x63 switches to the second set-up;
// `cut` receives the number of triangles before it, all that the later passes draw.
static void DrawGroups0(Class_005f04b8* engine, Class_005f0504* handles, int32_t mode, int32_t& cut) {
    int32_t triangles = 0;
    int32_t key = -1;
    int32_t start = 0;
    for (int32_t quad = 0; quad < g_nVertices0 / 6; quad++) {
        const int32_t next = g_pKeys0[quad];
        if (key == next) {
            triangles += 2;
            continue;
        }
        if (triangles != 0) {
            if (DAT_00a67645 != 0 && next == kSplitKey) {
                DAT_00a67644 = 1;
                DAT_00a67645 = 0;
                gp4::cdecl_<0x004bb8b0, void>(engine, mode, 0);
                cut = quad * 2;
            }
            if (key >= 0 && key < kLastGroupKey) {
                SetTexture(engine, g_nBaseStage, FindTexture(handles, g_aBaseTexture0[key]));
            }
            if (g_bNoSecondStage == 0) {
                SetSecondTexture(engine, handles, g_aSecondTexture0[key]);
            }
            DrawTriangles(engine, start, triangles);
            start += triangles * 3;
        }
        key = g_pKeys0[quad];
        triangles = 2;
    }
    if (triangles != 0 && key >= 0 && key <= kLastGroupKey) {
        SetTexture(engine, g_nBaseStage, FindTexture(handles, g_aBaseTexture0[key]));
        if (g_bNoSecondStage == 0) {
            SetSecondTexture(engine, handles, g_aSecondTexture0[key]);
        }
        DrawTriangles(engine, start, triangles);
    }
}

static void DrawGroups1(Class_005f04b8* engine, Class_005f0504* handles) {
    int32_t triangles = 0;
    int32_t key = -1;
    int32_t start = 0;
    for (int32_t quad = 0; quad < g_nVertices1 / 6; quad++) {
        if (key == g_pKeys1[quad]) {
            triangles += 2;
            continue;
        }
        if (triangles != 0) {
            SetTexture(engine, g_nBaseStage, FindTexture(handles, g_aBaseTexture1[key]));
            if (g_bNoSecondStage == 0) {
                SetSecondTexture(engine, handles, g_aSecondTexture1[key]);
            }
            DrawTriangles(engine, start, triangles);
            start += triangles * 3;
        }
        key = g_pKeys1[quad];
        triangles = 2;
    }
    if (triangles != 0 && key >= 0 && key <= kLastGroupKey) {
        SetTexture(engine, g_nBaseStage, FindTexture(handles, g_aBaseTexture1[key]));
        if (g_bNoSecondStage == 0) {
            SetSecondTexture(engine, handles, g_aSecondTexture1[key]);
        }
        DrawTriangles(engine, start, triangles);
    }
}

// As DrawGroups1, but the second texture is set only for the last run, whose key is not range-checked.
static void DrawGroups2(Class_005f04b8* engine, Class_005f0504* handles) {
    int32_t triangles = 0;
    int32_t key = -1;
    int32_t start = 0;
    for (int32_t quad = 0; quad < g_nVertices2 / 6; quad++) {
        if (key == g_pKeys2[quad]) {
            triangles += 2;
            continue;
        }
        if (triangles != 0) {
            SetTexture(engine, g_nBaseStage, FindTexture(handles, g_aBaseTexture1[key]));
            DrawTriangles(engine, start, triangles);
            start += triangles * 3;
        }
        key = g_pKeys2[quad];
        triangles = 2;
    }
    if (triangles != 0) {
        SetTexture(engine, g_nBaseStage, FindTexture(handles, g_aBaseTexture1[key]));
        if (g_bNoSecondStage == 0) {
            SetSecondTexture(engine, handles, g_aSecondTexture1[key]);
        }
        DrawTriangles(engine, start, triangles);
    }
}

static void DrawNodeUnlessFlagged(int32_t node) {
    if (gp4::thiscall_<0x00457790, uint8_t>(g_pTrackModel, node) == 0) {
        void* model = g_pTrackModel;
        (*static_cast<const DrawNode_004b50b0* const*>(model))[4](model, nullptr, node, 0, 0);
    }
}

static __declspec(noinline) void DrawTrackSurface(Class_005f04b8* engine, Class_005f0504*& handles, int32_t mode) {
    handles = engine->handles_004;
    if (mode == 3) {
        void* shader = gp4::cdecl_<0x0045ee70, void*>(7);            // GetShader
        gp4::thiscall_<0x00464140, void>(shader, GP4_GLOBAL(int32_t, 0x0065e460), GP4_GLOBAL(int32_t, 0x00a66d40));
        gp4::thiscall_<0x004c86d0, void>(g_pWeatherManager, 1);      // CWeatherManager_ApplySunLight
        SetRenderState(engine, 0x1c, 1);   // D3DRS_FOGENABLE
        SetRenderState(engine, 0x1d, 1);   // D3DRS_SPECULARENABLE
        SetRenderState(engine, 7, 1);      // D3DRS_ZENABLE
        SetRenderState(engine, 0xe, 1);    // D3DRS_ZWRITEENABLE
        for (uint32_t i = 0; i < g_nCount0; i++) {
            DrawNodeUnlessFlagged(g_aNodes[g_nFirst0 + i]);
        }
        for (uint32_t i = 0; i < g_nCount1; i++) {
            DrawNodeUnlessFlagged(g_aNodes[g_nFirst1 + i]);
        }
        for (uint32_t i = 0; i < g_nCount2; i++) {
            DrawNodeUnlessFlagged(g_aNodes[g_nFirst2 + i]);
        }
    } else {
        // Each count is replaced by its override when they differ, so the override always wins.
        if (g_pVertices0 != nullptr) {
            gp4::cdecl_<0x004b5ba0, void>(DAT_00a676a4, g_nFirst0, g_nCount0);
        }
        if (g_pVertices1 != nullptr) {
            gp4::cdecl_<0x004b76b0, void>(DAT_00a676a8, g_nFirst1, g_nCount1);
        }
        if (DAT_00a676ac != 0 && g_pVertices2 != nullptr) {
            gp4::cdecl_<0x004b8e90, void>(DAT_00a676ac, g_nFirst2, g_nCount2);
        }

        const int32_t passes = mode == 1 ? 1 : g_nPasses;
        int32_t cut = 0;
        for (int32_t pass = 0; pass < passes; pass++) {
            if (mode == 1) {
                DAT_00a67645 = 0;
                DAT_00a67644 = 1;
            } else {
                DAT_00a67645 = DAT_0065e3d0;
                DAT_00a67644 = DAT_00a67645 == 0 || DAT_0065e3d1 == 0;
            }
            gp4::cdecl_<0x004bb8b0, void>(engine, mode, pass);

            SetStream(engine, g_pVertices0);
            SetRenderState(engine, 0x2f, 0);   // D3DRS_ZBIAS
            if (pass == 0) {
                DrawGroups0(engine, handles, mode, cut);
            } else if (cut != 0) {
                DrawTriangles(engine, 0, cut);
            } else if (g_nVertices0 != 0) {
                DrawTriangles(engine, 0, g_nVertices0 / 3);
            }

            SetStream(engine, g_pVertices1);
            SetRenderState(engine, 0x2f, 2);
            if (pass == 0) {
                DrawGroups1(engine, handles);
            } else if (g_nVertices1 != 0) {
                DrawTriangles(engine, 0, g_nVertices1 / 3);
            }

            SetStream(engine, g_pVertices2);
            if (pass == 0) {
                DrawGroups2(engine, handles);
            } else if (g_nVertices2 != 0) {
                DrawTriangles(engine, 0, g_nVertices2 / 3);
            }
        }

        SetRenderState(engine, 0x8e, 0);       // D3DRS_NORMALIZENORMALS
        SetStageState(engine, 0, 0x18, 0);     // D3DTSS_TEXTURETRANSFORMFLAGS
        SetStageState(engine, 1, 0x18, 0);
        SetRenderState(engine, 0x8f, 0);
        SetRenderState(engine, 0x2f, 0);
        SetStageState(engine, 0, 0xd, 1);      // D3DTSS_ADDRESSU, wrap
        SetStageState(engine, 0, 0xe, 1);      // D3DTSS_ADDRESSV
        SetStageState(engine, 1, 0xd, 1);
        SetStageState(engine, 1, 0xe, 1);
        SetRenderState(engine, 0xe, 1);
    }

    if (DAT_00a67645 != 0) {
        if (DAT_009fa9ec != 0) {
            SetStageState(engine, 0, 0x13, GP4_GLOBAL(int32_t, 0x00a67640));   // D3DTSS_MIPMAPLODBIAS
        }
        SetStageState(engine, 0, 0x12, GP4_GLOBAL(int32_t, 0x00a66d08));       // D3DTSS_MIPFILTER
        SetStageState(engine, 1, 0x12, GP4_GLOBAL(int32_t, 0x00a66dbc));
        SetStageState(engine, 0, 0x14, 0);                                     // D3DTSS_MAXMIPLEVEL
    } else {
        if (engine->device_008->LightEnable(1, 0) >= 0) {
            engine->lightEnabled_534[1] = 0;
        }
        if (engine->device_008->LightEnable(0, 1) >= 0) {
            engine->lightEnabled_534[0] = 1;
        }
    }
}

// Draws the visible track. Mode 3 draws the scene nodes themselves through the track model; the other modes
// refill the three vertex buffers and draw them in runs of equal texture group, in one pass (mode 1) or several.
// As in the original, the engine's argument slot is reused for its handle manager.
// FUNCTION: GP4 0x004b50b0
void __cdecl FUN_004b50b0(Class_005f04b8* engine, int32_t mode) {
    DrawTrackSurface(engine, reinterpret_cast<Class_005f0504*&>(engine), mode);
}
GP4_IMPL(0x004b50b0, FUN_004b50b0,
         "cdecl(ptr[0x2ba0]:{4:ptr[0xbb0]:{0x24:ptr[0x6c0]:{0x8*22/0x4c:u8, 0x38*22/0x4c:u32{=0,1,2,0x1234}}}, 8:ptr[16]:com=IDirect3DDevice8, "
         "0x34*256/4:u32{=0,1,2}, 0x434*256/1:u8{0,0x80}, 0x534*8/4:u32{=0,1}, 0x574*256/1:u8{=0xff,0xff,0xff,0,1,2}, 0x674*256/8:u32{=0,1,2}, 0x678*256/8:u8[0..255], 0xe74:u8[0..6], "
         "0xe78*256/4:u32{=0,1,2}, 0x1278*256/1:u8{0,0x80}, 0x1378*256/4:u32{=0xffffffff,0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1,2}, 0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f78:u8[0..6], "
         "0x1f7c*8/4:u32{=0,1,2,0x1234}, 0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8{=0,1}, 0x1fa8:u32{=0x00a66d78,0}, 0x1fac:u8{=0,1,0x80}, 0x1fb0:u32{=0,0x1000}, 0x1fc0:u32{=0,0x28}, 0x2420*16/4:f32}, i32{=0,1,2,2,3}) -> void; "
         "gfields={0x0065e3d0:u8{=0,1,1}, 0x0065e3d1:u8{=0,1}, 0x0065e42c:i32[0..3], "
         "0x0065e430*26/4:i32{=-1,0,1,2,3}, 0x0065e498*26/4:i32{=-1,0,1,2,3}, 0x0065e500*26/4:i32{=-1,0,1,2,3}, 0x0065e568*26/4:i32{=-1,0,1,2,3}, 0x0065e68c:i32{=-1,0,1,2,3}, "
         "0x009fa994:u32{=0,0,1}, 0x009fa9ec:u32{=0,1}, 0x009fa968:i32{=0,1}, 0x009fa96c:u32{=0,1}, 0x009fb414:ptr[0x78]:bytes, "
         "0x00a502e8*16/4:i32{=0,1,2,3}, "
         "0x00a512b4:ptr[0x210]:{0:ptr[0x14]:{0x10:u32{=0x005a8350}}, 0x1b0:i32{=4}, 0x1b4:ptr[0xd8]:{8*4/0x34:ptr[0x20]:{0:ptr[0x100]:bytes, 0x10:ptr[0x80]:{0xc*6/0x10:f32{=-1e30,-1.0,0.5,1e30}}},0xc*4/0x34:i32[0..5]}, 0x1fc:i32[0..3]}, "
         "0x00a53348:ptr[0x100]:{*bytes, 4:ptr[0x2200]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8}, 0x18:f32, 0x1c:f32, 0x20:f32, 0x54:f32, 0x58:f32, 0x5c:f32}, "
         "0x00a53ab0:u32[0..3], 0x00a53ab4:u32[0..3], 0x00a53ab8:u32[0..3], 0x00a53abc:u32[0..3], 0x00a53ac0:u32[0..3], 0x00a53ac4:u32[0..3], "
         "0x0065e3d4:i32[0..3], 0x00a4df50:i32[0..3], 0x00a5110c*4/4:u32[0..21], 0x00a6763c:i32[0..21], 0x00a66d40:i32[-1..21], 0x00a6e21c:u8{=0x80,0}, 0x00a66dc0:u8{=0,1,2,4,7}, "
         "0x00a53a70:f32, 0x00a53294*3/4:f32, 0x00a66ae8*132/4:f32, 0x00a66cf8*3/4:f32, 0x00a51fd8*22/4:ptr[0x374]:{0x364*3/4:f32}, "
         "0x00a66978:u32{=0,6,12,18,24,48}, 0x00a66d0c:u32{=0,6,12,18,24,48}, 0x00a67638:u32{=0,6,12,18,24,48}, "
         "0x00a66d08:i32[0..4], 0x00a66dbc:i32[0..4], 0x00a67640:i32[0..4], 0x00a67644:u8{=0,1}, 0x00a67645:u8{=0,1}, 0x00a67648:u32[0..1], "
         "0x00a67660:nptr[16]:com=IDirect3DVertexBuffer8, 0x00a67664:nptr[16]:com=IDirect3DVertexBuffer8, 0x00a67668:nptr[16]:com=IDirect3DVertexBuffer8, "
         "0x00a6767c:ptr[0x40]:{0*16/4:i32{=0,0,1,2,0x18,0x19,0x63,0x63,0xffffffff}}, 0x00a67688:ptr[0x40]:{0*16/4:i32{=0,0,1,2,0x19,0x1a,0xffffffff}}, 0x00a67694:ptr[0x40]:{0*16/4:i32{=0,0,1,2,0x19,0xffffffff}}, "
         "0x0065e5d0:i32{=-1,0,1,2,3}, "
         // The three refill routines run on their cached path: every group is marked as built, so they copy the
         // cached keys, set the vertex counts and re-upload the groups whose start moved.
         "0x00a676a4:u32[0..3], 0x00a676a8:u32[0..3], 0x00a676ac:u32[0..3], 0x0065e428:i32{=4}, 0x0065e3d8:f32{=0.0,0.02,0.5}, 0x00868582:u8{=0,1,0x80}, "
         "0x00a6764c:i32{=1024}, 0x007c2e6c:u8{=0,1}, 0x00a676c0*4/1:u8{=1}, 0x00a67778*4/1:u8{=1}, 0x0065e698*4/4:i32{=-1,0,24,48}, "
         "0x00a67698:ptr[0x40]:{0*4/4:i32[0..4]}, 0x00a67684:ptr[0x40]:{0*16/4:i32{=0,0,1,2,0x18,0x19,0x63,0x63,0xffffffff}}, 0x00a67680:ptr[0x40]:bytes, 0x00a67670:ptr[0x1000]:bytes, 0x00a6766c:ptr[0x1000]:bytes, "
         "0x00a6782c*4/1:u8{=1}, 0x0065e968*4/4:i32{=-1,0,6,12,24}, 0x00a6769c:ptr[0x40]:{0*4/4:i32[0..4]}, 0x00a6768c:ptr[0x40]:{0*16/4:i32{=0,0,1,2,0x19,0x1a,0xffffffff}}, 0x00a67674:ptr[0x1000]:bytes, "
         "0x00a6784c*4/1:u8{=1}, 0x0065e9e0*4/4:i32{=-1,0,6,12,24}, 0x00a676a0:ptr[0x40]:{0*4/4:i32[0..4]}, 0x00a67690:ptr[0x40]:{0*16/4:i32{=0,0,1,2,0x19,0xffffffff}}, 0x00a676b8:ptr[0x40]:u8{=0,1,2,3}, 0x00a67678:ptr[0x1000]:bytes}")

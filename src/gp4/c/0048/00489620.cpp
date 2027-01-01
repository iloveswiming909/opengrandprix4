#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/Class_005f04b8.h>

#pragma pack(push, 1)
struct Matrix_00489620 {
    uint32_t m[16];
};
struct Mesh_00489620 {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Draw10(int32_t object, int32_t a, int32_t b);
};
struct MeshTable_00489620 {          // the meshes of one part, one per level of detail
    uint32_t Unknown00;
    Mesh_00489620* Levels04[5];
};
struct ScenePart_00489620 {          // 0x2a0 bytes, the first one at +0x164 of the car model
    uint32_t Index000;
    int32_t  Parent004;              // car model +0x168
    int32_t  FirstChild008;
    int32_t  NextSibling00c;
    uint8_t  Attached010;            // +0x174
    uint8_t  Unknown011[3];
    MeshTable_00489620* Meshes014;   // +0x178
    int32_t  AttachPart018;          // +0x17c
    int32_t  AttachObject01c;        // +0x180
    uint32_t Offset020[3];           // +0x184, floats passed on as bits
    uint8_t  UseLink02c;             // +0x190
    uint8_t  Unknown02d[0x143];
    uint8_t  Shown170;               // +0x2d4
    uint8_t  Hidden171;              // +0x2d5
    uint8_t  Unknown172[0x5e];
    Matrix_00489620 Placement1d0;    // +0x334
    Matrix_00489620 World210;        // +0x374
    uint8_t  Unknown250[0x40];
    uint32_t Speed290;               // +0x3f4
    uint8_t  Unknown294[0x0c];
};
struct CarModel_00489620 {
    uint8_t  Unknown0000[0xd0];
    int32_t  ReflectionTexture00d0;
    uint8_t  Unknown00d4[0x90];
    ScenePart_00489620 Parts0164[25];
    uint8_t  Unknown4304[0x64];
    Matrix_00489620 Placements4368[25];
    uint8_t  Unknown49a8[0x5f];
    uint8_t  MatricesDirty4a07;
    uint8_t  Unknown4a08[0x154];
    uint32_t Reflective4b5c;
};
#pragma pack(pop)
static_assert(sizeof(ScenePart_00489620) == 0x2a0, "part stride");
static_assert(offsetof(CarModel_00489620, Parts0164) == 0x164, "parts");
static_assert(offsetof(CarModel_00489620, Placements4368) == 0x4368, "placements");
static_assert(offsetof(CarModel_00489620, MatricesDirty4a07) == 0x4a07, "dirty flag");
static_assert(offsetof(CarModel_00489620, Reflective4b5c) == 0x4b5c, "tail");

#define DAT_00644278 GP4_GLOBAL(int32_t, 0x00644278)        // pit shadow texture
#define DAT_006448c0 GP4_ARRAY(const int32_t, 0x006448c0)   // parent, next sibling, first child of each part
#define DAT_00644ba8 GP4_GLOBAL(int32_t, 0x00644ba8)        // part whose light is set, 25: the scene's own
#define DAT_00a4c998 GP4_GLOBAL(D3DLIGHT8, 0x00a4c998)
#define DAT_00a4c99c GP4_GLOBAL(uint32_t, 0x00a4c99c)       // DAT_00a4c998.Diffuse
#define DAT_00a4c9a0 GP4_GLOBAL(uint32_t, 0x00a4c9a0)
#define DAT_00a4c9a4 GP4_GLOBAL(uint32_t, 0x00a4c9a4)
#define DAT_00a4c9d8 GP4_GLOBAL(uint32_t, 0x00a4c9d8)       // DAT_00a4c998.Direction
#define DAT_00a4c9dc GP4_GLOBAL(uint32_t, 0x00a4c9dc)
#define DAT_00a4c9e0 GP4_GLOBAL(uint32_t, 0x00a4c9e0)
#define DAT_00a4ca00 GP4_GLOBAL(uint32_t, 0x00a4ca00)       // the scene's light, saved by 0x00488c60
#define DAT_00a4ca04 GP4_GLOBAL(uint32_t, 0x00a4ca04)
#define DAT_00a4ca08 GP4_GLOBAL(uint32_t, 0x00a4ca08)
#define DAT_00a4caec GP4_GLOBAL(uint32_t, 0x00a4caec)
#define DAT_00a4caf0 GP4_GLOBAL(uint32_t, 0x00a4caf0)
#define DAT_00a4d4c4 GP4_GLOBAL(uint32_t, 0x00a4d4c4)
#define DAT_00a4d518 GP4_GLOBAL(int32_t, 0x00a4d518)
#define g_pD3DEngine GP4_GLOBAL(Class_005f04b8*, 0x00a4dc28)
#define DAT_00a6634c GP4_GLOBAL(uint32_t, 0x00a6634c)       // wheels turn while it is set

const int32_t kPartCount = 25;      // also "no part" in the links

static __forceinline void Reparent(CarModel_00489620* self, int32_t part, int32_t parent) {
    gp4::thiscall_<0x00487650, void>(self, part, parent);       // SceneNode_Reparent
}

static __forceinline void SetPlacement(CarModel_00489620* self, ScenePart_00489620* part,
                                       const Matrix_00489620& placement, uint8_t useLink) {
    part->Placement1d0 = placement;
    self->MatricesDirty4a07 = 1;
    part->UseLink02c = useLink;
}

// Puts the scene's own light and ambient colour back after a part changed them.
static __forceinline void RestoreSceneLight() {
    DAT_00a4c99c = DAT_00a4d4c4;
    DAT_00a4c9a0 = DAT_00a4caf0;
    DAT_00a4c9a4 = DAT_00a4caec;
    DAT_00a4c9d8 = DAT_00a4ca00;
    DAT_00a4c9dc = DAT_00a4ca04;
    DAT_00a4c9e0 = DAT_00a4ca08;
    gp4::thiscall_<0x0044d290, int32_t>(g_pD3DEngine, 0x8b, DAT_00a4d518);      // DeviceQueueRenderState
    Class_005f04b8* engine = g_pD3DEngine;
    if (engine->device_008->SetLight(0, &DAT_00a4c998) >= 0) {
        engine->lightCached_20d8 = 1;
        engine->light0_20e0 = DAT_00a4c998;
    }
    DAT_00644ba8 = kPartCount;
}

// Draws one part of the car model on its own at `placement`, then gives the model its state back. Parts 8 and 12
// stand for a group of parts, all drawn with the mesh of the first one. With `onlyAttached` the detached parts are
// left out; with `reflective` the pit shadow texture is used as the reflection.
// FUNCTION: GP4 0x00489620
void __fastcall FUN_00489620(CarModel_00489620* self, void* /*edx*/, int32_t part, Matrix_00489620 placement,
                             uint8_t onlyAttached, uint8_t reflective) {
    gp4::cdecl_<0x00488c60, void>(0, part);                     // RenderState_SelectDiffuseSource
    ScenePart_00489620* first = &self->Parts0164[part];
    MeshTable_00489620* meshes = first->Meshes014;
    Matrix_00489620 offset;
    const Matrix_00489620* before = 0;
    if (first->AttachObject01c != -1) {
        gp4::stdcall_<0x0055cd4b, int>(&offset, first->Offset020[0], first->Offset020[1], first->Offset020[2]);
        before = &offset;                                       // D3DXMatrixTranslation
    }

    const int32_t savedTexture = self->ReflectionTexture00d0;
    const uint32_t savedReflective = self->Reflective4b5c;
    self->ReflectionTexture00d0 = -1;
    if (reflective != 0) {
        self->Reflective4b5c = 1;
        self->ReflectionTexture00d0 = DAT_00644278;
    }

    int32_t parts[6];
    uint32_t count = 1;
    parts[0] = part;
    if (part == 8) {
        parts[1] = 9;
        parts[2] = 11;
        parts[3] = 10;
        count = 4;
    } else if (part == 12) {
        parts[1] = 13;
        parts[2] = 14;
        parts[3] = 15;
        parts[4] = 16;
        count = 5;
    }
    if (onlyAttached != 0) {
        for (uint32_t i = 0; i < count; ++i) {
            if (self->Parts0164[parts[i]].Attached010 == 0)
                parts[i] = kPartCount;
        }
    }

    for (uint32_t i = 0; i < count; ++i) {
        const int32_t index = parts[i];
        if (index == kPartCount)
            continue;
        ScenePart_00489620* node = &self->Parts0164[index];
        const uint8_t attached = node->Attached010;
        const uint32_t savedTurning = DAT_00a6634c;
        const uint8_t savedHidden = node->Hidden171;
        const Matrix_00489620 savedPlacement = node->Placement1d0;
        const uint8_t savedShown = node->Shown170;
        const uint32_t savedSpeed = node->Speed290;
        node->Speed290 = 0;
        DAT_00a6634c = 0;
        node->Shown170 = 1;
        node->Hidden171 = 0;
        Reparent(self, index, kPartCount);
        node->Attached010 = 0;
        SetPlacement(self, node, placement, 0);

        const int32_t object = node->AttachObject01c;
        gp4::thiscall_<0x00487860, void>(self, meshes, 0, 0x3f800000, index, 0, before, 0);
        meshes->Levels04[0]->Draw10(object, 0, 0);

        if (attached != 0) {
            Reparent(self, index, DAT_006448c0[index * 3]);
            node->Attached010 = 1;
            SetPlacement(self, node, self->Placements4368[index], 1);
        }
        SetPlacement(self, node, savedPlacement, 0);
        node->Shown170 = savedShown;
        node->Hidden171 = savedHidden;
        if (DAT_00644ba8 != kPartCount)
            RestoreSceneLight();
        DAT_00a6634c = savedTurning;
        node->Speed290 = savedSpeed;
    }

    self->ReflectionTexture00d0 = savedTexture;
    self->Reflective4b5c = savedReflective;
}

// Input: the links are the constructor's (0x00485c50): part 0 is the root and the others are its children in order,
// in the object and in the table at 0x006448c0. The two mesh tables at 0x00ab4000 / 0x00ab4100 and the shaders at
// 0x00ab4400.. sit in unused game data, as for 0x00487860. Part 1 (the cockpit, it needs the camera) is not drawn.
#define SPEC_ENGINE "ptr[0x2ba0]:{8:ptr[16]:com=IDirect3DDevice8,0x34*256/4:i32{=0,1,2},0x434*256/1:u8," \
    "0x574*256/1:u8{0xff,0xff,0,1,2},0xe74:u8,0x20d8:u8{=0,1},0x20e0*26/4:f32[-2..2],0x2420*16/4:f32[-2..2]}"
#define SPEC_MESH "ptr[0x2a0]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}},0x1b0:i32{=2,3},0x1b4:ptr[0xa0]:{" \
    "0x8*3/0x34:ptr[0x20]:{0:ptr[0x40]:bytes,4:ptr[0x200]:bytes,8:ptr[0x260]:{0x8c*4/0x94:ptr[0x48]:f32,0x90*4/0x94:u8{=0,1}}," \
    "0x14:ptr[0x80]:{*bytes,0*3/0x24:u32{=0x00ab4400,0x00ab4500,0}},0x18:ptr[0x230]:bytes},0xc*3/0x34:i32[0..2]}," \
    "0x1bc:ptr[0x100]:bytes,0x1c0:ptr[0x130]:bytes,0x1c4:ptr[0x40]:{0*6/4:i32{=-1}},0x1ec:u32[0..3]," \
    "0x1f0:ptr[0x600]:{0x14c*3/0x1cc:u32{=0}},0x1f8:u8{=0,1},0x1fc:i32[0..1],0x20c:ptr[0x40]:bytes}"

GP4_IMPL(0x00489620, FUN_00489620,
    "thiscall(ptr[0x4b60]:{0*4096/4:f32[-2..2],0x4000*728/4:f32[-2..2],0x18:" SPEC_ENGINE ","
    "0x94:u32,0x9c:u32,0xa0:u32,0xa8:i32{=-1,5,6},0xac:i32{=-1,7,8},0xb0:i32{=-1,9,10},0xb4*3/4:i32{=-1,11,12,13},0xc0*3/4:i32{=-1,14,15,16},"
    "0xcc:i32{=-1,17,18},0xd0:i32{=-1,19,20},0xe4*25/1:u8{=0,1,2},"
    "0x168*25/0x2a0:i32{=0},0x168:i32{=25},0x16c*25/0x2a0:i32{=25},0x16c:i32{=1},0x170*25/0x2a0:i32{=25},"
    "0x410:i32{=2},0x6b0:i32{=3},0x950:i32{=4},0xbf0:i32{=5},0xe90:i32{=6},0x1130:i32{=7},0x13d0:i32{=8},0x1670:i32{=9},"
    "0x1910:i32{=10},0x1bb0:i32{=11},0x1e50:i32{=12},0x20f0:i32{=13},0x2390:i32{=14},0x2630:i32{=15},0x28d0:i32{=16},0x2b70:i32{=17},"
    "0x2e10:i32{=18},0x30b0:i32{=19},0x3350:i32{=20},0x35f0:i32{=21},0x3890:i32{=22},0x3b30:i32{=23},0x3dd0:i32{=24},"
    "0x174*25/0x2a0:u8{=0,1},0x190*25/0x2a0:u8{=0,1},0x2d4*25/0x2a0:u8{=0,1},0x2d5*25/0x2a0:u8{=0,1},"
    "0x178*25/0x2a0:u32{=0x00ab4000,0x00ab4100},0x17c*25/0x2a0:i32{=0,2,3,5,0x12,0x14,0x19},0x180*25/0x2a0:i32{=-1,0,1},"
    "0x49a8:i32{=-1,0,1},0x49ac*8/4:i32{=-1,0,1},0x49cc*3/1:u8{=0,1,1},0x49d0:u8{=0,1,1},"
    "0x4a07:u8{=0,1},0x4a30:ptr[0x40]:{0:u32,4:u32,8:i32{=-1,3,4},0x24*3/4:f32,0x30:u32{=0,0x404040,0x7f},0x34:u32{=0,0x00ff8040,0x123456}},"
    "0x4a34:u8{=0xff,0},0x4a4c:u8{=0,1},0x4b5c:u32{=0,1}},"
    " i32{=0,2,3,8,8,8,12,12,12,0x12,0x14,0x16,0x18}, f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4],"
    " f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], f32[-4..4], u32{=0,1,0x100}, u32{=0,1,0x101}) -> void; gfields={"
    "0x00ab4000*0x80/4:i32{=-1,0,1,2,7},0x00ab4004*3/4:" SPEC_MESH ",0x00ab4104*3/4:" SPEC_MESH ","
    "0x00ab40bc*5/1:u8{=0,1,3,4,5},0x00ab41bc*5/1:u8{=0,1,3,4,5},0x00ab4400*0xc0/4:u32,"
    "0x009fb440:u32{=0x00ab4400},0x009fb42c:u32{=0x00ab4500},0x009fb430:u32{=0x00ab4600},"
    "0x006448c0*25/12:i32{=0},0x006448c0:i32{=25},0x00644278:i32{=-1,19,20},"
    "0x00a4d684:u32{=0x00ab4000,0x00ab4100,0},0x00a4d5e8:u8{=0,1},0x00a6634c:u32{=0,1},0x00a4cadb:u8,"
    "0x00644ba8:i32{=3,0x19,0x19},0x00a4d518:u32{=0,1,2},0x00a4d4c4:u32,0x00a4caec*2/4:u32,0x00a4ca00*3/4:u32,0x00a4c998*26/4:f32[-2..2],"
    "0x0064427c:i32{=-1,0,1},0x00a502cc:f32[-2..2],0x00a53294:f32[-2..2],0x00a5329c:f32[-2..2],0x00a4dc28:" SPEC_ENGINE "}")

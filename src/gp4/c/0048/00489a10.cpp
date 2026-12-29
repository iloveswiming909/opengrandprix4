#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/CGP4AdvancedCarShader.h>

#pragma pack(push, 1)
struct Matrix_00489a10 {
    uint32_t m[16];
};
struct ScenePart_00489a10 {          // 0x2a0 bytes, the first one at +0x164 of the car model
    uint32_t Index000;
    int32_t  Parent004;              // car model +0x168
    int32_t  FirstChild008;
    int32_t  NextSibling00c;
    uint8_t  Attached010;            // +0x174
    uint8_t  Unknown011[3];
    void*    Meshes014;              // +0x178
    int32_t  AttachPart018;          // +0x17c
    uint8_t  Unknown01c[0x10];
    uint8_t  UseLink02c;             // +0x190
    uint8_t  Unknown02d[0x143];
    uint8_t  Shown170;               // +0x2d4
    uint8_t  Hidden171;              // +0x2d5
    uint8_t  Unknown172[0x5e];
    Matrix_00489a10 Placement1d0;    // +0x334
    Matrix_00489a10 World210;        // +0x374
    uint8_t  Unknown250[0x44];
    uint32_t Spin294;                // +0x3f8
    uint32_t Camber298;              // +0x3fc
    uint32_t Steering29c;            // +0x400
};
struct CarModel_00489a10 {
    uint8_t  Unknown0000[0xe4];
    uint8_t  PartLevel00e4[25];
    uint8_t  Unknown00fd[3];
    float    PartBlend0100[25];
    ScenePart_00489a10 Parts0164[25];
    uint8_t  Unknown4304[0x64];
    Matrix_00489a10 Placements4368[25];
    uint8_t  Unknown49a8[0x5c];
    uint8_t  Drawn4a04;
    uint8_t  Unknown4a05[2];
    uint8_t  MatricesDirty4a07;
};
struct Camera_00489a10 {
    float    FrustumPlanes000[5][4];
    uint8_t  Unknown050[0x40];
    float    LevelScale090;
    uint8_t  Unknown094[0x18];
    float    PositionX0ac;
    float    PositionY0b0;
    float    PositionZ0b4;
};
#pragma pack(pop)
static_assert(sizeof(ScenePart_00489a10) == 0x2a0, "part stride");
static_assert(offsetof(CarModel_00489a10, Parts0164) == 0x164, "parts");
static_assert(offsetof(CarModel_00489a10, Placements4368) == 0x4368, "placements");
static_assert(offsetof(CarModel_00489a10, MatricesDirty4a07) == 0x4a07, "tail");
static_assert(offsetof(Camera_00489a10, PositionX0ac) == 0xac, "camera");

#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)          // 1.0
#define DAT_005f04dc GP4_GLOBAL(float, 0x005f04dc)
#define DAT_005f0954 GP4_GLOBAL(float, 0x005f0954)
#define DAT_00643fc8 GP4_ARRAY(const uint32_t, 0x00643fc8)  // part shown by each bit of the mask
#define DAT_00644294 GP4_ARRAY(const uint32_t, 0x00644294)  // number of detail levels per model kind
#define DAT_00644374 GP4_ARRAY(const uint8_t, 0x00644374)   // first level without separate parts
#define DAT_006444d0 GP4_ARRAY(const uint32_t, 0x006444d0)  // model kind of each part
#define DAT_006448c0 GP4_ARRAY(const uint32_t, 0x006448c0)  // parent, next sibling, first child of each part
#define DAT_00644bb0 GP4_GLOBAL(float, 0x00644bb0)
#define DAT_00a4c978 GP4_ARRAY(uint8_t, 0x00a4c978)         // set for the parts in the mask
#define DAT_00a4ca92 GP4_ARRAY(uint8_t, 0x00a4ca92)         // saved flags, 3 bytes per part, seen from the last
#define DAT_00a4cadc GP4_ARRAY(uint32_t, 0x00a4cadc)        // saved wheels: part, placement and three angles
#define DAT_00a4caf8 GP4_ARRAY(Matrix_00489a10, 0x00a4caf8)
#define DAT_00a4d288 GP4_ARRAY(uint32_t, 0x00a4d288)
#define DAT_00a4d3c4 GP4_GLOBAL(uint8_t, 0x00a4d3c4)        // initialised bits of the two static matrix objects
#define DAT_00a4d44c GP4_ARRAY(uint32_t, 0x00a4d44c)
#define DAT_00a4d4c8 GP4_ARRAY(float, 0x00a4d4c8)
#define DAT_00a4d508 GP4_ARRAY(uint32_t, 0x00a4d508)
#define DAT_00a4d5e8 GP4_GLOBAL(uint8_t, 0x00a4d5e8)        // set when the advanced car shader is in use
#define DAT_00a4d5ec GP4_ARRAY(const float, 0x00a4d5ec)     // level limits, five per kind from the second on

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::narrow_f32;

const int kPartCount = 25;      // also "no part" in the links

static __forceinline void SetPlacement(CarModel_00489a10* self, int part, const Matrix_00489a10& placement,
                                       uint8_t useLink) {
    self->Parts0164[part].Placement1d0 = placement;
    self->MatricesDirty4a07 = 1;
    self->Parts0164[part].UseLink02c = useLink;
}

// Level of detail of a part for the nearness `value`: with a single level the value becomes the blend.
static __forceinline void SelectLevel(CarModel_00489a10* self, uint32_t part, uint32_t kind, float value) {
    if (DAT_00644294[kind] <= 1) {
        self->PartLevel00e4[part] = 0;
        self->PartBlend0100[part] = value;
        return;
    }
    int level = DAT_00644294[kind] - 1;
    const float* limit = &DAT_00a4d5ec[level + kind * 5];
    while (level != 0 && !(gp4::x87::fcom(ext_f32(value), ext_f32(*limit)) & 0x100)) {
        --level;
        --limit;
    }
    self->PartLevel00e4[part] = static_cast<uint8_t>(level);
    self->PartBlend0100[part] = 1.0f;
}

// Remembers the placement and the angles of a wheel and clears the angles.
static __forceinline void SaveWheel(CarModel_00489a10* self, uint8_t slot, uint32_t part) {
    DAT_00a4cadc[slot] = part;
    ScenePart_00489a10* wheel = &self->Parts0164[part];
    DAT_00a4d44c[slot] = wheel->Spin294;
    DAT_00a4d288[slot] = wheel->Camber298;
    DAT_00a4d508[slot] = wheel->Steering29c;
    DAT_00a4caf8[slot] = wheel->Placement1d0;
    wheel->Camber298 = 0;
    wheel->Steering29c = 0;
    wheel->Spin294 = 0;
}

// Draws loose parts of the car model at `placement`: only the parts in `partMask` are shown, with a level of detail
// from the distance to the camera, and the model gets its own state back afterwards. Nothing is drawn when the
// sphere of radius 3 around the placement is outside the camera's frustum.
// Caller liveness counts ecx as read after the call: it is what the frustum test leaves, or the last loop counter (0).
// FUNCTION: GP4 0x00489a10
void __cdecl FUN_00489a10(gp4::Regs* r) {
    CarModel_00489a10* self = reinterpret_cast<CarModel_00489a10*>(r->ecx);
    const Camera_00489a10* camera = GP4_REGS_ARG(0, const Camera_00489a10*);
    const uint32_t partMask = GP4_REGS_ARG(1, uint32_t);
    const Matrix_00489a10* placement = GP4_REGS_ARG(2, const Matrix_00489a10*);
    const int32_t owner = GP4_REGS_ARG(3, int32_t);
    float position[3];
    *reinterpret_cast<uint32_t*>(&position[0]) = placement->m[12];
    *reinterpret_cast<uint32_t*>(&position[1]) = placement->m[13];
    *reinterpret_cast<uint32_t*>(&position[2]) = placement->m[14];
    const float radius = 3.0f;
    const uint32_t sphere[6] = {(uint32_t)(uintptr_t)camera, (uint32_t)(uintptr_t)&radius,
                                (uint32_t)(uintptr_t)position, 0, 0, 0};
    gp4::Regs test = *r;
    gp4::call_regs_cdecl(0x00446620, test, sphere);                                 // ViewFrustum_TestSphereOrBox
    r->ecx = test.ecx;
    if (test.eax == 0)
        return;

    // Attach every part, hide them all and remember how they were.
    uint8_t* saved = DAT_00a4ca92;
    for (int i = 0; i < kPartCount; ++i, saved += 3) {
        ScenePart_00489a10* part = &self->Parts0164[i];
        saved[-1] = part->Shown170;
        saved[0] = part->Attached010;
        saved[-2] = part->Hidden171;
        if (part->Attached010 == 0) {
            gp4::thiscall_<0x00487650, void>(self, i, DAT_006448c0[i * 3]);         // SceneNode_Reparent
            part->Attached010 = 1;
            SetPlacement(self, i, self->Placements4368[i], 1);
        }
        part->Shown170 = 1;
        part->Hidden171 = 1;
    }
    self->Parts0164[0].Shown170 = 0;

    const uint8_t savedLevel = self->PartLevel00e4[0];
    const uint32_t savedBlend = *reinterpret_cast<uint32_t*>(&self->PartBlend0100[0]);
    const Ext dz = ext_f32(camera->PositionZ0b4) - ext_f32(position[2]);
    const Ext dy = ext_f32(camera->PositionY0b0) - ext_f32(position[1]);
    const Ext dx = ext_f32(camera->PositionX0ac) - ext_f32(position[0]);
    Ext distance = gp4::x87::fsqrt(dx * dx + dy * dy + dz * dz) * ext_f32(camera->LevelScale090) *
                   ext_f32(DAT_005f0954);
    distance = (ext_f32(DAT_005f0428) / ext_f32(DAT_00644bb0)) * distance;
    if ((gp4::x87::fcom(ext_f32(DAT_005f0428), distance) & 0x500) == 0x100)
        distance = ext_f32(DAT_005f0428);
    const float nearness = narrow_f32(ext_f32(DAT_005f0428) - distance);

    SelectLevel(self, 0, DAT_006444d0[0] & 0xff, nearness);
    const uint8_t levels = DAT_00644374[DAT_006444d0[0]];
    if (self->PartLevel00e4[0] >= levels) {
        self->PartBlend0100[0] = 0.0f;
        self->PartLevel00e4[0] = levels - 1;
    }

    for (int i = 0; i < kPartCount; ++i)
        DAT_00a4c978[i] = 0;
    uint8_t bit = 0;
    for (uint32_t mask = partMask; mask != 0; mask >>= 1, ++bit) {
        if ((mask & 1) == 0)
            continue;
        const uint32_t part = DAT_00643fc8[bit];
        DAT_00a4c978[part] = 1;
        self->Parts0164[part].Hidden171 = 0;
        if (self->Parts0164[part].AttachPart018 != 0)
            SelectLevel(self, part, DAT_006444d0[part] & 0xff, nearness);
    }

    // Function-local static matrices: each registers its empty destructor with atexit on first use.
    if ((DAT_00a4d3c4 & 1) == 0) {
        DAT_00a4d3c4 |= 1;
        gp4::cdecl_<0x005daa79, int>(0x0048a330);
    }
    if ((DAT_00a4d3c4 & 2) == 0) {
        DAT_00a4d3c4 |= 2;
        for (int k = 0; k < 16; ++k)
            DAT_00a4d4c8[k] = k % 5 == 0 ? 1.0f : 0.0f;
        gp4::cdecl_<0x005daa79, int>(0x0048a320);
    }

    uint8_t wheels = 0;
    if (DAT_00a4c978[0x12] != 0) SaveWheel(self, wheels++, 0x12);
    if (DAT_00a4c978[0x14] != 0) SaveWheel(self, wheels++, 0x14);
    if (DAT_00a4c978[0x16] != 0) SaveWheel(self, wheels++, 0x16);
    if (DAT_00a4c978[0x18] != 0) SaveWheel(self, wheels++, 0x18);

    const uint8_t savedDrawn = self->Drawn4a04;
    const Matrix_00489a10 savedPlacement = self->Parts0164[0].Placement1d0;
    self->Drawn4a04 = 1;
    SetPlacement(self, 0, *placement, 0);
    if (DAT_00a4d5e8 != 0) {
        const uint16_t compared = gp4::x87::fcom(ext_f32(nearness), ext_f32(DAT_005f04dc)) & 0x4100;
        const bool far_ = compared == 0 || compared == 0x4100;
        CGP4AdvancedCarShader* shader = gp4::cdecl_<0x0045ee70, CGP4AdvancedCarShader*>(0x12);  // GetShader
        shader->field_60 = far_ && owner != 1 && owner != 3 && owner != 2 ? 0 : 1;
    }
    gp4::thiscall_<0x00488ed0, void>(self, 0, 0);

    // Put everything back.
    SetPlacement(self, 0, savedPlacement, 0);
    self->Drawn4a04 = savedDrawn;
    self->PartLevel00e4[0] = savedLevel;
    *reinterpret_cast<uint32_t*>(&self->PartBlend0100[0]) = savedBlend;
    for (uint32_t n = wheels; n != 0; --n) {
        self->Parts0164[DAT_00a4cadc[n - 1]].Spin294 = DAT_00a4d44c[n - 1];
        self->Parts0164[DAT_00a4cadc[n - 1]].Camber298 = DAT_00a4d288[n - 1];
        self->Parts0164[DAT_00a4cadc[n - 1]].Steering29c = DAT_00a4d508[n - 1];
        SetPlacement(self, DAT_00a4cadc[n - 1], DAT_00a4caf8[n - 1], 0);
    }
    saved = DAT_00a4ca92;
    for (int i = 0; i < kPartCount; ++i, saved += 3) {
        ScenePart_00489a10* part = &self->Parts0164[i];
        part->Shown170 = saved[-1];
        if (saved[0] == 0) {
            const Matrix_00489a10 world = part->World210;
            gp4::thiscall_<0x00487650, void>(self, i, kPartCount);                  // SceneNode_Reparent
            part->Attached010 = 0;
            SetPlacement(self, i, world, 0);
        }
        part->Hidden171 = saved[-2];
    }
    r->ecx = 0;
}

// Input: every part starts without links (0x19), so that attaching the detached ones builds a valid tree. The two
// mesh tables at 0x00ab4000 / 0x00ab4100 and the shaders at 0x00ab4400.. sit in unused game data, as for 0x00487860.
#define SPEC_ENGINE "ptr[0x2ba0]:{8:ptr[16]:com=IDirect3DDevice8,0x34*256/4:i32{=0,1,2},0x434*256/1:u8," \
    "0x574*256/1:u8{0xff,0xff,0,1,2},0xe74:u8,0x2420*16/4:f32[-2..2]}"
#define SPEC_MESH "ptr[0x2a0]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}},0x1b0:i32{=2,3},0x1b4:ptr[0xa0]:{" \
    "0x8*3/0x34:ptr[0x20]:{0:ptr[0x40]:bytes,4:ptr[0x200]:bytes,8:ptr[0x260]:{0x8c*4/0x94:ptr[0x48]:f32,0x90*4/0x94:u8{=0,1}}," \
    "0x14:ptr[0x80]:{*bytes,0*3/0x24:u32{=0x00ab4400,0x00ab4500,0}},0x18:ptr[0x230]:bytes},0xc*3/0x34:i32[0..2]}," \
    "0x1bc:ptr[0x100]:bytes,0x1c0:ptr[0x130]:bytes,0x1c4:ptr[0x40]:{0*6/4:i32{=-1}},0x1ec:u32[0..3]," \
    "0x1f0:ptr[0x600]:{0x14c*3/0x1cc:u32{=0}},0x1f8:u8{=0,1},0x1fc:i32[0..1],0x20c:ptr[0x40]:bytes}"

GP4_IMPL(0x00489a10, FUN_00489a10,
    "regs(ecx:ptr[0x4b60]:{0*4096/4:f32[-2..2],0x4000*728/4:f32[-2..2],0x18:" SPEC_ENGINE ","
    "0x94:u32,0x9c:u32,0xa0:u32,0xa8:i32{=-1,5,6},0xac:i32{=-1,7,8},0xb0:i32{=-1,9,10},0xb4*3/4:i32{=-1,11,12,13},0xc0*3/4:i32{=-1,14,15,16},"
    "0xcc:i32{=-1,17,18},0xd0:i32{=-1,19,20},0xe4*25/1:u8{=0,1,2},"
    "0x168*25/0x2a0:i32{=25},0x16c*25/0x2a0:i32{=25},0x170*25/0x2a0:i32{=25},"
    "0x174*25/0x2a0:u8{=0,1},0x190*25/0x2a0:u8{=0,1},0x2d4*25/0x2a0:u8{=0,1},0x2d5*25/0x2a0:u8{=0,1},"
    "0x178*25/0x2a0:u32{=0x00ab4000,0x00ab4100},0x17c*25/0x2a0:i32{=0,2,3,5,0x12,0x14,0x19},0x180*25/0x2a0:i32{=-1,0,1},"
    "0x49a8:i32{=-1,0,1},0x49ac*8/4:i32{=-1,0,1},0x49cc*3/1:u8{=0,1,1},0x49d0:u8{=0,1,1},0x4a04:u8{=0,1},"
    "0x4a07:u8{=0,1},0x4a30:ptr[0x40]:{0:u32,4:u32,8:i32{=-1,3,4},0x24*3/4:f32,0x30:u32{=0,0x404040,0x7f},0x34:u32{=0,0x00ff8040,0x123456}},"
    "0x4a34:u8{=0xff,0},0x4a4c:u8{=0,1},0x4b5c:u32{=0,1}},"
    " arg0:ptr[0x100]:{0*20/4:f32[-0.1..0.1],0xc:f32{=0.0,0.5,-0.5,-8.0,-9.0,10.0},0x90:f32{=0.0,0.01,0.1,0.5,1.0,3.0,-0.5},0xac*3/4:f32[-60..60]},"
    " arg1:u32[0..0x1ffffff], arg2:ptr[0x40]:{0*16/4:f32[-2..2],0x30*3/4:f32[-9..9]}, arg3:i32{=0,0,1,2,3,4}) -> (ecx); pop=16; gfields={"
    "0x00ab4000*0x80/4:i32{=-1,0,1,2,7},0x00ab4004*3/4:" SPEC_MESH ",0x00ab4104*3/4:" SPEC_MESH ","
    "0x00ab40bc*5/1:u8{=0,1,3,4,5},0x00ab41bc*5/1:u8{=0,1,3,4,5},0x00ab4400*0xc0/4:u32,"
    "0x009fb440:u32{=0x00ab4400},0x009fb42c:u32{=0x00ab4500},0x009fb430:u32{=0x00ab4600},"
    "0x00a4d684:u32{=0x00ab4000,0x00ab4100,0},0x00a4d5e8:u8{=0,1},0x00a6634c:u8{=0,1},0x00a4d3c4:u8{=0,1,2,3},"
    "0x006444d0*25/4:u32{=0,1},0x00644294*2/4:u32{=1,2,3},0x00644374*2/1:u8{=1,2,3},0x00a4d5f0*10/4:f32[-0.2..1.2],"
    "0x00644ba8:i32{=0,0x19},0x00a4d518:u32{=0,1,2},0x00a4d4c4:u32,0x00a4caec*2/4:u32,0x00a4ca00*3/4:u32,"
    "0x0064427c:i32{=-1,0,1},0x00a502cc:f32[-2..2],0x00a53294:f32[-2..2],0x00a5329c:f32[-2..2],"
    "0x00a4d68c:nptr[0x100]:{4:" SPEC_ENGINE "},0x00a4d690:u32[0..3],0x00a4dc28:" SPEC_ENGINE "}")

#include <gp4/gp4.h>
#include <gp4/types/Class_005f0548.h>

const uint32_t kFrontWheel = 0;
const int32_t kNoTeam = -1;            // a model shared by all cars

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct TextureManager { uint8_t Unknown000[0x8ec]; uint8_t Flag8ec; };
struct TextureOwner { uint8_t Unknown00[4]; TextureManager* Manager04; };
// One kind of model (body, wheel, ...) with a mesh per detail level.
struct CarMeshSet {
    uint8_t Unknown00[4];
    Class_005f0548* Meshes04[5];
    int32_t MeshIndex18[5];
    uint8_t Unknown2c[0x64];
    uint32_t FaceCounts90[5];
    uint32_t VertexCountsa4[5];
    uint32_t Valueb8;
    uint8_t DetailNumbersbc[5];
    uint8_t Unknownc1[3];
};
struct CarModel { uint8_t Unknown00[0x18]; TextureOwner* Owner0018; };
#pragma pack(pop)
static_assert(sizeof(CarMeshSet) == 0xc4, "mesh set");

#define g_levelCounts GP4_ARRAY(const uint32_t, 0x00644294)        // per kind
#define g_detailNumbers GP4_ARRAY(const uint32_t, 0x006442a8)      // [kind][level]
#define g_kindValues GP4_ARRAY(const uint32_t, 0x0064437c)
#define g_detailedMesh GP4_ARRAY(const uint8_t, 0x00a4d654)        // [kind][level]
#define g_defaultCarUsed GP4_GLOBAL(uint8_t, 0x00a4d689)

static void AppendText(char* out, const char* text) {
    while (*out != 0) out++;
    do {
        *out++ = *text;
    } while (*text++ != 0);
}

// Loads all detail levels of one kind of model for a team's driver, or the version all cars share (team -1), into a
// new mesh set. A missing file is replaced by the first JAGUAR car's.
// The spec ties the kinds' own name formats to the teams: only kind 0 (front wheel, no team in the name) is shared.
// FUNCTION: GP4 0x00486f60
void __fastcall LoadCarRelatedMesh(CarModel* self, void* /*edx*/, CarMeshSet** out, uint32_t kind, int32_t team,
                                   int32_t driver) {
    CarMeshSet* set = static_cast<CarMeshSet*>(
        GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, sizeof(CarMeshSet)));
    if (set != nullptr) {
        for (int i = 0; i < 5; i++) set->MeshIndex18[i] = -1;
    }
    *out = set;

    for (uint32_t level = 0; level < g_levelCounts[kind]; level++) {
        char format[0x40];
        format[0] = 0;
        AppendText(format, GP4_ARRAY(const char, 0x00644ee4));                     // "CARS\"
        AppendText(format, GP4_ARRAY(const char, 0x00644390) + kind * 0x40);       // "CAR_Wheel_Front_LOD_%d", ...
        AppendText(format, GP4_ARRAY(const char, 0x0063ee08));                     // ".gp4"

        const uint32_t entry = kind * 5 + level;
        char path[0x400];
        if (team != kNoTeam) {
            const char* teamName = GP4_ARRAY(const char, 0x00643ba8) + team * 0x20;
            gp4::cdecl_<0x005db088, int>(path, format, teamName, driver + 1, g_detailNumbers[entry]);   // sprintf
            if (gp4::stdcall_<0x0046af40, int32_t>(gp4::stdcall_<0x0046b070, int32_t>(path), 0) != 0) {  // AssetFileExists
                if (level == 0) g_defaultCarUsed = 1;
                gp4::cdecl_<0x005db088, int>(path, format, GP4_ARRAY(const char, 0x00644edc), 1, g_detailNumbers[entry]);
                const OutputDebugStringA_t outputDebugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
                outputDebugString(GP4_ARRAY(const char, 0x00644ec0));              // "Reverting to default car ["
                outputDebugString(path);
                outputDebugString(GP4_ARRAY(const char, 0x00644d40));
            }
        } else {
            gp4::cdecl_<0x005db088, int>(path, format, g_detailNumbers[entry]);
        }

        TextureManager* manager = self->Owner0018->Manager04;
        const uint8_t savedFlag = manager->Flag8ec;
        if (kind == kFrontWheel && g_detailNumbers[level] == 3) manager->Flag8ec = 1;
        gp4::thiscall_<0x004851d0, void>(set, self->Owner0018, path, kind, level, g_detailedMesh[entry]);
        set->FaceCounts90[level] = gp4::thiscall_<0x00458270, uint32_t>(set->Meshes04[level]);
        set->VertexCountsa4[level] = gp4::thiscall_<0x004582c0, uint32_t>(set->Meshes04[level]);
        set->DetailNumbersbc[level] = static_cast<uint8_t>(g_detailNumbers[entry]);
        self->Owner0018->Manager04->Flag8ec = savedFlag;
    }
    set->Valueb8 = g_kindValues[kind];
}
// Every .gp4 file is one GP4MESHBIN image; the version 4 keyword (0x32 of the loader's table 0x0063ef90) is set to
// "MSH4" in the table and in the image. The JAGUAR car and the cockpits can always be read, because the original faults
// on a cockpit without mirrors (0x00485080); the other files may be missing or fail.
// The image holds the objects n a (with a blank), VISOR, left_mirror_glass and right_mirror_glass, the textures
// glass.tga, Driver1_2.tga, Wheel_Michelin_0.tga, CarLightMapCH2.tga or CH3 and mclaren.bmp, no materials and one part
// without vertices; every object owns one of its five subsets.
#define MESH_IMAGE "buf[0x444]:{" \
    "0:u32{=0x4d345047}, 4:u32{=0x42485345}, 8:u16{=0x4e49}, 0xa:u32{=0x3448534d}, 0xe:u16{=0x4122}, 0x10:u8{=0x22}, 0x11:u32{=1}, 0x15:u32{=0x13}, 0x19:u32{=0x17}, 0x1d:u32{=0x11}, 0x21:u32{=4}, " \
    "0x25:u32{=0x18}, 0x29:u32{=0x61206e22}, 0x2d:u8{=0x22}, " \
    "0x4a*32/4:f32[-4..4], 0x2e:u32{=0x23}, 0x32*3/8:u32{=0xffffffff}, 0x36:u32{=0x24}, 0x3e:u32{=0x25}, 0x46:u32{=0x19}, 0x56:u32{=0x1a}, 0x66:u32{=0x1b}, 0x76:u32{=0x1c}, " \
    "0x86:u32{=0x1f}, 0x96:u32{=0x20}, 0x9e:u32{=0x31}, 0xba:u32{=0x30}, 0xbe*2/4:u32{=0xffffffff}, 0xca:u32{=0x2c}, 0xce:u32[0..127], " \
    "0xd2:u32{=0x18}, 0xd6:u32{=0x53495622}, 0xda:u16{=0x524f}, 0xdc:u8{=0x22}, 0xd7:u8{=0x56,0x56,0x78}, " \
    "0xf9*32/4:f32[-4..4], 0xdd:u32{=0x23}, 0xe1*3/8:u32{=0xffffffff}, 0xe5:u32{=0x24}, 0xed:u32{=0x25}, 0xf5:u32{=0x19}, 0x105:u32{=0x1a}, 0x115:u32{=0x1b}, 0x125:u32{=0x1c}, " \
    "0x135:u32{=0x1f}, 0x145:u32{=0x20}, 0x14d:u32{=0x31}, 0x169:u32{=0x30}, 0x16d*2/4:u32{=0xffffffff}, 0x179:u32{=0x2c}, 0x17d:u32[0..127], " \
    "0x181:u32{=0x18}, 0x185:u32{=0x66656c22}, 0x189:u32{=0x696d5f74}, 0x18d:u32{=0x726f7272}, 0x191:u32{=0x616c675f}, 0x195:u16{=0x7373}, 0x197:u8{=0x22}, " \
    "0x1b4*32/4:f32[-4..4], 0x198:u32{=0x23}, 0x19c*3/8:u32{=0xffffffff}, 0x1a0:u32{=0x24}, 0x1a8:u32{=0x25}, 0x1b0:u32{=0x19}, 0x1c0:u32{=0x1a}, 0x1d0:u32{=0x1b}, 0x1e0:u32{=0x1c}, " \
    "0x1f0:u32{=0x1f}, 0x200:u32{=0x20}, 0x208:u32{=0x31}, 0x224:u32{=0x30}, 0x228*2/4:u32{=0xffffffff}, 0x234:u32{=0x2c}, 0x238:u32[0..127], " \
    "0x23c:u32{=0x18}, 0x240:u32{=0x67697222}, 0x244:u32{=0x6d5f7468}, 0x248:u32{=0x6f727269}, 0x24c:u32{=0x6c675f72}, 0x250:u32{=0x22737361}, " \
    "0x270*32/4:f32[-4..4], 0x254:u32{=0x23}, 0x258*3/8:u32{=0xffffffff}, 0x25c:u32{=0x24}, 0x264:u32{=0x25}, 0x26c:u32{=0x19}, 0x27c:u32{=0x1a}, 0x28c:u32{=0x1b}, 0x29c:u32{=0x1c}, " \
    "0x2ac:u32{=0x1f}, 0x2bc:u32{=0x20}, 0x2c4:u32{=0x31}, 0x2e0:u32{=0x30}, 0x2e4*2/4:u32{=0xffffffff}, 0x2f0:u32{=0x2c}, 0x2f4:u32[0..127], 0x2f8:u32{=0x22}, " \
    "0x2fc:u32{=1}, 0x300:u32{=0x11}, 0x304:u32{=5}, 0x308:u32{=0x616c6722}, 0x30c:u32{=0x742e7373}, 0x310:u16{=0x6167}, 0x312:u8{=0x22}, " \
    "0x313:u32{=0x69724422}, 0x317:u32{=0x31726576}, 0x31b:u32{=0x742e325f}, 0x31f:u16{=0x6167}, 0x321:u8{=0x22}, " \
    "0x322:u32{=0x65685722}, 0x326:u32{=0x4d5f6c65}, 0x32a:u32{=0x65686369}, 0x32e:u32{=0x5f6e696c}, 0x332:u32{=0x67742e30}, 0x336:u16{=0x2261}, " \
    "0x338:u32{=0x72614322}, 0x33c:u32{=0x6867694c}, 0x340:u32{=0x70614d74}, 0x344:u32{=0x2e334843,0x2e324843}, 0x348:u32{=0x22616774}, " \
    "0x34c:u32{=0x6c636d22}, 0x350:u32{=0x6e657261}, 0x354:u32{=0x706d622e}, 0x358:u8{=0x22}, 0x359:u32{=0x22}, " \
    "0x35d:u32{=2}, 0x361:u32{=0x11}, 0x365:u32{=0}, 0x369:u32{=0x22}, " \
    "0x36d:u32{=0x28}, 0x371:u32[0..400], 0x375:u32{=0}, 0x379:u32{=0,1,2,3}, 0x37d:u32{=0}, 0x381:u32{=1}, 0x385:u32{=0x16}, 0x389:u32{=0x11}, 0x38d:u32{=5}, " \
    "0x391*5/0x14:u32[0..50], 0x395*5/0x14:u32[0..80], 0x399*5/0x14:u32[0..14], 0x39d*5/0x14:u32{=0,0xffffffff}, 0x3a1*5/0x14:u32{=0,1}, 0x3f5:u32{=0x22}, " \
    "0x3f9:u32{=0x21}, 0x3fd:u32{=0x11}, 0x401:u32{=4}, 0x409*4/12:u32{=1}, 0x411*2/8:u32{=1}, 0x41d*2/8:u32{=2}, 0x429*2/8:u32{=3}, 0x435:u32{=0x22}, 0x439*2/4:u32{=0xffffffff}}"
// The other cars' image: only the two mirrors, no part and a wrong section after the textures, so its load fails late.
#define SHORT_IMAGE "buf[0x1b8]:{" \
    "0:u32{=0x4d345047}, 4:u32{=0x42485345}, 8:u16{=0x4e49}, 0xa:u32{=0x3448534d}, 0xe:u16{=0x4122}, 0x10:u8{=0x22}, 0x15:u32{=0x13}, 0x19:u32{=0x17}, 0x1d:u32{=0x11}, 0x21:u32{=2}, " \
    "0x25:u32{=0x18}, 0x29:u32{=0x66656c22}, 0x2d:u32{=0x696d5f74}, 0x31:u32{=0x726f7272}, 0x35:u32{=0x616c675f}, 0x39:u16{=0x7373}, 0x3b:u8{=0x22}, " \
    "0x58*32/4:f32[-4..4], 0x3c:u32{=0x23}, 0x40*3/8:u32{=0xffffffff}, 0x44:u32{=0x24}, 0x4c:u32{=0x25}, 0x54:u32{=0x19}, 0x64:u32{=0x1a}, 0x74:u32{=0x1b}, 0x84:u32{=0x1c}, " \
    "0x94:u32{=0x1f}, 0xa4:u32{=0x20}, 0xac:u32{=0x31}, 0xc8:u32{=0x30}, 0xcc*2/4:u32{=0xffffffff}, 0xd8:u32{=0x2c}, 0xdc:u32[0..127], " \
    "0xe0:u32{=0x18}, 0xe4:u32{=0x67697222}, 0xe8:u32{=0x6d5f7468}, 0xec:u32{=0x6f727269}, 0xf0:u32{=0x6c675f72}, 0xf4:u32{=0x22737361}, " \
    "0x114*32/4:f32[-4..4], 0xf8:u32{=0x23}, 0xfc*3/8:u32{=0xffffffff}, 0x100:u32{=0x24}, 0x108:u32{=0x25}, 0x110:u32{=0x19}, 0x120:u32{=0x1a}, 0x130:u32{=0x1b}, 0x140:u32{=0x1c}, " \
    "0x150:u32{=0x1f}, 0x160:u32{=0x20}, 0x168:u32{=0x31}, 0x184:u32{=0x30}, 0x188*2/4:u32{=0xffffffff}, 0x194:u32{=0x2c}, 0x198:u32[0..127], 0x19c:u32{=0x22}, " \
    "0x1a0:u32{=1}, 0x1a4:u32{=0x11}, 0x1ac:u32{=0x22}, 0x1b0:u32{=1}}"
GP4_IMPL(0x00486f60, LoadCarRelatedMesh,
         "thiscall(ptr[0x40]:{0x18:"
         "ptr[8]:{4:ptr[0x900]:{4:ptr[0x10]:{4:ptr[0x900]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32[0..2], 0xc:u32{=0,1}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, "
         "0x38:u32{=0xffffffff}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x14b*4/1:u8{=0x41,0x42}, 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}, "
         "8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32[0..2], 0xc:u32{=0,1}, 0x18:u32{=0,8,0x10,0x20}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x2c:ptr[0x80]:{0*32/4:u32{=0}}@heap, "
         "0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, 0x38:u32{=0xffffffff,0}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x44:u32{=32}, 0x14b*4/1:u8{=0x41,0x42}, "
         "0x8e8:u32[0..2], 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}}}, "
         "ptr[4]:bytes, u32{=0,0,0,1,2,3,4},rel[arg2,1,-1..3], i32{=0,1}) -> void; "
         "gfields={0x00644294*5/4:u32{=1,2,2,0}, 0x006442a8*2/4:u32{=1,2,3}, 0x00a4d654*25/1:u8{=0,1}, 0x00a4d5e8:u8{=0,1}, 0x00a66318:u32{=0,1}, 0x00644274:u32, "
         "0x00a4fcc8:ptr[0xd90]:{0xd7c*2/4:f32[-4..4]}, "
         "0x009fb3f8*20/4:ptr[0x20]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 4:u8{=1,2}, 5:u8{=1,2}, 0xc:u32{=0x112,0x212}}, "
         "0x0063f058:ptr[8]:{0:u32{=0x3448534d}}, 0x00a05c28:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c3c:u32{=0}}; "
         "files={*JAGUAR*.gp4!:" MESH_IMAGE ", *ock*.gp4!:" SHORT_IMAGE ", *.gp4:" SHORT_IMAGE ", *!:empty}; "
         "stackfill=0; comfail=off; maxinsn=12000000; wall=3600")

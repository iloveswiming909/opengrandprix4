#include <gp4/gp4.h>

#pragma pack(push, 1)
struct PropObjects_004fbe10 {           // 0x89fc bytes, see 0x004ea4a0 and 0x004ea7f0
    uint8_t Unknown00[0x24];
    int32_t TextureCount24;
    void** Textures28;
    uint8_t Unknown2c[0x89d0];
};
struct PropSet_004fbe10 {
    uint8_t Unknown000[4];
    int32_t WaveStartIndex004;          // see 0x004fb9d0, which sets it with the two path tables
    uint8_t Unknown008[0x4c];
    uint32_t Value054;
    uint8_t Unknown058[0x90];
    void* Renderer0e8;
    uint8_t Unknown0ec[0x8c];
    int32_t MeshCount178;
    uint8_t Unknown17c[7];
    uint8_t Flag183;                    // clear: the mirrored lollypop is used
    uint8_t Unknown184[8];
    void* Animations18c;
    void* Loops190;
    uint8_t Unknown194[4];
    PropObjects_004fbe10* Props198;
};
#pragma pack(pop)
static_assert(sizeof(PropObjects_004fbe10) == 0x89fc, "allocation size");

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef void (__stdcall* OutputDebugStringA_t)(const char* text);

#define TEXT_AT(addr) GP4_ARRAY(const char, addr)

static const int kFail = (int)0x80004005;   // E_FAIL
static const int kAnimationCapacity = 300;
static const int kSecondaryBase = 250;      // where the animations of the secondary name table start

static void* Allocate(uint32_t size) {
    return GP4_IAT(HeapAlloc_t, 0x5f02a8)(GP4_IAT(GetProcessHeap_t, 0x5f02a4)(), 0, size);
}

static void Scan(void* stream, const char* format, void* out) {
    gp4::cdecl_<0x005dd16e, int>((int)stream, (int)format, (int)out);
}

static void JoinPath(char* out, const char* dir, const char* name) {
    char c;
    do {
        c = *dir++;
        *out++ = c;
    } while (c != '\0');
    out--;
    do {
        c = *name++;
        *out++ = c;
    } while (c != '\0');
}

static bool StringsEqual(const char* a, const char* b) {
    while (*a == *b) {
        if (*a == '\0') {
            return true;
        }
        a++;
        b++;
    }
    return false;
}

// The flag animations are not mirrored with the others.
static bool IsFlagAnimation(const char* name) {
    return StringsEqual(name, TEXT_AT(0x00666d08)) ||   // marshall\prop\loop\mjogflag_start.plb
           StringsEqual(name, TEXT_AT(0x00666ce0)) ||   // marshall\prop\loop\mjogflag_loop.plb
           StringsEqual(name, TEXT_AT(0x00666cbc)) ||   // marshall\prop\loop\mjogflag_end.plb
           StringsEqual(name, TEXT_AT(0x00666c98)) ||   // marshall\prop\ms03_wave_start.prb
           StringsEqual(name, TEXT_AT(0x00666c74)) ||   // marshall\prop\ms03_wave_loop.prb
           StringsEqual(name, TEXT_AT(0x00666c54)) ||   // marshall\prop\ms03_wave_end.prb
           StringsEqual(name, TEXT_AT(0x00666c30)) ||   // marshall\prop\ms03_ltwave_start.prb
           StringsEqual(name, TEXT_AT(0x00666c0c)) ||   // marshall\prop\ms03_ltwave_loop.prb
           StringsEqual(name, TEXT_AT(0x00666be8));     // marshall\prop\ms03_ltwave_end.prb
}

static int ReportFailure(const char* format, const char* path) {
    char text[256];
    gp4::cdecl_<0x005db088, int>((int)text, (int)format, (int)path);
    GP4_IAT(OutputDebugStringA_t, 0x5f0290)(text);
    return kFail;
}

// Reads the prop part of a set file: creates the prop objects, then loads the listed meshes, animations (a name and
// a number each) and textures. Every name is relative to dir. Returns 0, or E_FAIL when one of them does not load.
// FUNCTION: GP4 0x004fbe10
int __fastcall FUN_004fbe10(PropSet_004fbe10* self, void* /*edx*/, void* stream, const char* dir) {
    char name[256];
    char path[256];
    int count = 0;

    self->Props198 = (PropObjects_004fbe10*)Allocate(sizeof(PropObjects_004fbe10));
    gp4::thiscall_<0x004ea4a0, int>(self->Props198, self->Value054, self->Renderer0e8, self->Animations18c,
                                    self->Loops190, self->Flag183, self->WaveStartIndex004);

    Scan(stream, TEXT_AT(0x00642998), &self->MeshCount178);
    gp4::thiscall_<0x004ea5a0, void>(self->Props198, self->MeshCount178);
    for (int i = 0; i < self->MeshCount178; i++) {
        Scan(stream, TEXT_AT(0x0063e910), name);
        if (StringsEqual(name, TEXT_AT(0x00666d70)) && self->Flag183 == 0) {
            gp4::cdecl_<0x005db088, int>((int)name, (int)TEXT_AT(0x00666d54));
        }
        JoinPath(path, dir, name);
        if (gp4::thiscall_<0x004eb100, int>(self->Props198, path, i) != 0) {
            return ReportFailure(TEXT_AT(0x00666d30), path);
        }
    }
    gp4::thiscall_<0x004ed390, int>(self->Props198);

    Scan(stream, TEXT_AT(0x00642998), &count);
    gp4::thiscall_<0x004ea740, void>(self->Props198, kAnimationCapacity, kSecondaryBase);
    for (int i = 0; i < count; i++) {
        int mark;
        gp4::cdecl_<0x005dd16e, int>((int)stream, (int)TEXT_AT(0x00642988), (int)name, (int)&mark);
        JoinPath(path, dir, name);
        const uint8_t keepOrientation = IsFlagAnimation(name) ? 1 : 0;
        if (gp4::thiscall_<0x004ea7f0, int>(self->Props198, path, mark, keepOrientation) != 0) {
            return ReportFailure(TEXT_AT(0x00666bc0), path);
        }
    }

    // A failed scan leaves the animation count here.
    Scan(stream, TEXT_AT(0x00642998), &count);
    self->Props198->TextureCount24 = count;
    self->Props198->Textures28 = (void**)Allocate(count * 4);
    for (int i = 0; i < count; i++) {
        Scan(stream, TEXT_AT(0x0063e910), name);
        JoinPath(path, dir, name);
        if (gp4::thiscall_<0x004eb850, int>(self->Props198, path, i) != 0) {
            return ReportFailure(TEXT_AT(0x00666b98), path);
        }
    }
    return 0;
}
// The stream: a mesh count and two meshes, an animation count and ten animations, a texture count and three
// textures. With a smaller count the next name is met by a "%d", which fails and keeps the count. The names start
// with a capital in some cases: the same file, but another name for the comparisons.
#define MARSHALL "u32{=0x7372616d,0x7372616d,0x7372614d}"
#define MESHES "0:u32{=0x20202032,0x20202032,0x20202032,0x20202032,0x20202031}, " \
    "4:u32{=0x706f7270,0x706f7270,0x706f7250}, 8:u32{=0x6f6c5c73}, 12:u32{=0x70796c6c}, 16:u32{=0x722e706f}, " \
    "20:u32{=0x20206266}, 24:u32{=0x66722e78}, 28:u32{=0x20202062}"
#define ANIM_OTHER "32:u32{=0x20203031,0x20203031,0x20203031,0x20203031,0x20202033,0x20202030}, " \
    "36:u32{=0x2e68746f}, 40:u32{=0x20627270}, 44:u32{=0x20202037}"
#define ANIM_WAVE1 "48:" MARSHALL ", 52:u32{=0x6c6c6168}, 56:u32{=0x6f72705c}, 60:u32{=0x736d5c70}, " \
    "64:u32{=0x775f3330}, 68:u32{=0x5f657661}, 72:u32{=0x72617473}, 76:u32{=0x72702e74}, 80:u32{=0x20312062}"
#define ANIM_WAVE2 "84:" MARSHALL ", 88:u32{=0x6c6c6168}, 92:u32{=0x6f72705c}, 96:u32{=0x736d5c70}, " \
    "100:u32{=0x775f3330}, 104:u32{=0x5f657661}, 108:u32{=0x706f6f6c}, 112:u32{=0x6272702e}, 116:u32{=0x20203220}"
#define ANIM_WAVE3 "120:" MARSHALL ", 124:u32{=0x6c6c6168}, 128:u32{=0x6f72705c}, 132:u32{=0x736d5c70}, " \
    "136:u32{=0x775f3330}, 140:u32{=0x5f657661}, 144:u32{=0x2e646e65}, 148:u32{=0x20627270}, 152:u32{=0x20303033}"
#define ANIM_LTWAVE1 "156:" MARSHALL ", 160:u32{=0x6c6c6168}, 164:u32{=0x6f72705c}, 168:u32{=0x736d5c70}, " \
    "172:u32{=0x6c5f3330}, 176:u32{=0x76617774}, 180:u32{=0x74735f65}, 184:u32{=0x2e747261}, 188:u32{=0x20627270}, " \
    "192:u32{=0x20202034}"
#define ANIM_LTWAVE2 "196:" MARSHALL ", 200:u32{=0x6c6c6168}, 204:u32{=0x6f72705c}, 208:u32{=0x736d5c70}, " \
    "212:u32{=0x6c5f3330}, 216:u32{=0x76617774}, 220:u32{=0x6f6c5f65}, 224:u32{=0x702e706f}, 228:u32{=0x35206272}, " \
    "232:u32{=0x20202020}"
#define ANIM_LTWAVE3 "236:" MARSHALL ", 240:u32{=0x6c6c6168}, 244:u32{=0x6f72705c}, 248:u32{=0x736d5c70}, " \
    "252:u32{=0x6c5f3330}, 256:u32{=0x76617774}, 260:u32{=0x6e655f65}, 264:u32{=0x72702e64}, 268:u32{=0x20362062}"
#define ANIM_FLAG1 "272:" MARSHALL ", 276:u32{=0x6c6c6168}, 280:u32{=0x6f72705c}, 284:u32{=0x6f6c5c70}, " \
    "288:u32{=0x6d5c706f}, 292:u32{=0x66676f6a}, 296:u32{=0x5f67616c}, 300:u32{=0x72617473}, 304:u32{=0x6c702e74}, " \
    "308:u32{=0x20302062}"
#define ANIM_FLAG2 "312:" MARSHALL ", 316:u32{=0x6c6c6168}, 320:u32{=0x6f72705c}, 324:u32{=0x6f6c5c70}, " \
    "328:u32{=0x6d5c706f}, 332:u32{=0x66676f6a}, 336:u32{=0x5f67616c}, 340:u32{=0x706f6f6c}, 344:u32{=0x626c702e}, " \
    "348:u32{=0x20203820}"
#define ANIM_FLAG3 "352:" MARSHALL ", 356:u32{=0x6c6c6168}, 360:u32{=0x6f72705c}, 364:u32{=0x6f6c5c70}, " \
    "368:u32{=0x6d5c706f}, 372:u32{=0x66676f6a}, 376:u32{=0x5f67616c}, 380:u32{=0x2e646e65}, 384:u32{=0x20626c70}, " \
    "388:u32{=0x20202039}"
#define TEXTURES "392:u32{=0x20202033,0x20202033,0x20202032,0x20202030}, 396:u32{=0x67742e61}, 400:u32{=0x20202061}, " \
    "404:u32{=0x67742e61,0x67742e61,0x67742e62}, 408:u32{=0x20202061}, 412:u32{=0x67742e62,0x67742e61}, " \
    "416:u32{=0x20202061}, 420*20/4:u32{=0x20202020}"
#define SCRIPT "ptr[0x200]:{" MESHES ", " ANIM_OTHER ", " ANIM_WAVE1 ", " ANIM_WAVE2 ", " ANIM_WAVE3 ", " \
    ANIM_LTWAVE1 ", " ANIM_LTWAVE2 ", " ANIM_LTWAVE3 ", " ANIM_FLAG1 ", " ANIM_FLAG2 ", " ANIM_FLAG3 ", " TEXTURES "}"
// The two animation name tables: waves, "pc06_cancel" and "oth", then the three "mjogflag" loops.
#define PRIMARY "ptr[0x20]:{" \
    "0:ptr[0x18]:{0:u32{=0x3330736d}, 4:u32{=0x7661775f}, 8:u32{=0x74735f65}, 12:u32{=0x747261}}, " \
    "4:ptr[0x18]:{0:u32{=0x3330736d}, 4:u32{=0x7661775f}, 8:u32{=0x6f6c5f65}, 12:u32{=0x706f}}, " \
    "8:ptr[0x18]:{0:u32{=0x3330736d}, 4:u32{=0x7661775f}, 8:u32{=0x6e655f65}, 12:u32{=0x64}}, " \
    "12:ptr[0x18]:{0:u32{=0x36306370}, 4:u32{=0x6e61635f}, 8:u32{=0x6c6563}}, " \
    "16:ptr[0x18]:{0:u32{=0x3330736d}, 4:u32{=0x77746c5f}, 8:u32{=0x5f657661}, 12:u32{=0x72617473}, 16:u32{=0x74}}, " \
    "20:ptr[0x18]:{0:u32{=0x3330736d}, 4:u32{=0x77746c5f}, 8:u32{=0x5f657661}, 12:u32{=0x706f6f6c}}, " \
    "24:ptr[0x18]:{0:u32{=0x3330736d}, 4:u32{=0x77746c5f}, 8:u32{=0x5f657661}, 12:u32{=0x646e65}}, " \
    "28:ptr[0x18]:{0:u32{=0x68746f}}}"
#define SECONDARY "ptr[0xc]:{" \
    "0:ptr[0x18]:{0:u32{=0x676f6a6d}, 4:u32{=0x67616c66}, 8:u32{=0x6174735f}, 12:u32{=0x7472}}, " \
    "4:ptr[0x18]:{0:u32{=0x676f6a6d}, 4:u32{=0x67616c66}, 8:u32{=0x6f6f6c5f}, 12:u32{=0x70}}, " \
    "8:ptr[0x18]:{0:u32{=0x676f6a6d}, 4:u32{=0x67616c66}, 8:u32{=0x646e655f}}}"
// Meshes "ma" (two vertices, its second vertex count wrong in some cases) and "mb". The animation "oth" sometimes
// names a mesh that is not there. The textures are small TGA images, or an empty one.
#define MESH_A "lolly*!:buf[0x5c]:{0:i32{=2}, 4:u16{=0x616d}, 6:i32{=2}, 0xa:i32{=2,2,2,2,2,2,2,3}, 0xe:i32{=1}, " \
    "0x12:i32{=2}, 0x16*12/4:f32, 0x46*3/2:u16[0..1], 0x4c*4/4:f32}"
#define MESH_B "x.rfb!:buf[0x3c]:{0:i32{=2}, 4:u16{=0x626d}, 6:i32{=1}, 0xa:i32{=1}, 0xe:i32{=1}, 0x12:i32{=1}, " \
    "0x16*6/4:f32, 0x2e*3/2:u16{=0}, 0x34*2/4:f32}"
#define KEY0 "0x4a:i32[1..5], 0x4e*7/4:f32"
#define KEY1 KEY0 ", 0x6a:i32[6..10], 0x6e*7/4:f32"
#define KEY2 KEY1 ", 0x8a:i32[11..15], 0x8e*7/4:f32"
#define ANIM_O "oth*!:buf[0x76]:{*bytes, 0:i32{=2}, 4:u16{=0x616d,0x616d,0x616d,0x616d,0x616d,0x616d,0x786d}, " \
    "6*16/4:f32, 0x46:i32{=1}, " KEY0 "}"
#define ANIM_W "ms03*!:buf[0x96]:{*bytes, 0:i32{=2}, 4:u16{=0x616d}, 6*16/4:f32, 0x46:i32{=2}, " KEY1 "}"
#define ANIM_F "mjog*!:buf[0xb6]:{*bytes, 0:i32{=2}, 4:u16{=0x616d}, 6*16/4:f32, 0x46:i32{=3}, " KEY2 "}"
#define TEX_A "a.tga!:buf[0x112]:{*bytes, 0:u32{=0x00020000}, 4:u32{=0}, 8:u32{=0}, 0xc:u16{=4,8}, 0xe:u16{=4,8}, " \
    "0x10:u16{=0x2820}}"
#define TEX_B "b.tga!:buf[0x20]:{0*8/4:u32{=0}}"
#define COUNTER "ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap"
GP4_IMPL(0x004fbe10, FUN_004fbe10,
    "thiscall(ptr[0x1a0]:{*bytes, 0x183:u8{=0,1}, "
    "0xe8:ptr[0x10]:{4:ptr[0xbb0]:{4:ptr[0x10]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb80:u32{=2}, 0xb84:u32{=2}, "
    "0xb90:" COUNTER ", 0xb94:" COUNTER ", 0xb98:i32{=-1,0,1}, 0xb9c:i32{=-1,0,1}}, "
    "8:ptr[0x10]:com=IDirect3DDevice8}}, "
    "ptr[0x60]:{0:" SCRIPT ", 4:u32{=0x1f0}, 8:ptr[0x200]:bytes, 0xc:u32{=9}, 0x10:u32{=1}, 0x18:u32{=0x1000}}, "
    "ptr[0x10]:{0:u32{=0x005c3a44,0x515c3a44}, 4:u32{=0x5c}}) -> i32; "
    "gfields={0x00aa1b54:u8{=0,1}, "
    "0x00a539bc:ptr[0x650]:{0x16c:i32{=8}, 0x170:i32{=3}, 0x183:u8{=0,1}, 0x188:ptr[0x40]:{0x38:ptr[0x300]:f32}, "
    "0x640:" PRIMARY ", 0x644:" SECONDARY "}, "
    "0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,0x40}, 0x00a05c38:u32{=0}}; "
    "files={" MESH_A ", " MESH_B ", " ANIM_O ", " ANIM_W ", " ANIM_F ", " TEX_A ", " TEX_B "}; "
    "comfail=off:IDirect3DIndexBuffer8::Lock; wall=1800")

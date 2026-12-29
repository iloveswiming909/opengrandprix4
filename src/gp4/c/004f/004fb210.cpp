#include <gp4/gp4.h>

#pragma pack(push, 1)
struct AudioEvents_004fb210 {           // 0x10 bytes, see 0x004e43d0
    uint32_t Vptr00;
    uint32_t* Items04;
    int32_t Count08;
    int32_t Unknown0c;
};
struct AudioScripts_004fb210 {          // 0x10 bytes, see 0x004e45a0 and 0x004e4690
    int32_t Count00;
    int32_t* ItemCounts04;
    void** Items08;
    AudioEvents_004fb210* Events0c;
};
struct TweenSystem_004fb210 {
    uint8_t Unknown000[0xc8];
    AudioEvents_004fb210* AudioEvents0c8;
    AudioScripts_004fb210* AudioScripts0cc;
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);

#define g_dwF1AudioDataTransferPtr GP4_GLOBAL(void*, 0x00b1d3dc)

static const int kFail = (int)0x80004005;   // E_FAIL
static const int kAudioEventCount = 16;
static const int kAnimationCapacity = 300;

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

// Reads a whole set file: models and textures, animation paths, props, the audio scripts of the animations, the
// animation scripts, then the listed event files. Every name is relative to dir. Returns 0, or E_FAIL as soon as
// one part fails.
// FUNCTION: GP4 0x004fb210
int __fastcall FUN_004fb210(TweenSystem_004fb210* self, void* /*edx*/, void* stream, const char* dir) {
    if (gp4::thiscall_<0x004fb410, int>(self, stream, dir) != 0) {
        return kFail;
    }
    if (gp4::thiscall_<0x004fb9d0, int>(self, stream, dir) != 0) {
        return kFail;
    }
    if (gp4::thiscall_<0x004fbe10, int>(self, stream, dir) != 0) {
        return kFail;
    }

    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    void* memory = heapAlloc(getProcessHeap(), 0, sizeof(AudioEvents_004fb210));
    AudioEvents_004fb210* events = nullptr;
    if (memory != nullptr) {
        events = gp4::thiscall_<0x004e43d0, AudioEvents_004fb210*>(memory, kAudioEventCount);
    }
    self->AudioEvents0c8 = events;
    if (g_dwF1AudioDataTransferPtr != nullptr) {
        gp4::thiscall_<0x004cb0f0, void>(g_dwF1AudioDataTransferPtr, events);
    }

    self->AudioScripts0cc =
        (AudioScripts_004fb210*)heapAlloc(getProcessHeap(), 0, sizeof(AudioScripts_004fb210));
    gp4::thiscall_<0x004e45a0, int>(self->AudioScripts0cc, self->AudioEvents0c8, kAnimationCapacity);
    if (gp4::thiscall_<0x004e4690, int>(self->AudioScripts0cc, stream, dir) != 0) {
        return kFail;
    }
    if (gp4::thiscall_<0x004fc2b0, int>(self, stream, dir) != 0) {
        return kFail;
    }

    int count;
    gp4::cdecl_<0x005dd16e, int>((int)stream, (int)GP4_ARRAY(const char, 0x00642998), (int)&count);
    for (int i = 0; i < count; i++) {
        char name[256];
        char path[256];
        gp4::cdecl_<0x005dd16e, int>((int)stream, (int)GP4_ARRAY(const char, 0x0063e910), (int)name);
        JoinPath(path, dir, name);
        if (gp4::thiscall_<0x004f4180, int>(self, path) != 0) {
            return kFail;
        }
    }
    return 0;
}
// The object is the global one the callees read through 0x00a539bc. The stream holds one entry or two per part, each
// of its own file kind. With no CRT stream left (0x00b48ea0 = 0) the model lists are empty, so that the first
// animation path is what fails to open. Each file kind but the paths has a variant its reader refuses.
#define ONE "u32{=0x20202031}"
#define MODELS "0:" ONE ", 4:u32{=0x20202035}, 8:u32{=0x20202031,0x20202031,0x20202031,0x20202031,0x20202031,0x20202032}, " \
    "12:u32{=0x20202030}, 16:" ONE ", 20:u32{=0x20202032}"
#define PATHS "24:" ONE ", 28:u32{=0x72702e77}, 32:u32{=0x20202061}, 36:" ONE ", 40:u32{=0x72702e75}, 44:u32{=0x2020206c}"
#define PROPS "48:" ONE ", 52:u32{=0x66722e78}, 56:u32{=0x20202062}, 60:u32{=0x20202032}, 64:u32{=0x72702e77}, " \
    "68:u32{=0x20372062}, 72:u32{=0x6c702e75}, 76:u32{=0x20382062}, 80:u32{=0x20202030}"
#define AUDIO "84:u32{=0x20202032}, 88:u32{=0x75612e64}, 92:u32{=0x20202064}, 96:u32{=0x75612e65}, 100:u32{=0x20202064}"
#define SCRIPTS "104:" ONE ", 108:u32{=0x77742e73}, 112:u32{=0x20202074}"
#define EVENTS "116:u32{=0x20202031,0x20202032,0x20202032,0x20202030}, 120:u32{=0x76652e66}, 124:u32{=0x20202074}, " \
    "128:u32{=0x76652e67}, 132:u32{=0x20202074}, 136*24/4:u32{=0x20202020}"
#define STREAM "ptr[0x60]:{0:ptr[0x200]:{" MODELS ", " PATHS ", " PROPS ", " AUDIO ", " SCRIPTS ", " EVENTS "}, " \
    "4:u32{=0xe8}, 8:ptr[0x200]:bytes, 0xc:u32{=9}, 0x10:u32{=1}, 0x18:u32{=0x1000}}"
// Models: "0" is empty, "5" has the twelve bones the props read a matrix of.
#define FILE_0 "0!:buf[0xc]:{0*3/4:i32{=0}}"
#define FILE_5 "5!:buf[0x54a]:{0:i32{=1}, 4:i32{=1}, 8:i32{=12}, 0xc*8/4:f32, 0x2c*3/2:u16{=0}, 0x32*192/4:f32, " \
    "0x332:i32{=1}, 0x336:i32{=0}, 0x33a:f32{=0.0,1.0,0.03,0.5}, 0x36a*84/4:f32}"
#define FILE_PATH "*.pr?!:buf[0xac]:{0:i32{=1,2}, 4:i32{=2}, 8*41/4:f32}"
#define FILE_MESH "x.rfb!:buf[0x3c]:{0:i32{=2}, 4:u16{=0x616d}, 6:i32{=1}, 0xa:i32{=1,1,1,1,1,1,2}, 0xe:i32{=1}, " \
    "0x12:i32{=1}, 0x16*6/4:f32, 0x2e*3/2:u16{=0}, 0x34*2/4:f32}"
#define FILE_PROP "*.p?b!:buf[0x96]:{*bytes, 0:i32{=2}, 4:u16{=0x616d}, 6*16/4:f32, 0x46:i32{=2}, " \
    "0x4a:i32[1..5], 0x4e*7/4:f32, 0x6a:i32[6..10], 0x6e*7/4:f32}"
#define FILE_AUDIO "*.aud!:buf[0x60]:{0*24/4:u32{=0x20202020}, 0:u32{=0x20352031,0x20372031,0x20352030}, " \
    "4:u32{=0x69647541}, 8:u32{=0x4d44496f}, 12:u32{=0x5f6e6961}, 16:u32{=0x656e6f4e}, " \
    "24:u32{=0x69647541,0x69647541,0x69647541,0x69647541,0x69647541,0x69647541,0x69647558}, 28:u32{=0x5344496f}, " \
    "32:u32{=0x4e5f6275}, 36:u32{=0x20656e6f}, " \
    "40:u32{=0x69647541}, 44:u32{=0x6174536f}, 48:u32{=0x5f737574}, 52:u32{=0x656e6f4e}}"
// "EVENT_TREE_INDEX 0", "NUMBER_OF_STAGES 0..2", then per stage "NUMBER_OF_STAGE_MESSAGES", "STAGE_SCRIPT", messages.
#define FILE_EVENT "*.evt!:buf[0x120]:{0*72/4:u32{=0x20202020}, " \
    "0:u32{=0x4e455645,0x4e455645,0x4e455645,0x4e455645,0x4e455645,0x4e455658}, 4:u32{=0x52545f54}, 8:u32{=0x495f4545}, " \
    "0xc:u32{=0x5845444e}, 0x10:u32{=0x4e0a3020,0x4e0a3320}, 0x14:u32{=0x45424d55}, 0x18:u32{=0x464f5f52}, " \
    "0x1c:u32{=0x4154535f}, 0x20:u32{=0x20534547}, 0x24:u32{=0x554e0a30,0x554e0a31,0x554e0a32}, 0x28:u32{=0x5245424d}, " \
    "0x2c:u32{=0x5f464f5f}, 0x30:u32{=0x47415453}, 0x34:u32{=0x454d5f45}, 0x38:u32{=0x47415353}, 0x3c:u32{=0x31205345}, " \
    "0x40:u32{=0x4154530a}, 0x44:u32{=0x535f4547}, 0x48:u32{=0x50495243}, 0x4c:u32{=0x4f4e2054}, 0x50:u32{=0x5243535f}, " \
    "0x54:u32{=0x0a545049}, 0x58:u32{=0x535f5645}, 0x5c:u32{=0x50555445}, 0x60:u32{=0x4e0a3020}, 0x64:u32{=0x45424d55}, " \
    "0x68:u32{=0x464f5f52}, 0x6c:u32{=0x4154535f}, 0x70:u32{=0x4d5f4547}, 0x74:u32{=0x41535345}, 0x78:u32{=0x20534547}, " \
    "0x7c:u32{=0x54530a30}, 0x80:u32{=0x5f454741}, 0x84:u32{=0x49524353}, 0x88:u32{=0x58205450}, 0x8c:u32{=0x2020200a}}"
#define COUNTER "ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap"
#define SLOTS "ptr[0x98]:{0*2/0x4c:u32[1..3], 0x38*2/0x4c:u32, 4:ptr[8]:{0:u32{=0x325c}}, 0x50:ptr[8]:{0:u32{=0x325c515c}}}"
#define RENDERER "ptr[0x10]:{4:ptr[0xbb0]:{4:ptr[0x10]:{8:ptr[0x10]:com=IDirect3DDevice8}, 8:u32{=2}, 0x24:" SLOTS ", " \
    "0x30:u32{=0xffffffff}, 0x3c:u32{=2}, 0x14b:u32{=0x445c3a43,0x455c3a43}, 0x14f:u32{=0x5c}, 0xb80:u32{=2}, 0xb84:u32{=2}, " \
    "0xb90:" COUNTER ", 0xb94:" COUNTER ", 0xb98:i32{=-1,0,1}, 0xb9c:i32{=-1,0,1}}, 8:ptr[0x10]:com=IDirect3DDevice8}"
GP4_IMPL(0x004fb210, FUN_004fb210,
    "thiscall(u32{=0x00a539bc}, " STREAM ", ptr[0x10]:{0:u32{=0x005c3a44,0x515c3a44}, 4:u32{=0x5c}}) -> i32; "
    "gfields={0x00a539bc:u32{=0x00a539bc}, 0x00a539c0:i32[0..2], 0x00a539c4:i32[0..2], 0x00a539c8:i32[-1..2], "
    "0x00a53a10:u32, 0x00a53aa4:" RENDERER ", 0x00a53b38:i32{=0}, 0x00a53b3c:u8{=0,1}, 0x00a53b3d:u8{=0,1}, "
    "0x00a53b3f:u8{=0,1}, 0x00a53b40:u8{=0,1}, "
    "0x007ad894:u32{=0xe,1}, 0x00aa1b54:u8{=0,1}, 0x00b1d3dc:nptr[0x20]:bytes, "
    "0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,0x40}, 0x00a05c38:u32{=0}, "
    "0x00b48ea0:u32{=0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0}}; "
    "corr={arg1*+0:const_if_zero[0x00b48ea0,0x20202030], arg1*+4:const_if_zero[0x00b48ea0,0x20202020], "
    "arg1*+8:const_if_zero[0x00b48ea0,0x20202030], arg1*+12:const_if_zero[0x00b48ea0,0x20202020]}; "
    "files={" FILE_0 ", " FILE_5 ", " FILE_MESH ", " FILE_PROP ", " FILE_PATH ", " FILE_AUDIO ", s.twt!:anim_script, "
    FILE_EVENT "}; allocfail=16#1; comfail=off; maxinsn=20000000; wall=1800; cases=300")

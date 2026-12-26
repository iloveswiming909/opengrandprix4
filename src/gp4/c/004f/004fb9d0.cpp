#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Path_004fb9d0 {
    uint8_t Unknown00[0x28];
};
struct Unknown_004fb9d0 {
    uint32_t Unknown000;
    int32_t WaveStartIndex;          // index of "ms03_wave_start" among the animations
    int32_t MjogStartIndex;          // index of "mjogflag_start" among the loops
    uint8_t Unknown00c[0x160];
    int32_t AnimationCount;          // +0x16c
    int32_t LoopCount;               // +0x170
    uint8_t Unknown174[0xf];
    uint8_t Flag183;
    uint8_t Unknown184[8];
    Path_004fb9d0* Animations;       // +0x18c
    Path_004fb9d0* Loops;            // +0x190
    uint8_t Unknown194[0x4ac];
    char** AnimationNames;           // +0x640
    char** LoopNames;                // +0x644
};
#pragma pack(pop)

typedef void*(__stdcall* GetHeapFn_004fb9d0)();
typedef void*(__stdcall* HeapAllocFn_004fb9d0)(void*, uint32_t, uint32_t);
typedef void(__stdcall* DebugStringFn_004fb9d0)(const char*);

static __forceinline void CopyPath(char* dst, const char* dir, const char* name) {
    char c;
    do {
        c = *dir++;
        *dst++ = c;
    } while (c != 0);
    dst--;
    do {
        c = *name++;
        *dst++ = c;
    } while (c != 0);
}

static __forceinline bool NameIs(const char* a, const char* b, int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

// Reads the animation and loop file names from the set file and loads each path set; when
// Flag183 is set, mirrors the sets before the "ms03_wave_start" / "mjogflag_start" entries.
// FUNCTION: GP4 0x004fb9d0
int32_t __fastcall FUN_004fb9d0(Unknown_004fb9d0* self, void* /*edx*/, int32_t stream, const char* dir) {
    char path[0x100];
    char name[0x100];

    gp4::cdecl_<0x005dd16e, int>(stream, 0x00642998, (int)&self->AnimationCount);
    const GetHeapFn_004fb9d0 getHeap = GP4_IAT(GetHeapFn_004fb9d0, 0x005f02a4);
    const HeapAllocFn_004fb9d0 heapAlloc = GP4_IAT(HeapAllocFn_004fb9d0, 0x005f02a8);
    uint32_t bytes = self->AnimationCount * 0x28;
    self->Animations = static_cast<Path_004fb9d0*>(heapAlloc(getHeap(), 0, bytes));
    bytes = self->AnimationCount << 2;
    self->AnimationNames = static_cast<char**>(heapAlloc(getHeap(), 0, bytes));

    for (int32_t i = 0; i < self->AnimationCount; i++) {
        gp4::cdecl_<0x005dd16e, int>(stream, 0x0063e910, (int)name);
        CopyPath(path, dir, name);
        char* base = gp4::stdcall_<0x004fb810, char*>(path);
        self->AnimationNames[i] = base;
        if (NameIs(base, "ms03_wave_start", 16)) {
            self->WaveStartIndex = i;
        }
        if (NameIs(base, "ms00_hipush_loop", 17) || NameIs(base, "marlopush_2loop", 16) ||
            NameIs(base, "marsidepush_1Loop", 18)) {
            GP4_IAT(DebugStringFn_004fb9d0, 0x005f0290)("Applying smoothing to action looped segment.\n");
            if (gp4::thiscall_<0x004e3cd0, int>(&self->Animations[i], path, 1, 0) != 0) {
                gp4::cdecl_<0x005db088, int>(name, "ImportAnimations: Failed to load file: %s\n", path);
                GP4_IAT(DebugStringFn_004fb9d0, 0x005f0290)(name);
                return 0x80004005;
            }
        } else {
            if (gp4::thiscall_<0x004e3cd0, int>(&self->Animations[i], path, 0, 0) != 0) {
                gp4::cdecl_<0x005db088, int>(name, "ImportAnimations: Failed to load file: %s\n", path);
                GP4_IAT(DebugStringFn_004fb9d0, 0x005f0290)(name);
                return 0x80004005;
            }
        }
    }

    gp4::cdecl_<0x005dd16e, int>(stream, 0x00642998, (int)&self->LoopCount);
    bytes = self->LoopCount * 0x28;
    self->Loops = static_cast<Path_004fb9d0*>(heapAlloc(getHeap(), 0, bytes));
    bytes = self->LoopCount << 2;
    self->LoopNames = static_cast<char**>(heapAlloc(getHeap(), 0, bytes));

    for (int32_t i = 0; i < self->LoopCount; i++) {
        gp4::cdecl_<0x005dd16e, int>(stream, 0x0063e910, (int)name);
        CopyPath(path, dir, name);
        char* base = gp4::stdcall_<0x004fb810, char*>(path);
        self->LoopNames[i] = base;
        if (NameIs(base, "mjogflag_start", 15)) {
            self->MjogStartIndex = i;
        }
        int32_t mode = i % 3;
        int result;
        if (mode == 2) {
            result = gp4::thiscall_<0x004e3cd0, int>(&self->Loops[i], path, 2, &self->Loops[i - 1]);
        } else {
            result = gp4::thiscall_<0x004e3cd0, int>(&self->Loops[i], path, mode, 0);
        }
        if (result != 0) {
            gp4::cdecl_<0x005db088, int>(name, "ImportLoops: Failed to load file: %s\n", path);
            GP4_IAT(DebugStringFn_004fb9d0, 0x005f0290)(name);
            return 0x80004005;
        }
    }

    if (self->Flag183 != 0) {
        for (int32_t i = 0; i < self->AnimationCount; i++) {
            if (i < self->WaveStartIndex) {
                gp4::thiscall_<0x004e4150, void>(&self->Animations[i]);
            }
        }
        for (int32_t i = 0; i < self->LoopCount; i++) {
            if (i < self->MjogStartIndex) {
                gp4::thiscall_<0x004e4150, void>(&self->Loops[i]);
            }
        }
    }
    return 0;
}
GP4_IMPL(0x004fb9d0, FUN_004fb9d0,
         "thiscall(ptr[0x648]:{*bytes, 4:i32{=0,1,2,5}, 8:i32{=0,1,2,5}, 0x170:i32{=0,1,2,3}, 0x183:u8{=0,1}}, "
         "ptr[0x60]:{0:ptr[0x200]:{"
         "0:u32{=0x736d2030,0x736d2031,0x736d2032,0x736d2034,0x736d2035,0x736d2035,0x736d2035}, "
         "4:u32{=0x775f3330}, 8:u32{=0x5f657661}, 12:u32{=0x72617473}, 16:u32{=0x20612e74,0x20612e74,0x20612e75}, "
         "20:u32{=0x3030736d}, 24:u32{=0x7069685f}, 28:u32{=0x5f687375}, 32:u32{=0x706f6f6c}, 36:u32{=0x6d20612e}, "
         "40:u32{=0x6f6c7261}, 44:u32{=0x68737570}, 48:u32{=0x6f6c325f}, 52:u32{=0x612e706f}, 56:u32{=0x72616d20}, "
         "60:u32{=0x65646973}, 64:u32{=0x68737570}, 68:u32{=0x6f4c315f}, 72:u32{=0x612e706f}, 76:u32{=0x6f6a6d20}, "
         "80:u32{=0x616c6667}, 84:u32{=0x74735f67}, 88:u32{=0x2e747261,0x2e747261,0x2e757261}, "
         "92:u32{=0x20302061,0x20312061,0x20322061,0x20332061,0x20342061,0x20342061}, "
         "96:u32{=0x676f6a6d}, 100:u32{=0x67616c66}, 104:u32{=0x6174735f}, 108:u32{=0x612e7472}, "
         "112:u32{=0x622e7120}, 116:u32{=0x30736d20}, 120:u32{=0x61775f33}, 124:u32{=0x735f6576}, "
         "128:u32{=0x78726174}, 132:u32{=0x7220632e}, 136:u32{=0x7a20642e}, 140:u32{=0x7a207a2e}, "
         "144:u32{=0x7a207a2e}, 148:u32{=0x7a207a2e}, 152:u32{=0x7a207a2e}, 156:u32{=0x7a207a2e}, "
         "160:u32{=0x7a207a2e}, 164:u32{=0x20207a2e}}, "
         "4:u32{=168}, 8:ptr[0x200]:bytes, 0xc:u32{=9}, 0x10:u32{=1}, 0x18:u32{=0x1000}}, "
         "ptr[0x40]:{0:u8{=0x44}, 1:u8{=0x5c}, 2:u8{=0}}) -> i32; "
         "gfields={0x00a05c28:u32{=1}, 0x0063ea60:u8{=0x71}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, "
         "0x00a03608:u32{=3}, 0x00a03612:u8{=0x44}, 0x00a03a1c:u32{=9,9,9,9,5,2,1,0}, 0x00a05c3c:u32{=0}, "
         "0x00a03a20:ptr[0x4c8]:{"
         "0x0:u32{=0x3330736d}, 0x4:u32{=0x7661775f}, 0x8:u32{=0x74735f65}, 0xc:u32{=0x2e747261}, 0x10:u32{=0x61}, 0x80:u32{=0xffffffff}, "
         "0x88:u32{=0x3030736d}, 0x8c:u32{=0x7069685f}, 0x90:u32{=0x5f687375}, 0x94:u32{=0x706f6f6c}, 0x98:u32{=0x612e}, 0x108:u32{=0xffffffff}, "
         "0x110:u32{=0x6c72616d}, 0x114:u32{=0x7375706f}, 0x118:u32{=0x6c325f68}, 0x11c:u32{=0x2e706f6f}, 0x120:u32{=0x61}, 0x190:u32{=0xffffffff}, "
         "0x198:u32{=0x7372616d}, 0x19c:u32{=0x70656469}, 0x1a0:u32{=0x5f687375}, 0x1a4:u32{=0x6f6f4c31}, 0x1a8:u32{=0x612e70}, 0x218:u32{=0xffffffff}, "
         "0x220:u32{=0x676f6a6d}, 0x224:u32{=0x67616c66}, 0x228:u32{=0x6174735f}, 0x22c:u32{=0x612e7472}, 0x2a0:u32{=0xffffffff}, "
         "0x2a8:u32{=0x622e71}, 0x328:u32{=0xffffffff}, "
         "0x330:u32{=0x642e72}, 0x3b0:u32{=0xffffffff}, "
         "0x3b8:u32{=0x7a2e7a}, 0x438:u32{=0xffffffff}, "
         "0x440:u32{=0x3330736d}, 0x444:u32{=0x7661775f}, 0x448:u32{=0x74735f65}, 0x44c:u32{=0x2e757261}, 0x450:u32{=0x61}, 0x4c0:u32{=0xffffffff}}, "
         "0x00a03a18:ptr[0x40]:{0:ptr[0x1000]:{0*1024/4:u32{=1}},4:u32{=0x1000}, 0xc:u32{=0x108}, "
         "0x10:u32{=0xffffffff}, 0x18:u32{=0x1000}}}")

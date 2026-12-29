#include <gp4/gp4.h>

#pragma pack(push, 1)
struct SkinnedModel_004fb410 {          // 0x74 bytes, see 0x004e8f70
    uint8_t Unknown00[0x74];
};
struct ModelPair_004fb410 {             // 0xe8 bytes: one model of each list
    SkinnedModel_004fb410 First;
    SkinnedModel_004fb410 Second;
};
struct TextureSlot_004fb410 {           // 0x4c bytes, see 0x00450710
    uint8_t Unknown00[0x38];
    void* Texture38;
    uint8_t Unknown3c[0x10];
};
struct TextureManager_004fb410 {
    uint8_t Unknown00[0x24];
    TextureSlot_004fb410* Slots24;
};
struct Renderer_004fb410 {
    uint8_t Unknown00[4];
    TextureManager_004fb410* Textures04;
};
struct PropSet_004fb410 {
    uint8_t Unknown000[0xe8];
    Renderer_004fb410* Renderer0e8;
    uint8_t Unknown0ec[0x88];
    int32_t ModelCount174;              // both lists together
    uint8_t Unknown178[8];
    uint8_t UseVertexShader180;
    uint8_t SplitVertices181;
    uint8_t Unknown182[2];
    uint8_t BlendNormals184;
    uint8_t Unknown185[3];
    ModelPair_004fb410* Models188;
    uint8_t Unknown18c[0x54];
    int32_t TextureCount1e0;
    int32_t* TextureIndices1e4;
    void** Textures1e8;
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef void (__stdcall* OutputDebugStringA_t)(const char* text);

static const int kFail = (int)0x80004005;   // E_FAIL
static const uint32_t kShareByName = 2;
static const uint32_t kUseDefault = 0x7fffffff;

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

static int LoadModel(PropSet_004fb410* self, SkinnedModel_004fb410* model, const char* path) {
    return gp4::thiscall_<0x004e8f70, int>(model, self->Renderer0e8, path, self->UseVertexShader180,
                                           self->SplitVertices181, self->BlendNormals184);
}

// Reads the model and texture part of a set file: two model lists of the same length (a pair of skinned models per
// entry), then the textures. Every name is relative to dir. Returns 0, or E_FAIL when a model does not load or the
// two lists differ in length.
// FUNCTION: GP4 0x004fb410
int __fastcall FUN_004fb410(PropSet_004fb410* self, void* /*edx*/, void* stream, const char* dir) {
    char path[256];
    char name[256];
    int count;
    int secondCount;

    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);

    Scan(stream, GP4_ARRAY(const char, 0x00662b44), &count);
    self->ModelCount174 = count * 2;
    self->Models188 = (ModelPair_004fb410*)heapAlloc(getProcessHeap(), 0, count * sizeof(ModelPair_004fb410));
    for (int i = 0; i < count; i++) {
        gp4::cdecl_<0x005dcc00, int>(stream);       // ftell, results unused
        Scan(stream, GP4_ARRAY(const char, 0x0063e910), name);
        gp4::cdecl_<0x005dcc00, int>(stream);
        JoinPath(path, dir, name);
        if (LoadModel(self, &self->Models188[i].First, path) != 0) {
            return kFail;
        }
    }

    Scan(stream, GP4_ARRAY(const char, 0x00662b44), &secondCount);
    if (secondCount != count) {
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x00666a88));
        return kFail;
    }
    for (int i = 0; i < count; i++) {
        Scan(stream, GP4_ARRAY(const char, 0x0063e910), name);
        JoinPath(path, dir, name);
        if (LoadModel(self, &self->Models188[i].Second, path) != 0) {
            return kFail;
        }
    }

    Scan(stream, GP4_ARRAY(const char, 0x00642998), &self->TextureCount1e0);
    self->Textures1e8 = (void**)heapAlloc(getProcessHeap(), 0, self->TextureCount1e0 * 4);
    self->TextureIndices1e4 = (int32_t*)heapAlloc(getProcessHeap(), 0, self->TextureCount1e0 * 4);
    for (int i = 0; i < self->TextureCount1e0; i++) {
        Scan(stream, GP4_ARRAY(const char, 0x0063e910), name);
        JoinPath(path, dir, name);

        // The texture is looked up by its bare name, with its own directory as the base path meanwhile.
        char* fileName = gp4::cdecl_<0x005db3d0, char*>(path, '\\') + 1;
        const char first = *fileName;
        *fileName = '\0';
        gp4::thiscall_<0x0044f5c0, void>(self->Renderer0e8->Textures04);
        gp4::thiscall_<0x0044f4f0, void>(self->Renderer0e8->Textures04, path);
        *fileName = first;
        self->TextureIndices1e4[i] = gp4::thiscall_<0x00450710, int32_t>(
            self->Renderer0e8->Textures04, fileName, kShareByName, kUseDefault, kUseDefault, 0, 0, 0);
        const int32_t index = self->TextureIndices1e4[i];
        self->Textures1e8[i] = index == -1 ? nullptr : self->Renderer0e8->Textures04->Slots24[index].Texture38;
        gp4::thiscall_<0x0044f5e0, void>(self->Renderer0e8->Textures04);
    }
    return 0;
}
// Every token of the stream is one digit, so that it is a valid count, model file and texture name wherever the
// reader stands. The texture slots hold every name the reader can ask for (in use, so none is loaded from a file).
// The model files are those of 0x004e8f70.
#define W "f32{=0.0,1.0,0.03,0.5}"
#define SOFT "f32{=0.0,0.03,0.5}"
#define FILE_A "0!:buf[0xc]:{0*3/4:i32{=0}}"
#define FILE_B "1!:buf[0xa6]:{*bytes, 0*3/4:i32{=1}, 0xc*8/4:f32, 0x2c*3/2:u16{=0}, 0x32*16/4:f32, 0x72:i32{=1}, " \
    "0x76:i32{=0}, 0x7a:" W ", 0xa2:i32{=0}}"
#define FILE_C "2!:buf[0x17c]:{*bytes, 0:i32{=3}, 4:i32{=2}, 8:i32{=2}, 0xc*24/4:f32, 0x6c*6/2:u16[0..2], " \
    "0x78*32/4:f32, 0xf8:i32{=2}, 0xfc:i32{=0}, 0x100:" W ", 0x104:i32{=1}, 0x108:" W ", 0x10c:i32{=2}, " \
    "0x110:i32{=2}, 0x114:" W ", 0x118:i32[0..1], 0x11c:" SOFT ", 0x160:i32{=0}, 0x16c:i32{=3}}"
#define FILE_D "3!:buf[0x1ce]:{*bytes, 0:i32{=2}, 4:i32{=3}, 8:i32{=3}, 0xc*16/4:f32, 0x4c*9/2:u16[0..1], " \
    "0x5e*48/4:f32, 0x11e:i32{=1}, 0x122:i32{=0}, 0x126:" W ", 0x12a:i32{=0}, 0x12e:i32{=3}, 0x132:i32{=1}, " \
    "0x136:" W ", 0x13a:i32{=0}, 0x13e:" SOFT ", 0x142:i32{=1}, 0x146:" SOFT ", 0x1a6:i32{=2}, 0x1ba:i32{=0,-1}, " \
    "0x1c6:i32{=1}}"
#define COUNTER "ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap"
#define SLOTS "ptr[0x260]:{0*8/0x4c:u32[1..3], 0x38*8/0x4c:u32, " \
    "4:ptr[8]:{0:u32{=0x305c}}, 0x50:ptr[8]:{0:u32{=0x315c}}, 0x9c:ptr[8]:{0:u32{=0x325c}}, " \
    "0xe8:ptr[8]:{0:u32{=0x335c}}, 0x134:ptr[8]:{0:u32{=0x305c515c,0x305c715c}}, 0x180:ptr[8]:{0:u32{=0x315c515c}}, " \
    "0x1cc:ptr[8]:{0:u32{=0x325c515c}}, 0x218:ptr[8]:{0:u32{=0x335c515c}}}"
GP4_IMPL(0x004fb410, FUN_004fb410,
    "thiscall(ptr[0x200]:{*bytes, 0x180:u8{=0,1}, 0x181:u8{=0,1}, 0x184:u8{=0,1}, "
    "0xe8:ptr[8]:{4:ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 8:u32{=8}, 0x24:" SLOTS ", "
    "0x30:u32{=0xffffffff}, 0x3c:u32{=8}, 0x14b:u32{=0x445c3a43,0x455c3a43}, 0x14f:u32{=0x5c}, "
    "0xb80:u32{=2}, 0xb84:u32{=2}, "
    "0xb90:" COUNTER ", 0xb94:" COUNTER ", 0xb98:i32{=-1,0,1}, 0xb9c:i32{=-1,0,1}}}}, "
    "ptr[0x60]:{0:ptr[0x200]:{0*128/2:u8{=0x30,0x31,0x31,0x32,0x32,0x33}, 1*128/2:u8{=0x20}}, 4:u32{=0x100}, "
    "8:ptr[0x200]:bytes, 0xc:u32{=9}, 0x10:u32{=1}, 0x18:u32{=0x1000}}, "
    "ptr[0x10]:{0:u32{=0x005c3a44,0x515c3a44}, 4:u32{=0x5c}}) -> i32; "
    "gfields={0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,0x20}, 0x00a05c38:u32{=0}}; "
    "files={" FILE_A ", " FILE_B ", " FILE_C ", " FILE_D "}; cases=400")

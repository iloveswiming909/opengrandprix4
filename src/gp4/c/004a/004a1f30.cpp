#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::ext_f32;
using gp4::x87::fcom;

const int kFaceCount = 6;
const int kLineSize = 0x80;
const int32_t kDefault = 0x7fffffff;      // "use the manager's default" for GetTextureIndex
const int32_t kFormatA8R8G8B8 = 0x15;
const int32_t kFormatX8R8G8B8 = 0x16;
const int32_t kFormatDXT1 = 0x31545844;
const int32_t kFormatDXT5 = 0x35545844;
const int32_t kFromFile = 2;
const int32_t kCubeMap = 0x100;

#pragma pack(push, 1)
// One texture slot of the texture manager, 0x4c bytes.
struct TextureSlot_004a1f30 {
    uint8_t Unknown00[0x18];
    int32_t Width18;
    int32_t Height1c;
    uint8_t Unknown20[0x2c];
};
struct TextureManager_004a1f30 {
    uint8_t Unknown00[0x24];
    TextureSlot_004a1f30* Slots24;
    uint8_t Unknown28[0x42f];
    char NamePrefix457[0x80];
    char Extension4d7[0x415];
    uint8_t SingleLevel8ec;               // set while textures without mipmaps are created
};
struct RenderContext_004a1f30 {
    uint8_t Unknown00[4];
    TextureManager_004a1f30* Textures04;
};
// The textures derived from one environment map, 0x3c bytes.
struct EnvironmentMap_004a1f30 {
    int32_t DiffuseCube00;                // cube map of the diffuse light, -1 without cube maps
    int32_t HighlightCube04;              // cube map of the highlight, -1 unless the default one is used
    int32_t Environment08;                // the picture read from the file
    int32_t FaceCopies0c[kFaceCount];     // unlit copies, -1 when not kept
    float LightX24;
    float LightY28;
    float LightZ2c;
    int32_t AmbientColour30;
    int32_t DiffuseColour34;
    int32_t HighlightColour38;
};
struct Position_004a1f30 { int32_t Values[3]; };
struct Shader_004a1f30 {
    uint8_t Unknown00[0xb0];
    int32_t HighlightCubeB0;
};
struct Light_004a1f30 { float X, Y, Z, Scale; };
#pragma pack(pop)

#define g_bUseCubeMaps GP4_GLOBAL(uint8_t, 0x00a4d5e8)
#define g_nDynamicMaps GP4_GLOBAL(uint32_t, 0x00a66490)
#define g_pContext GP4_GLOBAL(RenderContext_004a1f30*, 0x00a58b20)
#define g_nPositions GP4_GLOBAL(int32_t, 0x00a58b24)
#define g_nEnvironments GP4_GLOBAL(int32_t, 0x00a58b28)
#define g_nSphereMap GP4_GLOBAL(int32_t, 0x00a58450)
#define g_szEnvironmentFile GP4_ARRAY(const char, 0x00a58458)
#define g_aPositions GP4_ARRAY(Position_004a1f30, 0x00a58380)
#define g_aEnvironments GP4_ARRAY(EnvironmentMap_004a1f30, 0x00a57fc0)
#define g_Default GP4_GLOBAL(EnvironmentMap_004a1f30, 0x00a58ad4)
#define g_szTexturePrefix GP4_ARRAY(const char, 0x009fb2d4)
#define DAT_009fa964 GP4_GLOBAL(int32_t, 0x009fa964)
#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)   // 0.0
#define DAT_0064b240 GP4_GLOBAL(float, 0x0064b240)   // default light direction
#define DAT_0064b244 GP4_GLOBAL(float, 0x0064b244)
#define DAT_0064b24c GP4_GLOBAL(float, 0x0064b24c)
#define g_bKeepCopies GP4_GLOBAL(uint8_t, 0x0064b24c)
#define DAT_0064b250 GP4_GLOBAL(int32_t, 0x0064b250)   // default ambient, diffuse and highlight colours
#define DAT_0064b254 GP4_GLOBAL(int32_t, 0x0064b254)
#define DAT_0064b258 GP4_GLOBAL(uint32_t, 0x0064b258)
#define DAT_0064b25c GP4_GLOBAL(float, 0x0064b25c)
#define DAT_0064b260 GP4_GLOBAL(float, 0x0064b260)
#define DAT_0064b264 GP4_GLOBAL(float, 0x0064b264)
#define DAT_0064b268 GP4_GLOBAL(float, 0x0064b268)
#define DAT_0064b26c GP4_GLOBAL(float, 0x0064b26c)
#define DAT_0064b270 GP4_GLOBAL(float, 0x0064b270)
#define DAT_0064b274 GP4_GLOBAL(float, 0x0064b274)
#define DAT_0064b278 GP4_GLOBAL(float, 0x0064b278)
#define DAT_0064b27c GP4_GLOBAL(float, 0x0064b27c)
#define DAT_0064b280 GP4_GLOBAL(float, 0x0064b280)
#define DAT_0064b284 GP4_GLOBAL(float, 0x0064b284)
#define DAT_0064b288 GP4_GLOBAL(float, 0x0064b288)
#define DAT_0064b28c GP4_GLOBAL(float, 0x0064b28c)
#define DAT_0064b290 GP4_GLOBAL(float, 0x0064b290)
#define DAT_0064b2a4 GP4_GLOBAL(float, 0x0064b2a4)

static __forceinline int32_t GetTexture(TextureManager_004a1f30* textures, const char* name, int32_t flags,
                                        int32_t format, int32_t width, int32_t height) {
    return gp4::thiscall_<0x00450710, int32_t>(textures, name, flags, format, kDefault, 0, width, height);
}

static __forceinline TextureSlot_004a1f30* FindSlot(TextureManager_004a1f30* textures, int32_t index) {
    return index == -1 ? nullptr : &textures->Slots24[index];
}

static __forceinline void Compress(TextureManager_004a1f30* textures, int32_t index, int32_t format) {
    gp4::thiscall_<0x00451970, int32_t>(textures, index, format);   // ResizeAndRebuildTextureSlot
}

static __forceinline void Modulate(TextureManager_004a1f30* textures, int32_t index, float scale) {
    gp4::thiscall_<0x004515f0, int32_t>(textures, index, scale, scale, scale, scale);
}

// Adds the light's highlight to every face of a cube map; `copies` receives the unlit faces' sources.
static __forceinline void LightCube(TextureSlot_004a1f30* slot, const float* light, uint32_t colour,
                                    TextureSlot_004a1f30** copies) {
    gp4::thiscall_<0x00461b30, void>(slot, light, colour, DAT_0064b274, 1.0f, DAT_0064b278, DAT_0064b27c,
                                     DAT_0064b280, g_pContext, 1, copies);
}

// The same for a sphere map.
static __forceinline void LightSphere(TextureSlot_004a1f30* slot, const float* light, uint32_t colour,
                                      TextureSlot_004a1f30** copies) {
    gp4::thiscall_<0x00462b10, void>(slot, light, colour, DAT_0064b274, 1.0f, DAT_0064b278, DAT_0064b27c,
                                     DAT_0064b280, g_pContext, 1, copies);
}

static __forceinline void FillDiffuseCube(TextureSlot_004a1f30* slot, const float* light, int32_t diffuse,
                                          int32_t ambient) {
    gp4::thiscall_<0x004623a0, int32_t>(slot, light, diffuse, ambient, DAT_0064b25c, DAT_0064b260, DAT_0064b264,
                                        DAT_0064b26c, DAT_0064b270, DAT_0064b268, g_pContext, 0);
}

static __forceinline bool IsZero(float value) {
    return (fcom(ext_f32(value), ext_f32(DAT_005f0420)) & 0x4400) == 0x4000;
}

// Builds the default environment (EnvFace) and the textures lit from the default light.
static __forceinline void BuildDefault(TextureManager_004a1f30* textures, const Light_004a1f30& light,
                                       uint8_t keepCopies) {
    TextureSlot_004a1f30* copies[kFaceCount];
    const uint32_t highlight = DAT_0064b258;
    const int32_t diffuse = DAT_0064b254;
    const int32_t ambient = DAT_0064b250;

    g_Default.Environment08 = GetTexture(textures, GP4_ARRAY(const char, 0x0064aa98),   // "EnvFace%s.tga"
                                         g_bUseCubeMaps != 0 ? kCubeMap | kFromFile : kFromFile, kFormatX8R8G8B8, 0, 0);
    if (g_Default.Environment08 != -1) {
        Modulate(textures, g_Default.Environment08, light.Scale);
    }
    const int32_t width = FindSlot(textures, g_Default.Environment08)->Width18;
    const int32_t height = FindSlot(textures, g_Default.Environment08)->Height1c;
    TextureSlot_004a1f30** kept = nullptr;

    if (g_bUseCubeMaps != 0) {
        if (keepCopies != 0) {
            for (int face = 0; face < kFaceCount; face++) {
                const int32_t copy = GetTexture(textures, nullptr, kFromFile, kFormatA8R8G8B8, width, height);
                g_Default.FaceCopies0c[face] = copy;
                copies[face] = FindSlot(textures, copy);
            }
            kept = copies;
        } else {
            for (int face = 0; face < kFaceCount; face++) {
                g_Default.FaceCopies0c[face] = -1;
            }
        }
        if (g_Default.Environment08 != -1) {
            LightCube(FindSlot(textures, g_Default.Environment08), &light.X, highlight, kept);
        }
        g_Default.HighlightCube04 =
            GetTexture(textures, nullptr, kCubeMap | kFromFile, kFormatDXT5, 0x80, 0x80);
        g_Default.DiffuseCube00 =
            GetTexture(textures, nullptr, kCubeMap | kFromFile, kFormatDXT5, 0x100, 0x100);
        if (g_Default.HighlightCube04 != -1) {
            uint32_t colour = highlight;
            if (DAT_009fa964 == 0) {
                colour = (colour >> 1) & 0x7f7f7f7f;
            }
            gp4::thiscall_<0x00461b30, void>(FindSlot(textures, g_Default.HighlightCube04), &light.X, colour,
                                             DAT_0064b284, 1.0f, DAT_0064b288, DAT_0064b28c, DAT_0064b290, g_pContext,
                                             0, 0);
        }
        if (g_Default.DiffuseCube00 != -1) {
            FillDiffuseCube(FindSlot(textures, g_Default.DiffuseCube00), &light.X, diffuse, ambient);
        }
        Shader_004a1f30* shader = gp4::cdecl_<0x0045ee70, Shader_004a1f30*>(0xe);   // GetShader
        if (g_bUseCubeMaps != 0) {
            shader->HighlightCubeB0 = g_Default.HighlightCube04;
        } else {
            shader->HighlightCubeB0 = -1;
        }
    } else {
        if (keepCopies != 0) {
            const int32_t copy = GetTexture(textures, nullptr, kFromFile, kFormatA8R8G8B8, width, height);
            g_Default.FaceCopies0c[0] = copy;
            copies[0] = FindSlot(textures, copy);
            for (int face = 1; face < kFaceCount; face++) {
                g_Default.FaceCopies0c[face] = -1;
            }
            kept = copies;
        } else {
            for (int face = 0; face < kFaceCount; face++) {
                g_Default.FaceCopies0c[face] = -1;
            }
        }
        if (g_Default.Environment08 != -1) {
            LightSphere(FindSlot(textures, g_Default.Environment08), &light.X, highlight, kept);
        }
        g_Default.HighlightCube04 = -1;
        g_Default.DiffuseCube00 = -1;
    }

    Compress(textures, g_Default.Environment08, kFormatDXT5);
    for (int face = 0; face < kFaceCount; face++) {
        if (g_Default.FaceCopies0c[face] != -1) {
            Compress(textures, g_Default.FaceCopies0c[face], kFormatDXT5);
        }
    }
}

// Reads one "name x y z ambient diffuse highlight" line and builds the textures of that environment.
static __forceinline void AddEnvironment(TextureManager_004a1f30* textures, char* line, const Light_004a1f30& light,
                                         uint8_t keepCopies) {
    TextureSlot_004a1f30* copies[kFaceCount];
    char name[kLineSize];
    float direction[3];
    int32_t ambient;
    int32_t diffuse;
    int32_t highlight;

    char* comment = gp4::cdecl_<0x005db7d0, char*>(line, ';');   // strchr
    if (comment != nullptr) {
        *comment = '\0';
    }
    direction[0] = 0.0f;
    direction[1] = 0.0f;
    direction[2] = 0.0f;
    ambient = 0;
    diffuse = 0;
    highlight = 0;
    name[0] = '\0';
    gp4::cdecl_<0x005dd8ba, int>(line, GP4_ARRAY(const char, 0x0064aa70),   // sscanf "%s %f %f %f %i %i %i"
                                 name, &direction[0], &direction[1], &direction[2], &ambient, &diffuse, &highlight);

    EnvironmentMap_004a1f30* map = &g_aEnvironments[g_nEnvironments];
    map->LightX24 = direction[0];
    map->LightY28 = direction[1];
    map->LightZ2c = direction[2];
    map->AmbientColour30 = ambient;
    map->DiffuseColour34 = diffuse;
    map->HighlightColour38 = highlight;
    const int32_t environment =
        GetTexture(textures, name, g_bUseCubeMaps != 0 ? kCubeMap | kFromFile : kFromFile, kFormatX8R8G8B8, 0, 0);
    map->Environment08 = environment;
    if (environment != -1) {
        Modulate(textures, environment, light.Scale);
    }
    map = &g_aEnvironments[g_nEnvironments];
    const int32_t width = FindSlot(textures, map->Environment08)->Width18;
    const int32_t height = FindSlot(textures, map->Environment08)->Height1c;
    for (int face = 0; face < kFaceCount; face++) {
        map->FaceCopies0c[face] = g_Default.FaceCopies0c[face];
    }
    map->HighlightCube04 = g_Default.HighlightCube04;
    map->DiffuseCube00 = g_Default.DiffuseCube00;

    if (IsZero(direction[0]) && IsZero(direction[1]) && IsZero(direction[2])) {
        // No light given: the default light and the default textures.
        TextureSlot_004a1f30* slot = FindSlot(textures, map->Environment08);
        if (g_bUseCubeMaps != 0) {
            LightCube(slot, &light.X, DAT_0064b258, nullptr);
        } else {
            LightSphere(slot, &light.X, DAT_0064b258, nullptr);
        }
    } else {
        TextureSlot_004a1f30** kept = nullptr;
        map->HighlightCube04 = -1;
        if (g_bUseCubeMaps != 0) {
            if (keepCopies != 0) {
                for (int face = 0; face < kFaceCount; face++) {
                    const int32_t copy = GetTexture(textures, nullptr, kFromFile, kFormatA8R8G8B8, width, height);
                    g_aEnvironments[g_nEnvironments].FaceCopies0c[face] = copy;
                    copies[face] = FindSlot(textures, copy);
                }
                kept = copies;
            }
            const int32_t lit = g_aEnvironments[g_nEnvironments].Environment08;
            if (lit != -1) {
                LightCube(FindSlot(textures, lit), direction, highlight, kept);
            }
            const int32_t cube = GetTexture(textures, nullptr, kCubeMap | kFromFile, kFormatDXT5, 0x80, 0x80);
            g_aEnvironments[g_nEnvironments].DiffuseCube00 = cube;
            if (cube != -1) {
                FillDiffuseCube(FindSlot(textures, cube), direction, diffuse, ambient);
            }
        } else {
            if (keepCopies != 0) {
                const int32_t copy = GetTexture(textures, nullptr, kFromFile, kFormatA8R8G8B8, width, height);
                g_aEnvironments[g_nEnvironments].FaceCopies0c[0] = copy;
                copies[0] = FindSlot(textures, copy);
                kept = copies;
            }
            const int32_t lit = g_aEnvironments[g_nEnvironments].Environment08;
            if (lit != -1) {
                LightSphere(FindSlot(textures, lit), direction, highlight, kept);
            }
            g_aEnvironments[g_nEnvironments].DiffuseCube00 = -1;
        }
    }

    Compress(textures, g_aEnvironments[g_nEnvironments].Environment08, kFormatDXT1);
    for (int face = 0; face < kFaceCount; face++) {
        const int32_t copy = g_aEnvironments[g_nEnvironments].FaceCopies0c[face];
        if (copy != g_Default.FaceCopies0c[face]) {
            Compress(textures, copy, kFormatDXT1);
        }
    }
    g_nEnvironments = g_nEnvironments + 1;
}

static __forceinline void CopyString(char* to, const char* from) {
    char c;
    do {
        c = *from++;
        *to++ = c;
    } while (c != '\0');
}

// Loads the track's environment maps: the sphere map, the default environment and, from the text file named at
// 0x00a58458, one environment per "env..." line and one position per line that starts with a digit.
// FUNCTION: GP4 0x004a1f30
void __cdecl FUN_004a1f30() {
    if (g_bUseCubeMaps == 0) {
        g_nDynamicMaps = 0;
    }
    TextureManager_004a1f30* textures = g_pContext->Textures04;
    const uint8_t savedSingleLevel = textures->SingleLevel8ec;
    textures->SingleLevel8ec = 1;
    g_nSphereMap = GetTexture(textures, nullptr, kFromFile, kFormatX8R8G8B8, 0x100, 0x100);
    if (g_nSphereMap != -1) {
        gp4::thiscall_<0x00463160, int32_t>(&textures->Slots24[g_nSphereMap], g_pContext);   // Texture_FillSphereMap
    }
    gp4::thiscall_<0x0044f5c0, void>(textures);                        // BackupTextureBasePath
    textures->SingleLevel8ec = 1;
    gp4::thiscall_<0x0044f4f0, int32_t>(textures, g_szEnvironmentFile);   // SetTextureBasePath
    const uint8_t keepCopies = g_bKeepCopies;
    gp4::thiscall_<0x0044f450, void>(textures);
    CopyString(textures->NamePrefix457, g_szTexturePrefix);
    CopyString(textures->Extension4d7, GP4_ARRAY(const char, 0x0064aaa8));   // "TGA"

    // The original reads the flag's own dword as the direction's third component.
    Light_004a1f30 light;
    light.X = DAT_0064b240;
    light.Y = DAT_0064b244;
    light.Z = DAT_0064b24c;
    light.Scale = DAT_0064b2a4;
    BuildDefault(textures, light, keepCopies);

    g_nPositions = 0;
    g_nEnvironments = 0;
    void* file = gp4::stdcall_<0x0046b1a0, void*>(g_szEnvironmentFile, GP4_ARRAY(const char, 0x00642dd0));
    if (file != nullptr) {
        while (gp4::stdcall_<0x0046b310, int32_t>(file) == 0) {
            char line[kLineSize];
            if (gp4::cdecl_<0x005dd315, char*>(line, kLineSize, file) == nullptr) {   // fgets
                break;
            }
            gp4::cdecl_<0x004aa2c0, int32_t>();   // D3D_DrawLoadProgress
            if (gp4::cdecl_<0x005eb150, int>(line, GP4_ARRAY(const char, 0x0064aa94), 3) == 0) {   // "env"
                AddEnvironment(textures, line, light, keepCopies);
            } else if (line[0] != '\0' && line[0] >= '0' && line[0] < '9' + 1) {
                int32_t* position = g_aPositions[g_nPositions].Values;
                gp4::cdecl_<0x005dd8ba, int>(line, GP4_ARRAY(const char, 0x0064aa88),   // sscanf "%d %d %d"
                                             &position[0], &position[1], &position[2]);
                g_nPositions = g_nPositions + 1;
            }
        }
        gp4::stdcall_<0x0046b280, int32_t>(file);   // File_CloseWadOrDisk
    }
    gp4::thiscall_<0x0044f5e0, void>(textures);     // RestoreTextureBasePath
    gp4::thiscall_<0x0044f4a0, void>(textures);
    textures->SingleLevel8ec = savedSingleLevel;
}

// Inputs. The archive (0x00a03a18) holds the text: a position line, a line that is empty or a lone NUL, two "envface%s"
// lines (light given or not, with a comment) and a last position line without a newline. The picture is already loaded
// in the manager's slots (each use drops the slot's name), as 2D textures in 0..5 and as cube textures in 6..11, under
// the two directories the emulated current directory yields for an empty path ("\Games\" and "\") and with the name
// prefix "x" of 0x009fb2d4. The 2D slots' name ends at the flag byte 0x00a4d5e8, so it only matches when the flag is 0:
// the cube textures are found with cube maps on and the 2D ones with cube maps off, as in the game. The manager's device
// forwards to g_pD3DDevice through small stubs given as code dwords; CreateTexture and CreateCubeTexture pass 4 x 4
// pixels on, because the callees sweep every pixel of the 0x80 and 0x100 pixel maps (the requested sizes stay visible in
// the slots). The branches for a texture index of -1 are not covered: GetTextureIndex always returns a slot here, and the
// original dereferences a null slot when the picture is missing.
GP4_IMPL(0x004a1f30, FUN_004a1f30,
         "cdecl() -> void; "
         "gfields={0x00a4d5d3:u8{=0x5c}, 0x00a4d5d4:u32{=0x656d6147}, 0x00a4d5d8:u32{=0x45785c73},0x00a4d5dc:u32{=0x6146766e}, 0x00a4d5e0:u32{=0x73256563}, 0x00a4d5e4:u32{=0x4147542e}, "
         "0x00a4d5e8:u8{=0,1}, 0x00a4d5e9:u8{=0},0x00a66490:u32{=0,3}, 0x009fb2d4:u8{=0x78}, 0x009fb2d5:u8{=0},0x009fa964:u32{=0,1}, "
         "0x00a58458*8/1:u8{=0}, 0x00a6c0fc:ptr[16]:com=IDirect3DDevice8, "
         "0x00a58b20:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8, 4:ptr[0x940]:{"
         "4:ptr[0x10]:{8:ptr[0x10]:{0:ptr[0x200]:{"
         "4:ptr[0x18]:{0:u32{=0xa6c0fca1}, 4:u32{=0x24448900}, 8:u32{=0xff008b04}, 0xc:u32{=0x000004a0}, 0x10:u32{=0xcccccc00}}, "
         "8:ptr[0x18]:{0:u32{=0xa6c0fca1}, 4:u32{=0x24448900}, 8:u32{=0xff008b04}, 0xc:u32{=0x000008a0}, 0x10:u32{=0xcccccc00}}, "
         "0x18:ptr[0x18]:{0:u32{=0xa6c0fca1}, 4:u32{=0x24448900}, 8:u32{=0xff008b04}, 0xc:u32{=0x000018a0}, 0x10:u32{=0xcccccc00}}, "
         "0x1c:ptr[0x18]:{0:u32{=0xa6c0fca1}, 4:u32{=0x24448900}, 8:u32{=0xff008b04}, 0xc:u32{=0x00001ca0}, 0x10:u32{=0xcccccc00}}, "
         "0x20:ptr[0x18]:{0:u32{=0xa6c0fca1}, 4:u32{=0x24448900}, 8:u32{=0xff008b04}, 0xc:u32{=0x000020a0}, 0x10:u32{=0xcccccc00}}, "
         "0x24:ptr[0x18]:{0:u32{=0xa6c0fca1}, 4:u32{=0x24448900}, 8:u32{=0xff008b04}, 0xc:u32{=0x000024a0}, 0x10:u32{=0xcccccc00}}, "
         "0x50:ptr[0x28]:{0:u32{=0xa6c0fca1}, 4:u32{=0x24448900}, 8:u32{=0x2444c704}, 0xc:u32{=0x00000408}, 0x10:u32{=0x2444c700}, 0x14:u32{=0x0000040c}, 0x18:u32{=0xff008b00}, 0x1c:u32{=0x000050a0}, 0x20:u32{=0xcccccc00}}, "
         "0x58:ptr[0x20]:{0:u32{=0xa6c0fca1}, 4:u32{=0x24448900}, 8:u32{=0x2444c704}, 0xc:u32{=0x00000408}, 0x10:u32{=0xff008b00}, 0x14:u32{=0x000058a0}, 0x18:u32{=0xcccccc00}}, "
         "0x6c:ptr[0x18]:{0:u32{=0xa6c0fca1}, 4:u32{=0x24448900}, 8:u32{=0xff008b04}, 0xc:u32{=0x00006ca0}, 0x10:u32{=0xcccccc00}}, "
         "0x70:ptr[0x18]:{0:u32{=0xa6c0fca1}, 4:u32{=0x24448900}, 8:u32{=0xff008b04}, 0xc:u32{=0x000070a0}, 0x10:u32{=0xcccccc00}}}}}, "
         "8:u32{=12}, 0x24:ptr[0x1300]:{0*12/0x4c:u32{=1}, 8*12/0x4c:u8{=1}, 0xc*12/0x4c:u32{=0x16}, 0x10*12/0x4c:u32{=1}, 0x14*12/0x4c:u32{=0x15}, "
         "0x18*12/0x4c:u32{=4,8}, 0x1c*12/0x4c:u32{=4,8}, 0x34*12/0x4c:u8{=0xff}, 4*3/0x98:u32{=0x00a4d5d3}, 0x50*3/0x98:u32{=0x00a4d5d9}, "
         "0x1cc*3/0x98:ptr[0x20]:{0:u32{=0x6d61475c}, 4:u32{=0x785c7365}, 8:u32{=0x46766e45}, 0xc:u32{=0x25656361}, 0x10:u32{=0x47542e73}, 0x14:u32{=0x41}}, "
         "0x218*3/0x98:ptr[0x20]:{0:u32{=0x6e45785c}, 4:u32{=0x63614676}, 8:u32{=0x2e732565}, 0xc:u32{=0x00414754}}, "
         "0x28*6/0x4c:u32{=2}, 0x1f0*6/0x4c:u32{=0x102}, "
         "0x38*6/0x4c:ptr[16]:com=IDirect3DTexture8{w=4,h=4,levels=1,fmt=21}, "
         "0x200*6/0x4c:ptr[16]:com=IDirect3DCubeTexture8{w=4,h=4,levels=1,fmt=21}}, "
         "0x30:u32{=0xffffffff}, 0x3c:u32{=64}, 0x14b:u8{=0}, 0x457:u8{=0,0x41}, 0x4d7:u8{=0,0x42}, 0x8e8:u32{=0,1}, 0x8ec:u8{=0,1}, "
         "0x8f0:u32{=0x16}, 0x8f4:u32{=1}}}, "
         "0x009fb430:ptr[0x100]:bytes, 0x00a60718:u32{=1}, 0x00a64c5c:u32{=0}, "
         "0x0064b240:f32{=1.0,-0.5}, 0x0064b244:f32{=-1.0,0.5}, 0x0064b24c:u32{=0x3f000000,0x3f000001}, "
         "0x0064b250*3/4:u32, 0x0064b25c:f32{=0.5,1.0,0.0}, 0x0064b260:f32{=1.2,2.0,0.5}, 0x0064b264:f32{=0.7,0.0,1.0}, "
         "0x0064b268:f32{=0.0,-1.0,0.5}, 0x0064b26c:f32{=0.8,0.0,2.0}, 0x0064b270:f32{=0.2,0.0,1.0}, "
         "0x0064b274*2/0x10:f32{=0.5,1.0,2.0,8.0}, 0x0064b278*2/0x10:f32{=0.0,0.25,0.5,0.9}, 0x0064b27c*2/0x10:f32{=0.5,2.0,4.0}, "
         "0x0064b280*2/0x10:f32{=0.25,1.0,3.0}, 0x0064b2a4:f32{=0.4,1.0,1.5}, "
         "0x00a05c28:u32{=1,1,1,1,1,0}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c3c:u32{=0}, "
         "0x00a03608:u32{=3}, 0x00a03612:u8{=0x7a}, 0x00a03a1c:u32{=1}, "
         "0x00a03a20:ptr[0x100]:{0:u8{=0}, 0x80:u32{=0xffffffff}, 0x84:u32{=0x200,0x200,0x200,0x200,0x200,0}}, "
         "0x00a03a18:ptr[0x40]:{0:ptr[0x200]:{0:u32{=0x362d2035}, 4:u32{=0x0a0a3720}, 8:u32{=0x766e650a}, 0xc:u32{=0x65636166}, "
         "0x10:u32{=0x30207325}, 0x14:u32{=0x30203020}, 0x18:u32{=0x32203120}, 0x1c:u32{=0x633b3320}, 0x20:u32{=0x766e650a}, "
         "0x24:u32{=0x65636166}, 0x28:u32{=0x31207325}, 0x2c:u32{=0x20352e20}, 0x30:u32{=0x3720322d}, 0x34:u32{=0x30303030}, "
         "0x38:u32{=0x35353220}, 0x3c:u32{=0x0a393920}, 0x40:u32{=0x20382037}, 0x44:u32{=0x39}, "
         "0:u8{=0x30,0x35,0x39,0x3a,0x2f}, 7:u8{=0x0a,0}, 0x13:u8{=0x30,0x30,0x30,0x31}, 0x15:u8{=0x30,0x30,0x32}, "
         "0x17:u8{=0x30,0x30,0x33}, 0x19:u8{=0x31,0x34}, 0x1e:u8{=0x3b,0x20}, 0x2b:u8{=0x30,0x31,0x32}}, "
         "4:u32{=0x45}, 0xc:u32{=0x108}, 0x10:u32{=0xffffffff}, 0x18:u32{=0x1000}}}; "
         "maxinsn=200000000; wall=3600; comfail=off")

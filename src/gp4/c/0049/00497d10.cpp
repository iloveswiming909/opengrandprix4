#include <gp4/gp4.h>
#include <gp4/d3d8.h>

namespace {

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
struct D3DEngine_00497d10 {
    uint8_t Unknown00[4];
    void* ResourceManager04;            // owner of the texture, mesh and buffer tables
    IDirect3DDevice8* Device08;
};
// Render target holder freed by 0x0045bcc0.
struct TextureHolder_00497d10 {
    void* Owner00;
    int32_t TextureIndex04;             // -1 = none
    void* Surface08;
};
struct DiagnosticsBlock_00497d10 {
    uint32_t Values[0x15a];             // 0x2a..0x2b and 0x4b..0x4c are printed as deltas
};
#pragma pack(pop)

// Slot 0 of every renderer object with a vtable: the scalar deleting destructor.
typedef void(__fastcall* DeletingDtor_t)(void* self, void* /*edx*/, int flags);

inline void DeleteObject(void* object) {
    (*reinterpret_cast<DeletingDtor_t**>(object))[0](object, nullptr, 1);
}

__declspec(noinline) void FreeBlock(void* block) {
    GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, block);
}

}  // namespace

#define g_pD3DEngine GP4_GLOBAL(D3DEngine_00497d10*, 0x00a4dc28)
#define g_pInputDevice GP4_GLOBAL(void*, 0x00a4f5a0)
#define g_pDiagnostics GP4_GLOBAL(DiagnosticsBlock_00497d10*, 0x00a53a5c)
#define g_EndDiagnostics GP4_GLOBAL(DiagnosticsBlock_00497d10, 0x00a4fd60)
#define g_bEnvTexturesLoaded GP4_GLOBAL(uint8_t, 0x00a539cc)
#define g_pEnvTarget GP4_GLOBAL(TextureHolder_00497d10*, 0x00a53a50)
#define g_pTargetA GP4_GLOBAL(TextureHolder_00497d10*, 0x00a53a74)
#define g_pTargetB GP4_GLOBAL(TextureHolder_00497d10*, 0x00a53a78)
#define g_pHazeManager GP4_GLOBAL(void*, 0x00a53a7c)
#define g_pWeatherManager GP4_GLOBAL(void*, 0x00a53348)
#define g_pSkyDome GP4_GLOBAL(void*, 0x00a53980)
#define g_pSkyText GP4_GLOBAL(void*, 0x00a502c8)
#define g_pVdu GP4_GLOBAL(void*, 0x00a53a58)
#define g_reflectedScene GP4_GLOBAL(void*, 0x00a519e8)
#define g_pCrowdManager GP4_GLOBAL(void*, 0x00a4f558)
#define g_pFlagManager GP4_GLOBAL(void*, 0x00a4f5a8)
#define g_pLcd GP4_GLOBAL(void*, 0x00a53358)
#define g_renderTextureManager GP4_GLOBAL(void*, 0x00a51f9c)
#define cockpitPointer GP4_GLOBAL(void*, 0x00a4fcc8)
#define g_pTVManager GP4_GLOBAL(void*, 0x00a51198)
#define lodManagerPointer GP4_GLOBAL(void*, 0x00a4f55c)
#define g_pCarDynamicTexture GP4_GLOBAL(void*, 0x00a513c8)
#define g_pFireManager GP4_GLOBAL(void*, 0x00a53a80)

// Leaves the race renderer for the menu: dumps the device statistics, releases every texture, mesh,
// buffer and manager object of the 3D scene, resets the gamma ramp to its identity, saves the graphics
// settings, dumps the statistics again (formatting the difference from the state before the race
// started, a text nothing prints) and enters the menu screen.
// Pinned in the spec: settings already saved (0x00a662b8), the menu manager already built (0x00b2dd0c,
// 0x00abc078), and one small deleting destructor for every object with a vtable. The four deltas only
// reach the local text, so the emulator does not observe them (read off the disassembly).
// Name and global names: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00497d10
int __cdecl D3D_GameToMenuUnInit()
{
    IDirect3DDevice8* device = g_pD3DEngine->Device08;
    device->AddRef();
    device->Release();

    g_pDiagnostics = gp4::thiscall_<0x0044d190, DiagnosticsBlock_00497d10*>(
        g_pD3DEngine, GP4_ARRAY(const char, 0x0064a64c), 1);
    gp4::cdecl_<0x0046b580, uint32_t>();

    if (g_bEnvTexturesLoaded != 0) {
        IDirect3DTexture8** texture = GP4_ARRAY(IDirect3DTexture8*, 0x00a539d0);
        do {
            if (*texture != nullptr) {
                (*texture)->Release();
                *texture = nullptr;
            }
            ++texture;
        } while (reinterpret_cast<int>(texture) < 0x00a53a50);
        if (g_pEnvTarget != nullptr) {
            g_pEnvTarget->Surface08 = nullptr;
            gp4::cdecl_<0x0045bcc0, int>(0x00a53a50);
            g_pEnvTarget = nullptr;
        }
        g_bEnvTexturesLoaded = 0;
    }

    gp4::cdecl_<0x004ad850, void>();
    gp4::cdecl_<0x004b3890, void>(0x00a53a98);
    gp4::cdecl_<0x004b3890, void>(0x00a53a9c);

    void* object = GP4_GLOBAL(void*, 0x00a519ec);
    if (object != nullptr) {
        gp4::thiscall_<0x00464b00, int>(object);
        FreeBlock(object);
    }
    FreeBlock(GP4_GLOBAL(void*, 0x00a4fd58));
    FreeBlock(GP4_GLOBAL(void*, 0x00a532a4));
    FreeBlock(GP4_GLOBAL(void*, 0x00a51164));
    FreeBlock(GP4_GLOBAL(void*, 0x00a51fa0));
    FreeBlock(GP4_GLOBAL(void*, 0x00a51108));

    gp4::thiscall_<0x004ad3d0, int>(g_pInputDevice);
    gp4::cdecl_<0x004aba40, void>();
    if (g_pD3DEngine != nullptr) {
        gp4::thiscall_<0x0044a980, void>(g_pD3DEngine);
    }
    gp4::cdecl_<0x004a1e40, void>();

    // identity gamma ramp
    if (GP4_GLOBAL(uint32_t, 0x00a663d8) != 0 && g_pD3DEngine != nullptr) {
        uint16_t* ramp = gp4::thiscall_<0x0044d000, uint16_t*>(g_pD3DEngine);
        if (ramp != nullptr) {
            for (uint32_t i = 0; i < 0x100; ++i) {
                ramp[i] = static_cast<uint16_t>(i);
                ramp[i + 0x100] = static_cast<uint16_t>(i);
                ramp[i + 0x200] = static_cast<uint16_t>(i);
            }
            gp4::thiscall_<0x0044d100, void>(g_pD3DEngine, 1);
        }
    }

    void** droplets = GP4_ARRAY(void*, 0x00a53a84);  // g_apDropletManagers
    do {
        if (*droplets != nullptr) {
            DeleteObject(*droplets);
            *droplets = nullptr;
        }
        ++droplets;
    } while (reinterpret_cast<int>(droplets) < 0x00a53a94);

    // The index is released here and once more by 0x0045bcc0 (kept from the original).
    if (g_pTargetA != nullptr) {
        const int32_t index = g_pTargetA->TextureIndex04;
        if (index != -1) {
            gp4::thiscall_<0x00451220, int>(g_pD3DEngine->ResourceManager04, index);
        }
        gp4::cdecl_<0x0045bcc0, int>(0x00a53a74);
    }
    if (g_pTargetB != nullptr) {
        const int32_t index = g_pTargetB->TextureIndex04;
        if (index != -1) {
            gp4::thiscall_<0x00451220, int>(g_pD3DEngine->ResourceManager04, index);
        }
        g_pTargetB->TextureIndex04 = -1;
        gp4::cdecl_<0x0045bcc0, int>(0x00a53a78);
    }

    int32_t* textureIndex = GP4_ARRAY(int32_t, 0x00a51168);
    do {
        if (*textureIndex != -1) {
            gp4::thiscall_<0x00451220, int>(g_pD3DEngine->ResourceManager04, *textureIndex);
        }
        *textureIndex = -1;
        ++textureIndex;
    } while (reinterpret_cast<int>(textureIndex) < 0x00a51198);

    gp4::cdecl_<0x0048d8d0, int>();
    gp4::cdecl_<0x004c7720, void>();
    gp4::cdecl_<0x004b3f00, void>(g_pD3DEngine);

    if (g_pHazeManager != nullptr) {
        gp4::thiscall_<0x004a6ed0, int>(g_pHazeManager);
        if (g_pHazeManager != nullptr) {
            DeleteObject(g_pHazeManager);
        }
        g_pHazeManager = nullptr;
    }
    if (g_pWeatherManager != nullptr) {
        DeleteObject(g_pWeatherManager);
    }
    g_pWeatherManager = nullptr;
    object = g_pSkyDome;
    if (object != nullptr) {
        gp4::thiscall_<0x0046e000, int>(object);
        FreeBlock(object);
    }
    g_pSkyDome = nullptr;
    object = g_pSkyText;
    if (object != nullptr) {
        gp4::thiscall_<0x0047fac0, int>(object);
        FreeBlock(object);
    }
    g_pSkyText = nullptr;
    object = g_pVdu;
    if (object != nullptr) {
        gp4::thiscall_<0x00481930, int>(object);
        FreeBlock(object);
    }
    g_pVdu = nullptr;
    if (g_reflectedScene != nullptr) {
        DeleteObject(g_reflectedScene);
    }
    g_reflectedScene = nullptr;
    object = g_pCrowdManager;
    if (object != nullptr) {
        gp4::thiscall_<0x0046d440, int>(object);
        FreeBlock(object);
    }
    g_pCrowdManager = nullptr;
    object = g_pFlagManager;
    if (object != nullptr) {
        gp4::thiscall_<0x0046de50, int>(object);
        FreeBlock(object);
    }
    g_pFlagManager = nullptr;
    object = g_pLcd;
    if (object != nullptr) {
        gp4::thiscall_<0x0047a840, int>(object);
        FreeBlock(object);
    }
    g_pLcd = nullptr;
    if (g_renderTextureManager != nullptr) {
        DeleteObject(g_renderTextureManager);
    }
    g_renderTextureManager = nullptr;
    object = cockpitPointer;
    if (object != nullptr) {
        gp4::thiscall_<0x0046f540, int>(object);
        FreeBlock(object);
    }
    cockpitPointer = nullptr;
    object = g_pTVManager;
    if (object != nullptr) {
        gp4::thiscall_<0x004bcfc0, int>(object);
        FreeBlock(object);
    }
    g_pTVManager = nullptr;
    object = g_pInputDevice;
    if (object != nullptr) {
        gp4::thiscall_<0x004ad3a0, int>(object);
        FreeBlock(object);
    }
    g_pInputDevice = nullptr;
    if (lodManagerPointer != nullptr) {
        DeleteObject(lodManagerPointer);
    }
    lodManagerPointer = nullptr;
    if (g_pCarDynamicTexture != nullptr) {
        DeleteObject(g_pCarDynamicTexture);
    }
    g_pCarDynamicTexture = nullptr;

    gp4::cdecl_<0x004bc8c0, void>(g_pD3DEngine);
    gp4::cdecl_<0x004a84b0, void>(g_pD3DEngine);
    if (g_pFireManager != nullptr) {
        DeleteObject(g_pFireManager);
    }
    g_pFireManager = nullptr;
    gp4::thiscall_<0x00450e90, void>(g_pD3DEngine->ResourceManager04, GP4_GLOBAL(int, 0x00a53aa8));
    gp4::cdecl_<0x0047ba20, void>();
    gp4::cdecl_<0x004adbe0, void>();
    gp4::thiscall_<0x004ddbd0, int>(GP4_GLOBAL(void*, 0x00a539c0));
    gp4::thiscall_<0x00451b20, void>(g_pD3DEngine->ResourceManager04);
    gp4::thiscall_<0x00451bb0, void>(g_pD3DEngine->ResourceManager04);
    gp4::thiscall_<0x00451c90, void>(g_pD3DEngine->ResourceManager04);
    GP4_GLOBAL(uint32_t, 0x00a512b4) = 0;  // g_pTrackModel
    GP4_GLOBAL(uint32_t, 0x00a512b8) = 0;
    gp4::cdecl_<0x004b2cc0, int>(0, 0, 0);
    gp4::thiscall_<0x0044d280, void>(g_pD3DEngine);

    DiagnosticsBlock_00497d10* diagnostics = gp4::thiscall_<0x0044d190, DiagnosticsBlock_00497d10*>(
        g_pD3DEngine, GP4_ARRAY(const char, 0x0064a62c), 1);
    g_pDiagnostics = diagnostics;
    g_EndDiagnostics = *diagnostics;

    char text[0x200];
    gp4::cdecl_<0x005db088, int>(
        text, GP4_ARRAY(const char, 0x00649f70), GP4_ARRAY(const char, 0x0064a5f4),
        GP4_GLOBAL(int, 0x00a4fe08) - GP4_GLOBAL(int, 0x00a514b8),
        GP4_GLOBAL(int, 0x00a4fe0c) - GP4_GLOBAL(int, 0x00a514bc),
        GP4_GLOBAL(int, 0x00a4fe8c) - GP4_GLOBAL(int, 0x00a5153c),
        GP4_GLOBAL(int, 0x00a4fe90) - GP4_GLOBAL(int, 0x00a51540));
    return gp4::cdecl_<0x004ffc90, int>();
}

// Spec pieces: the resource manager's tables (8 texture records, 8 meshes, 3 vertex and 3 index buffer
// records, 6 entities) and the objects that hold references into them.
#define NAME "nptr[0x10]:{0:u32{=0x00424142,0x00004241}}"
#define RELEASABLE "nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}"
#define VB_HANDLE "u32{=0x00a80100,0x00a80200,0x00a80400,0}"
#define IB_HANDLE "u32{=0,0x00a58b88}"
#define MESHES "0x2c:ptr[0x40]:{0*8/4:nptr[0x40]:{0:u32{=0x005f0d14}, 4:ptr[0x20]:{0:u32{=0x005f0d14}}}}"
#define BUFFERS "0xb80:u32[0..3], 0xb84:u32[0..3], " \
    "0xb90:ptr[0x40]:{0*3/0xc:" NAME ", 4*3/0xc:i32, 8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, " \
    "0xb94:ptr[0x40]:{0*3/0xc:" NAME ", 4*3/0xc:i32, 8*3/0xc:" IB_HANDLE "}"
// The names are texture names 0x0048d8d0 looks up.
#define MANAGER "ptr[0xbb0]:{8:u32[0..4], " \
    "0x24:ptr[0x260]:{0*8/0x4c:u32{=0,1,2}, 4*8/0x4c:u32{=0x0064503c,0x00644ff0,0x00644f9c,0x00644c84,0}, " \
    "0x38*8/0x4c:" RELEASABLE ", 0x40*8/0x4c:" RELEASABLE ", 0x44*8/0x4c:" RELEASABLE "}, " \
    MESHES ", " BUFFERS ", 0xba0:u32[0..2], 0xba8:ptr[0x100]:{0*6/0xc:" NAME ", 4*6/0xc:" NAME "}}"
#define SMALL_MANAGER "ptr[0xbb0]:{" \
    "0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:" NAME ", 0x38*2/0x4c:" RELEASABLE "}, " \
    MESHES ", " BUFFERS "}"
#define OWNER "ptr[0x10]:{4:" SMALL_MANAGER "}"
#define HOLDER "nptr[0x40]:{0:" OWNER ", 4:i32{=-1,0,1}, " \
    "8:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0xc:" VB_HANDLE "}"
#define ITEM_GROUP "nptr[0x240]:{0:u32[0..2], 8*2/0x24:i32{=-1,0,1}, 0x224:ptr[0x1b0]:{0x1ac:" OWNER "}}"
// An object whose slot 0 is a real scalar deleting destructor (frees itself when the flag is set).
#define DELETABLE "nptr[0x40]:{0:ptr[0x10]:{0:u32{=0x00446af0}}}"
#define BLOCK "nptr[0x40]:bytes"
#define DEVICE "ptr[16]:com=IDirect3DDevice8"
#define TEXTURE "nptr[16]:com=IDirect3DTexture8"

GP4_IMPL(0x00497d10, D3D_GameToMenuUnInit,
         "cdecl() -> i32; globals=layout=d3ddev_00b2e808+wheelqueues_00643b20+file_0046b580; gfields={"
         // engine: state cache (0x0044a980) and gamma ramp (0x0044d000)
         "0x00a4dc28:ptr[0x2ae0]:{4:" MANAGER ", 8:" DEVICE ", 0x34*3/4:u32{=0,1}, 0x434*3/1:u8{=0,0x80}, "
         "0x559:u8{=0,1,2}, 0x55c*4/4:u32{=0,1}, 0x674*3/8:u32{=0,1}, 0x678*3/8:u8{=0,1,2}, 0xe74:u8{=0,1,2,3}, "
         "0xe78*35/4:u32{=0,1}, 0x1278*35/1:u8{=0,0x80}, 0x1778*3/8:u32{=0,1}, 0x177c*3/8:u8{=0,1}, "
         "0x177d*3/8:u8{=0,1,2}, 0x1f78:u8{=0,1,2,3}, 0x1f7c*8/4:u32{=0}, 0x1f9c*8/1:u8{=0,1}, 0x1fa4:u8{=0,1}, "
         "0x1fa8:ptr[0x44]:bytes, 0x1fac:u8{=0,1}, 0x24c4*768/2:u16, 0x2ac5:u8{=0,1}, "
         "0x2ad8:u32{=0,0x20000,0x120000}}, 0x00a663d8:u32{=0,1}, "
         // released objects behind the buffer handles
         "0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80400:u32{=0x00a80300}, "
         "0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:ptr[0x40]:{8:u32{=0x0046b3c0}}, "
         // environment textures, render targets, loose blocks
         "0x00a539cc:u8{=0,1}, 0x00a539d0*32/4:" TEXTURE ", 0x00a53a50:" HOLDER ", "
         "0x00a66234:ptr[16]:com=IDirect3DVertexBuffer8, 0x00a66238:u32{=0,1}, "
         "0x00a53a98:nptr[8]:{4:" BLOCK "}, 0x00a53a9c:nptr[8]:{4:" BLOCK "}, "
         "0x00a519ec:nptr[0x20]:{8:" VB_HANDLE ", 0xc:" OWNER "}, "
         "0x00a4fd58:" BLOCK ", 0x00a532a4:" BLOCK ", 0x00a51164:" BLOCK ", 0x00a51fa0:" BLOCK ", 0x00a51108:" BLOCK ", "
         "0x00a4f5a0:ptr[0x10]:{0:nptr[16]:com=IDirectInputDevice8A}, "
         // 0x004aba40
         "0x00a6c0fc:" DEVICE ", 0x00a6c600*1792/4:i32{=-1}, 0x00a6c600*6/4:ptr[16]:com=IDirect3DTexture8, "
         "0x00a66288*5/4:" TEXTURE ", 0x00a64c08:" TEXTURE ", 0x00a67900*13/4:" TEXTURE ", 0x00a6c5c8*13/4:" TEXTURE ", "
         "0x00a70a30:" TEXTURE ", 0x00a709e4:u32{=0,0x00150000}, 0x00a6c588*16/4:" BLOCK ", "
         // 0x004a1e40
         "0x00a58b20:" OWNER ", 0x00a58440:u32{=0,1}, 0x00a58b2c:u32{=0,0x00a80100}, 0x00a58455:u8[0..4], "
         "0x0064a908*4/4:i32{=-1,0,1}, 0x00a58b28:u32[0..3], 0x00a57fc0*45/4:i32{=-1,0,1}, 0x00a58ad4*10/4:i32{=-1,0,1}, "
         "0x00a58450:i32{=-1,0,1}, 0x00a58b1c:nptr[8]:{4:" BLOCK "}, "
         // droplets, targets, texture indices
         "0x00a53a84*4/4:" DELETABLE ", 0x00a53a74:" HOLDER ", 0x00a53a78:" HOLDER ", 0x00a51168*12/4:i32[-1..7], "
         // 0x0048d8d0, 0x004c7720, 0x004b3f00
         "0x00a53a94:u32[0..3], 0x00a51fd8*4/4:" DELETABLE ", 0x00a4d698:" VB_HANDLE ", 0x00a4d69c:" IB_HANDLE ", "
         "0x00a4d6a4:" VB_HANDLE ", 0x00a4d6a8:" IB_HANDLE ", 0x00644bbc:i32[-1..7], 0x00644c08:i32[-1..7], "
         "0x00a717cc:" HOLDER ", 0x00a66958:" VB_HANDLE ", 0x00a6695c:" IB_HANDLE ", 0x0065e370:i32[-1..7], "
         // managers
         "0x00a53a7c:nptr[0x60]:{0:ptr[0x10]:{0:u32{=0x00446af0}}, 4:" OWNER ", "
         "0x14*16/4:ptr[0x4c]:{0x44:" VB_HANDLE ", 0x48:" IB_HANDLE "}, 0x54:u8{=0,1,2,3}}, "
         "0x00a53348:" DELETABLE ", 0x00a49ad4:" VB_HANDLE ", "
         "0x00a53980:nptr[0x240]:{0x24:i32[0..4], 0x30*4/4:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}}, "
         "0x00a502c8:nptr[0x98]:{0x38*21/4:nptr[0x10]:{0:u32{=0}}, 0x8c:" TEXTURE "}, "
         "0x00a53a58:nptr[0x30]:{0:nptr[0x100]:{0x3c*8/4:nptr[0x10]:{0:u32{=0}}}, 0xc:" OWNER ", 0x28:" VB_HANDLE ", 0x2c:i32[0..7]}, "
         "0x00a519e8:" DELETABLE ", "
         "0x00a4f558:nptr[0x60]:{0:nptr[0x40]:{0:" OWNER ", 0x18*4/4:u32[0..7]}, 4*20/4:" ITEM_GROUP "}, "
         "0x00a4f5a8:nptr[0x60]:{0*4/4:" ITEM_GROUP ", 0x51:u8{=0,1}, 0x54:u32[0..2]}, "
         "0x00a53358:nptr[0x300]:{0x19c*40/4:nptr[0x100]:{0x5c:i32[0..4], "
         "0xc*4/4:nptr[0xb0]:{0xa4:nptr[0x10]+1:{0:u8{=0,1,2,0xff}}, 8:nptr[0x10]+1:{0:u8{=0,1,2,0xff}}}}}, "
         "0x00a51f9c:" DELETABLE ", "
         "0x00a4fcc8:nptr[0xe00]:{0x48:" HOLDER ", 0x4c:" OWNER ", 0xd88:u32{=0,1}, 0xd8c:u32{=0,1}}, "
         "0x00a4a208:i32[0..7], 0x00a4a20c:i32[0..7], "
         "0x00a51198:nptr[0x1b40]:{0:" OWNER ", 0x30*3/4:i32{=-1,0,1}, 0x50*3/4:i32{=-1,0,1}, "
         "0x3c:" VB_HANDLE ", 0x40:" VB_HANDLE ", 0x5c:" VB_HANDLE ", 0x60:" IB_HANDLE "}, "
         "0x00a66194:nptr[16]:com=IDirectInputDevice8A, "
         "0x00a4f55c:" DELETABLE ", 0x00a513c8:" DELETABLE ", 0x00a53a80:" DELETABLE ", "
         // 0x004bc8c0, 0x004a84b0
         "0x00a67660*3/4:" VB_HANDLE ", 0x00a6766c*14/4:" BLOCK ", 0x00a676b0*3/4:" BLOCK ", 0x00a66d40:i32[-1..7], "
         "0x00a6763c:i32[-1..7], 0x0065e430*25/4:i32[-1..7], 0x0065e498*25/4:i32[-1..7], 0x0065e500*25/4:i32[-1..7], "
         "0x0065e568*25/4:i32[-1..7], 0x00a60660:" VB_HANDLE ", 0x00a5ec10*3/4:i32{=-1,0,1}, 0x00a5ec1c:" SMALL_MANAGER ", "
         // track model index, 0x0047ba20, 0x004adbe0
         "0x00a53aa8:i32[0..7], 0x00a4a300:u32{=0,1}, 0x00a4a304:i32{=0,1}, 0x00a4b314:" VB_HANDLE ", 0x00a4b318:" VB_HANDLE ", "
         "0x00a661a0:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}, 0x00a70978:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}, "
         // 0x004ddbd0
         "0x00a539c0:ptr[0x10]:{4:ptr[0x700]:{0xc8:nptr[8]:{0:ptr[0x10]:{0:u32{=0x0046b3c0}}}, "
         "0xcc:nptr[0x20]:{0:i32[0..4], 4:" BLOCK ", 8:nptr[0x40]:{0*4/4:" BLOCK "}}, 0xe8:" OWNER ", "
         "0x1ec:" BLOCK ", 0x620:" BLOCK ", 0x624:" BLOCK ", 0x630:i32{=-1,0,1}, 0x638:" RELEASABLE "}}, "
         // settings already saved, start values of the deltas
         "0x00a662b8:u32{=1}, 0x00a514b8*2/4:i32[-100..100], 0x00a5153c*2/4:i32[-100..100], "
         // 0x004ffc90: menu already built
         "0x00b2dd0c:ptr[0x2800]:{0x648:u8{=0}}, 0x00abc078:u32{=1}, 0x0066a6b0:u32{=0}, 0x0066b338:u32{=0}, "
         "0x0066b188:u32{=0}, 0x0066b2f0:u32{=0}, 0x0066b810:u32{=0}, 0x00abc0b0:u32{=0,1}, 0x00a5b458:u32{=0,1}, "
         "0x00abbf58:u32{=0x5f,1,2}, 0x0066a200:u32{=0x5f,1,2}, 0x007c2ead:u8{=0,0x10,0x20,0x40,0x80}, "
         "0x008339ae:u8[3..5]}; cases=120; wall=3600")

#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Guid {
    uint32_t Data[4];
};
// DPSESSIONDESC2.
struct SessionDesc {
    uint32_t dwSize;
    uint32_t dwFlags;
    Guid guidInstance;
    Guid guidApplication;
    uint32_t dwMaxPlayers;
    uint32_t dwCurrentPlayers;
    const char* lpszSessionName;
    const char* lpszPassword;
    uint32_t dwReserved1;
    uint32_t dwReserved2;
    uint32_t dwUser[4];
};
#pragma pack(pop)

typedef int32_t(__stdcall* CoCreateInstance_t)(const void* rclsid, void* outer, uint32_t ctx, const void* riid, void* out);
typedef uint32_t(__stdcall* ReleaseFn)(void*);
typedef uint32_t(__stdcall* InitializeConnection_t)(void* self, void* address, uint32_t flags);

#define g_lpLobby GP4_GLOBAL(void*, 0x00b1bb48)
#define g_lpDirectPlay GP4_GLOBAL(void*, 0x00b1bb4c)

// Creates the DirectPlay and DirectPlayLobby objects, fills the session description at 0x00b1b870 for the
// session kind (two-player link or network) and initialises the connection with the compound address built by
// FUN_00507000. Returns 1 in al on success; the upper bits of eax are left from the last value.
// FUNCTION: GP4 0x00506d30
int __cdecl FUN_00506d30() {
    const CoCreateInstance_t coCreateInstance = GP4_IAT(CoCreateInstance_t, 0x005f03f8);
    uint32_t result = coCreateInstance(&GP4_ARRAY(uint8_t, 0x005f6390)[0], nullptr, 1,
                                       &GP4_ARRAY(uint8_t, 0x005f63a0)[0], &g_lpDirectPlay);
    if (static_cast<int32_t>(result) >= 0) {
        if (coCreateInstance(&GP4_ARRAY(uint8_t, 0x005f6330)[0], nullptr, 1, &GP4_ARRAY(uint8_t, 0x005f6340)[0],
                             &g_lpLobby) < 0) {
            void* directPlay = g_lpDirectPlay;
            result = reinterpret_cast<uint32_t>(directPlay);
            if (directPlay != nullptr) {
                result = reinterpret_cast<ReleaseFn>((*reinterpret_cast<void***>(directPlay))[2])(directPlay);
                g_lpDirectPlay = nullptr;
            }
        } else {
            SessionDesc& desc = GP4_GLOBAL(SessionDesc, 0x00b1b870);
            memset(&desc, 0, sizeof(desc));
            const Guid instance = GP4_GLOBAL(Guid, 0x005f6280);
            desc.dwSize = sizeof(desc);
            desc.dwFlags = 4;
            desc.guidInstance = instance;
            desc.dwCurrentPlayers = 0;
            desc.lpszPassword = nullptr;
            desc.dwReserved1 = 0;
            desc.dwReserved2 = 0;
            desc.dwUser[0] = 0;
            desc.dwUser[1] = 0;
            desc.dwUser[2] = 0;
            desc.dwUser[3] = 0;
            if (GP4_GLOBAL(uint32_t, 0x007ab4b8) == 0) {
                desc.dwMaxPlayers = 2;
                desc.guidApplication = GP4_GLOBAL(Guid, 0x005f0fc8);
                desc.lpszSessionName = GP4_ARRAY(const char, 0x007ab4f4);
                GP4_GLOBAL(Guid, 0x00b1b8c8) = instance;
            } else {
                desc.guidApplication = GP4_GLOBAL(Guid, 0x005f0fd8);
                desc.dwMaxPlayers = 0x16;
                desc.lpszSessionName = GP4_ARRAY(const char, 0x007ab514);
            }
            result = 0;
            if (gp4::cdecl_<0x00507000, int>() != 0) {
                void* directPlay = g_lpDirectPlay;
                result = reinterpret_cast<InitializeConnection_t>(
                    (*reinterpret_cast<void***>(directPlay))[0x98 / 4])(directPlay, GP4_GLOBAL(void*, 0x00b1bb58), 0);
                if (result == 0) {
                    return 1;
                }
            }
        }
    }
    return result & 0xffffff00;
}
GP4_IMPL(0x00506d30, FUN_00506d30, "cdecl() -> i32; gfields={0x007ab4b8:u32{=0,1}, 0x007ab4b4:u32{=0,1,2,3,4}, 0x007ab4ac:u32{=0,1,2,3}, 0x007ab4a8:u32[0..3], 0x007ab1a0:u8{=0,1}, 0x007ab4cc*8/1:u8{=0,0x31,0x2e}, 0x007ab4d4:u8{=0}, 0x007ab4b0:u32{=0,1}, 0x00838756*2/4:ptr[0x10]:{0*8/1:u8{=0,0x41}}, 0x00b47670:u32[0..0xff]}")

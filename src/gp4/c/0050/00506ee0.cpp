#include <gp4/gp4.h>

typedef int32_t(__stdcall* Open_t)(void*, void* session, uint32_t flags);
typedef int32_t(__stdcall* CreatePlayer_t)(void*, uint32_t* id, void* name, void* event, void* data, uint32_t size, uint32_t flags);
typedef int32_t(__stdcall* GetCaps_t)(void*, void* caps, uint32_t flags);
typedef void*(__stdcall* CreateEventA_t)(void*, int, int, const char*);

enum { kCreatePlayer = 0x18 / 4, kGetCaps = 0x38 / 4, kOpen = 0x60 / 4, kConnecting = 0x8877015e };
#define g_pDirectPlay GP4_GLOBAL(void**, 0x00b1bb4c)
#define PLAY(Type, slot) reinterpret_cast<Type>((*reinterpret_cast<void***>(g_pDirectPlay))[slot])

// Opens the selected connection as the host of a new session and makes the local player. Returns 1 on success.
// FUNCTION: GP4 0x00506ee0
int __cdecl DPlay_OpenCreateSessionAndPlayer()
{
    GP4_GLOBAL(uint32_t, 0x00b1b348) = 0x0066d0c8;  // "Host"
    int32_t result;
    do {
        result = PLAY(Open_t, kOpen)(g_pDirectPlay, reinterpret_cast<void*>(0x00b1b870), 0x82);
    } while (result == static_cast<int32_t>(kConnecting));
    if (result != 0) return 0;
    void* const event = GP4_IAT(CreateEventA_t, 0x005f0218)(0, 0, 0, 0);
    GP4_GLOBAL(void*, 0x00b1bb64) = event;
    if (PLAY(CreatePlayer_t, kCreatePlayer)(g_pDirectPlay, reinterpret_cast<uint32_t*>(0x00b1bb40),  // g_dwNet_LocalPlayerId
                                            reinterpret_cast<void*>(0x00b1b340), event, 0, 0, 0) != 0) return 0;
    PLAY(GetCaps_t, kGetCaps)(g_pDirectPlay, reinterpret_cast<void*>(0x00b1b350), 0);
    if (GP4_GLOBAL(uint8_t, 0x007aafd3) != 0) gp4::cdecl_<0x005b4e10, void>(1);  // g_bNetLink_IsConnected
    return 1;
}
GP4_IMPL(0x00506ee0, DPlay_OpenCreateSessionAndPlayer, "cdecl() -> i32; gfields={0x00b1bb4c:ptr[16]:com=IDirectPlay4A, 0x00b1b350:u32{=0x28}, 0x007aafd3:u8{=0,1,0xff}, 0x00b1b870:u32{=0x50}}; model=0x5b4e10")

#include <gp4/gp4.h>

typedef int32_t(__stdcall* Open_t)(void*, void* session, uint32_t flags);
typedef int32_t(__stdcall* CreatePlayer_t)(void*, uint32_t* id, void* name, void* event, void* data, uint32_t size, uint32_t flags);
typedef void*(__stdcall* CreateEventA_t)(void*, int, int, const char*);

enum { kCreatePlayer = 0x18 / 4, kOpen = 0x60 / 4, kConnecting = 0x8877015e };
#define g_pDirectPlay GP4_GLOBAL(void**, 0x00b1bb4c)
#define PLAY(Type, slot) reinterpret_cast<Type>((*reinterpret_cast<void***>(g_pDirectPlay))[slot])

// Joins the selected session and makes the local player. Returns 1 on success.
// FUNCTION: GP4 0x00506f70
int __cdecl DPlay_OpenJoinSessionAndPlayer()
{
    for (int i = 0; i < 4; i++) GP4_ARRAY(uint32_t, 0x00b1b878)[i] = GP4_ARRAY(uint32_t, 0x00b1b8c8)[i];  // g_abNet_SelectedSessionGuid
    GP4_GLOBAL(uint32_t, 0x00b1b348) = 0x0066d0d0;  // "Join"
    int32_t result;
    do {
        result = PLAY(Open_t, kOpen)(g_pDirectPlay, reinterpret_cast<void*>(0x00b1b870), 1);
    } while (result == static_cast<int32_t>(kConnecting));
    if (result != 0) return 0;
    void* const event = GP4_IAT(CreateEventA_t, 0x005f0218)(0, 0, 0, 0);
    GP4_GLOBAL(void*, 0x00b1bb64) = event;
    return PLAY(CreatePlayer_t, kCreatePlayer)(g_pDirectPlay, reinterpret_cast<uint32_t*>(0x00b1bb40),  // g_dwNet_LocalPlayerId
                                               reinterpret_cast<void*>(0x00b1b340), event, 0, 0, 0) == 0;
}
GP4_IMPL(0x00506f70, DPlay_OpenJoinSessionAndPlayer, "cdecl() -> i32; gfields={0x00b1bb4c:ptr[16]:com=IDirectPlay4A, 0x00b1b8c8*4/4:u32, 0x00b1b870:u32{=0x50}}")

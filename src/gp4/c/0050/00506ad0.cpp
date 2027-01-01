#include <gp4/gp4.h>

typedef int32_t(__stdcall* CoCreateInstance_t)(const void*, void*, uint32_t, const void*, void**);
typedef uint32_t(__stdcall* Release_t)(void*);
typedef int32_t(__stdcall* EnumConnections_t)(void*, const void* application, void* callback, void* context, uint32_t flags);

enum { kRelease = 2, kEnumConnections = 0x8c / 4 };

static void CopyGuid(uint32_t to, uint32_t from)
{
    for (int i = 0; i < 4; i++) GP4_ARRAY(uint32_t, to)[i] = GP4_ARRAY(uint32_t, from)[i];
}

// Finds out which kinds of network connection this computer has; with TCP/IP it also shows its address.
// FUNCTION: GP4 0x00506ad0
void __cdecl DPlay_InitGuidsAndEnumConnections()
{
    CopyGuid(0x00b1b828, 0x005f6360);
    CopyGuid(0x00b1b838, 0x005f6350);
    CopyGuid(0x00b1b848, 0x005f6380);
    CopyGuid(0x00b1b858, 0x005f6370);
    GP4_GLOBAL(uint32_t, 0x00b1bb74) = 0;  // g_abDPlay_ConnTypeAvailable_4
    GP4_GLOBAL(uint32_t, 0x00b1b870) = 0x50;  // sizes of the session, the capabilities and the player's name
    GP4_GLOBAL(uint32_t, 0x00b1b350) = 0x28;
    GP4_GLOBAL(uint32_t, 0x00b1b340) = 0x10;
    void* play;
    if (GP4_IAT(CoCreateInstance_t, 0x005f03f8)(reinterpret_cast<void*>(0x005f6390), 0, 1, reinterpret_cast<void*>(0x005f63a0), &play) >= 0) {
        reinterpret_cast<EnumConnections_t>((*reinterpret_cast<void***>(play))[kEnumConnections])(
            play, reinterpret_cast<void*>(0x005f0fc8), reinterpret_cast<void*>(0x00506c40),  // DirectPlay_CreateForGuid
            GP4_GLOBAL(void*, 0x00b1c7f0), 0);
        if (play != 0) reinterpret_cast<Release_t>((*reinterpret_cast<void***>(play))[kRelease])(play);
    }
    if (GP4_GLOBAL(uint8_t, 0x00b1bb77) != 0) gp4::cdecl_<0x00509c20, void>();
}
GP4_IMPL(0x00506ad0, DPlay_InitGuidsAndEnumConnections, "cdecl() -> void; gfields={0x00b1c7f0:u32}; model=0x509c20")

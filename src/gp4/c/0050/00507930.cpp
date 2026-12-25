#include <gp4/gp4.h>

#define DAT_00b1b870 GP4_GLOBAL(uint32_t, 0x00b1b870)
#define DAT_00b1b874 GP4_GLOBAL(uint32_t, 0x00b1b874)
#define DAT_00b1bb4c GP4_GLOBAL(void*, 0x00b1bb4c)

typedef int (__stdcall* SetDesc_t)(void* self, void* desc, uint32_t flags);

// Sets the join-disabled bit (0x20) in the session description flags and, if a session object
// exists, pushes the description to it (vtable slot +0x7c).
// FUNCTION: GP4 0x00507930
int __cdecl DPlay_SetSessionJoinDisabled() {
    const uint32_t flags = DAT_00b1b874 | 0x20;
    void* const session = DAT_00b1bb4c;
    DAT_00b1b874 = flags;
    int result = reinterpret_cast<int>(session);
    if (session != 0) {
        result = (*reinterpret_cast<SetDesc_t**>(session))[0x7c / 4](session, &DAT_00b1b870, 0);
    }
    return result;
}
GP4_IMPL(0x00507930, DPlay_SetSessionJoinDisabled, "cdecl() -> i32; gfields={0x00b1b874:u32, 0x00b1bb4c:nptr[8]:{0:ptr[0x84]:{0x7c:u32{=0x005a8350}}}}")

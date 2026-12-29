#include <gp4/gp4.h>

#define DAT_00b1bb4c GP4_GLOBAL(uint32_t, 0x00b1bb4c)
#define g_dwNet_LocalPlayerId GP4_GLOBAL(uint32_t, 0x00b1bb40)

struct NetSessionObj {
    uint32_t* Vtbl00;
};
typedef int (__stdcall* Slot44Fn)(void* self, uint32_t playerId, uint32_t* out);

// FUNCTION: GP4 0x005074a0
int __cdecl FUN_005074a0() {
    const uint32_t session = DAT_00b1bb4c;
    uint32_t local = 0;
    int result = 0;
    if (session != 0u) {
        NetSessionObj* obj = reinterpret_cast<NetSessionObj*>(static_cast<uintptr_t>(session));
        result = reinterpret_cast<Slot44Fn>(obj->Vtbl00[0x44 / 4])(obj, g_dwNet_LocalPlayerId, &local);
        if (result != 0) {
            return 0;
        }
        result = static_cast<int>(local);
    }
    return result;
}
GP4_IMPL(0x005074a0, FUN_005074a0, "cdecl() -> i32; gfields={0x00b1bb4c:nptr[8]:{0:ptr[0x4c]:{0x44:u32{=0x005a8350,0x005a9d40}}}, 0x00b1bb40:u32}")

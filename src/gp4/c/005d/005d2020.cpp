#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Node_005d2020 { uint8_t Unknown00[8]; Node_005d2020* Next08; };
struct Unknown_005d2020 { uint8_t Unknown00[0xc]; Node_005d2020* Head0c; };
#pragma pack(pop)

// Calls 0x005c2910(this, 4, 1, handle), then runs 0x005d18a0(handle) on every node of the list at +0xc
// (next pointer at +8). Returns what the last call left in eax.
// FUNCTION: GP4 0x005d2020
int32_t __fastcall FUN_005d2020(Unknown_005d2020* self, void* /*edx*/, int32_t handle) {
    Node_005d2020* node = self->Head0c;
    int32_t result = gp4::cdecl_<0x005c2910, int32_t>((int32_t)self, 4, 1, handle);
    while (node != nullptr) {
        result = gp4::thiscall_<0x005d18a0, int32_t>(node, handle);
        node = node->Next08;
    }
    return result;
}
GP4_IMPL(0x005d2020, FUN_005d2020, "thiscall(ptr[0x20]:{0xc:nptr[0x20]:{8:nptr[0x20]:{8:u32{=0}}}}, i32[0..7]) -> i32; gfields={0x00b476f8*8/4:ptr[0x60]:{0:ptr[0x40]:bytes, 4:i32{=0,2,8}, 8:ptr[0x40]:bytes, 0xc:u32{=0x1,0x9}, 0x10:i32{=0,1,2}, 0x18:i32{=0x1000}, 0x20:nptr[0x20]:bytes}}; emu=skip:win32 EnterCriticalSection+LeaveCriticalSection")

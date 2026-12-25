#include <gp4/gp4.h>

// When the object pointer at 0x00b2dd0c (g_dwGuiManagerPtr) is set, forwards its nine arguments to 0x005b77e0
// (which acts on the GUI control with id `controlId` if its kind is 0xb); returns 0 otherwise.
// The spec pins every control kind away from 0xb (0x005b77e0's short path; its text-drawing callee faults on
// generated inputs), so the emulator observes the guard and `controlId`, not the forwarding of a2..a9.
// FUNCTION: GP4 0x005b4c20
uint8_t __cdecl FUN_005b4c20(int32_t controlId, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6,
                             int32_t a7, int32_t a8, int32_t a9) {
    if (GP4_GLOBAL(void*, 0x00b2dd0c) == nullptr) {
        return 0;
    }
    return gp4::stdcall_<0x005b77e0, uint8_t>(controlId, a2, a3, a4, a5, a6, a7, a8, a9);
}
GP4_IMPL(0x005b4c20, FUN_005b4c20, "cdecl(u32{=0,1,2}, i32, i32, i32, i32, i32, i32, i32, i32) -> u8; gfields={0x00b2dd0c:nptr[8]:bytes, 0x00b3d52c:nptr[0x40]:{0x30:u32{=0,1,10,12}}, 0x00b3d530:nptr[0x40]:{0x30:u32{=0,1,10,12}}, 0x00b3d534:nptr[0x40]:{0x30:u32{=0,1,10,12}}}")

#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_004adbe0 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual int32_t Release(Object_004adbe0* arg) = 0;
};
struct Manager_004adbe0 {
    uint8_t Unknown00[4];
    void* Handles04;
};
#pragma pack(pop)

#define g_pD3DEngine GP4_GLOBAL(Manager_004adbe0*, 0x00a4dc28)
#define g_pRainStreakVB GP4_GLOBAL(uint32_t, 0x00a66234)
#define g_pRainStreakVBData GP4_GLOBAL(uint32_t, 0x00a66238)
#define DAT_00a661a0 GP4_GLOBAL(Object_004adbe0*, 0x00a661a0)
#define DAT_00a70978 GP4_GLOBAL(Object_004adbe0*, 0x00a70978)

// Releases the three global resources: the handle at 0x00a66234 (through the manager at 0x00a4dc28) and the two
// objects at 0x00a661a0 and 0x00a70978 (vtable slot +8), clearing the globals.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_pD3DEngine, g_pRainStreakVB, g_pRainStreakVBData.
// FUNCTION: GP4 0x004adbe0
int32_t __cdecl FUN_004adbe0() {
    if (g_pRainStreakVB != 0) {
        gp4::thiscall_<0x0044f350, int>(g_pD3DEngine->Handles04, &g_pRainStreakVB);
        g_pRainStreakVBData = 0;
    }
    if (DAT_00a661a0 != nullptr) {
        DAT_00a661a0->Release(DAT_00a661a0);
    }
    Object_004adbe0* other = DAT_00a70978;
    DAT_00a661a0 = nullptr;
    if (other != nullptr) {
        other->Release(other);
    }
    DAT_00a70978 = nullptr;
    return 0;
}
GP4_IMPL(0x004adbe0, FUN_004adbe0, "cdecl() -> void; gfields={0x00a4dc28:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 0x00a66234:u32{=0,0x00a80100,0x00a80200}, 0x00a661a0:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}, 0x00a70978:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")

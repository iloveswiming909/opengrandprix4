#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Owner_004a84b0 {
    uint8_t Unknown00[4];
    void* Handles04;
};
#pragma pack(pop)

#define DAT_00a60660 GP4_GLOBAL(uint32_t, 0x00a60660)
#define DAT_00a5ec1c GP4_GLOBAL(void*, 0x00a5ec1c)

// Releases the handle at 0x00a60660 (through owner->Handles04), then releases the three ids at 0x00a5ec10.
// FUNCTION: GP4 0x004a84b0
void __cdecl FUN_004a84b0(Owner_004a84b0* owner) {
    if (DAT_00a60660 != 0) {
        gp4::thiscall_<0x0044f350, int>(owner->Handles04, &DAT_00a60660);
        DAT_00a60660 = 0;
    }
    for (uint32_t i = 0; i < 0xc; i += 4) {
        int32_t id = *reinterpret_cast<int32_t*>(0x00a5ec10 + i);
        if (id != -1) {
            gp4::thiscall_<0x00451220, int>(DAT_00a5ec1c, id);
        }
    }
}
GP4_IMPL(0x004a84b0, FUN_004a84b0, "cdecl(ptr[8]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}) -> void; gfields={0x00a60660:u32{=0,0x00a80100,0x00a80200}, 0x00a5ec10*3/4:i32{=-1,0,1}, 0x00a5ec1c:ptr[0x40]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")

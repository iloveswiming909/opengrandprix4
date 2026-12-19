#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Owner_004b3f00 {
    uint8_t Unknown00[4];
    void* Handles04;
};
#pragma pack(pop)

#define DAT_00a66958 GP4_GLOBAL(uint32_t, 0x00a66958)
#define DAT_00a6695c GP4_GLOBAL(uint32_t, 0x00a6695c)
#define DAT_0065e370 GP4_GLOBAL(int32_t, 0x0065e370)

// Releases the two handles at 0x00a66958/0x00a6695c, then the id at 0x0065e370 if set.
// FUNCTION: GP4 0x004b3f00
void __cdecl FUN_004b3f00(Owner_004b3f00* owner) {
    if (DAT_00a66958 != 0) {
        gp4::thiscall_<0x0044f350, int>(owner->Handles04, &DAT_00a66958);
        gp4::thiscall_<0x0044f3d0, int>(owner->Handles04, &DAT_00a6695c);
        DAT_00a66958 = 0;
        DAT_00a6695c = 0;
    }
    if (DAT_0065e370 != -1) {
        gp4::thiscall_<0x00451220, int>(owner->Handles04, DAT_0065e370);
    }
}
GP4_IMPL(0x004b3f00, FUN_004b3f00, "cdecl(ptr[8]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb84:u32[0..3], 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0xb94:ptr[0x40]:{8:u32{=0,0x00a58b88}, 0x14:u32{=0,0x00a58b88}, 0x20:u32{=0,0x00a58b88}}, 0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}}) -> void; gfields={0x00a66958:u32{=0,0x00a80100,0x00a80200}, 0x00a6695c:u32{=0,0x00a58b88}, 0x0065e370:i32{=-1,0,1}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}, 0x00a58b88:ptr[0x40]:{8:u32{=0x0046b3c0}}}")

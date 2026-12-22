#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Manager_0047ba20 {
    uint8_t Unknown00[4];
    void* Handles04;
};
#pragma pack(pop)

#define DAT_00a4a300 GP4_GLOBAL(uint32_t, 0x00a4a300)
#define DAT_00a4a304 GP4_GLOBAL(int32_t, 0x00a4a304)
#define DAT_00a4b314 GP4_GLOBAL(uint32_t, 0x00a4b314)
#define DAT_00a4b318 GP4_GLOBAL(uint32_t, 0x00a4b318)
#define g_pD3DEngine GP4_GLOBAL(Manager_0047ba20*, 0x00a4dc28)

// Releases the id at 0x00a4a304 if active, then the two handles at 0x00a4b314/0x00a4b318.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_pD3DEngine.
// FUNCTION: GP4 0x0047ba20
void __cdecl FUN_0047ba20() {
    if (DAT_00a4a300 != 0) {
        gp4::thiscall_<0x00451220, int>(g_pD3DEngine->Handles04, DAT_00a4a304);
        DAT_00a4a304 = -1;
        DAT_00a4a300 = 0;
    }
    gp4::thiscall_<0x0044f350, int>(g_pD3DEngine->Handles04, &DAT_00a4b314);
    gp4::thiscall_<0x0044f350, int>(g_pD3DEngine->Handles04, &DAT_00a4b318);
}
GP4_IMPL(0x0047ba20, FUN_0047ba20, "cdecl() -> void; gfields={0x00a4dc28:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}, 0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}}, 0x00a4a300:u32{=0,1}, 0x00a4a304:i32{=0,1}, 0x00a4b314:u32{=0,0x00a80100,0x00a80200}, 0x00a4b318:u32{=0,0x00a80100,0x00a80200}, 0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")

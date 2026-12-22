#include <gp4/gp4.h>
#include <gp4/x87.h>

#define lodManagerPointer GP4_GLOBAL(uint8_t*, 0x00a4f55c)
#define g_nLodCarList_Count GP4_GLOBAL(uint32_t, 0x00865c14)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)

// Collects, for each entry of the table at lodManager+0x3c4c (walked from the last entry down, stride
// 0x78, +0 = car index) whose car has the flag byte at +0x4a54 set, a pair (value from 0x5107c6,
// truncated scaled float of the entry) into the 8-byte-stride table at 0x00865c18, and counts them
// in 0x00865c14.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwBridgeVar_878, g_dwBridgeVar_87C, g_nLodCarList_Count.
// FUNCTION: GP4 0x0047dae0
void __cdecl FUN_0047dae0(void)
{
    using namespace gp4::x87;
    uint8_t* lod = lodManagerPointer;
    uint32_t count = *(uint32_t*)(lod + 0x3c48);
    uint8_t* base = lod + 0x3c4c;
    g_nLodCarList_Count = 0;
    uint8_t* entry = base + count * 0x78;
    for (uint32_t i = 0; i < count; ++i) {
        entry -= 0x78;
        uint32_t car = *(uint32_t*)entry;
        if (*(uint8_t*)(GP4_ARRAY(uint32_t, 0x00a51fd8)[car] + 0x4a54) != 0) {
            g_dwBridgeVar_878 = GP4_ARRAY(uint32_t, 0x00a532f0)[car];
            gp4::Regs f = {};
            gp4::call_regs(0x005107c6, f);
            GP4_ARRAY(uint32_t, 0x00865c18)[i * 2] = g_dwBridgeVar_87C;
            gp4::Regs c = {};
            c.st_in = 1;
            set_in_st(c, 0, ext_f32(*(float*)(base + car * 0x78 + 4)) * ext_f32(GP4_GLOBAL(float, 0x005f07a8)));
            gp4::call_regs(0x005daabc, c);
            GP4_ARRAY(uint32_t, 0x00865c1c)[i * 2] = c.eax;
            g_nLodCarList_Count = g_nLodCarList_Count + 1;
        }
    }
}
GP4_IMPL(0x0047dae0, FUN_0047dae0, "cdecl() -> void; gfields={0x00a4f55c:ptr[0x3f00]:{0x3c48:u32[0..3], 0x3c4c:u32[0..3], 0x3c50:f32[-100.0..100.0], 0x3cc4:u32[0..3], 0x3cc8:f32[-100.0..100.0], 0x3d3c:u32[0..3], 0x3d40:f32[-100.0..100.0], 0x3db4:u32[0..3], 0x3db8:f32[-100.0..100.0]}, 0x00a51fd8*16/4:ptr[0x4a60]:{0x4a54:u8{=0,1}}, 0x00a532f0*16/4:f32[-10.0..10.0]}")

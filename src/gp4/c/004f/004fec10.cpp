#include <gp4/gp4.h>

#define g_nResults_NumQualiRows GP4_GLOBAL(int32_t, 0x00831a65)
#define g_abResults_EntryOrder_22 GP4_ARRAY(uint8_t, 0x00831a69)
#define DAT_0083595e GP4_ARRAY(uint32_t, 0x0083595e)
#define g_anTiming_QualiBestLapCopy GP4_ARRAY(uint32_t, 0x007c3184)
#define DAT_0066a658 GP4_GLOBAL(char*, 0x0066a658)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_880 GP4_GLOBAL(uint32_t, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(uint32_t, 0x00a69884)
#define g_dwBridgeVar_894 GP4_GLOBAL(uint32_t, 0x00a69894)
#define g_szMenuDraw_NumberTextBuf GP4_ARRAY(char, 0x00823100)

// FUNCTION: GP4 0x004fec10
void __stdcall FUN_004fec10(int32_t context, int32_t count) {
    char text[0x100];
    if (count >= g_nResults_NumQualiRows) count = g_nResults_NumQualiRows;
    gp4::cdecl_<0x005b4650, void>(context);
    if (count != 0) {
        for (int32_t i = 0; i < count; i++) {
            int32_t car = (g_abResults_EntryOrder_22[i] & 0x3f) - 1;
            gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0066a0c8), i + 1, DAT_0083595e[i]);
            gp4::cdecl_<0x005b4620, void>(context, i, 0, text);
            if (car >= 0) {
                gp4::cdecl_<0x005b4620, void>(context, i, 1, DAT_0066a658 + car * 0x18);
                g_dwBridgeVar_884 = g_anTiming_QualiBestLapCopy[car];
                g_dwBridgeVar_878 = 0x0052ad57;
                g_dwBridgeVar_880 = (uint32_t)(uintptr_t)g_szMenuDraw_NumberTextBuf;
                g_dwBridgeVar_894 = 0;
                gp4::Regs regs{};
                gp4::call_regs(0x0053d2f5, regs);
                gp4::stdcall_<0x004fdd40, void>(g_szMenuDraw_NumberTextBuf, text, 0x100, 0);
                gp4::cdecl_<0x005b4620, void>(context, i, 2, text);
            }
        }
    }
}
GP4_IMPL(0x004fec10, FUN_004fec10, "stdcall(i32{=0,1,2,3}, i32[0..6]) -> void; globals=layout=items_0054d7c0+script_0053afa7+script_0054d798+script_0052ad37; gfields={0x00831a65:i32[0..6], 0x00831a69*8/1:u8{=0,1,2,3,0x41}, 0x0083595e*8/4:u32{=0x0066a0ec,0x0066a0f4}, 0x007c3184*4/4:u32{=0,59999,3723004}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b3d52c*4/4:ptr[0x400]:{0x30:i32{=0,1}, 0x3c4:i32{=0}}}")

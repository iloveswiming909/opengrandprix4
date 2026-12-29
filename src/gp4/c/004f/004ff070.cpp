#include <gp4/gp4.h>

#define g_dwGP2001Menu_IsActive GP4_GLOBAL(uint32_t, 0x00abc07c)
#define g_wSession_TimeLeftMinBCD_Copy GP4_GLOBAL(uint16_t, 0x007c2e9e)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_880 GP4_GLOBAL(char*, 0x00a69880)
#define g_dwBridgeVar_884 GP4_GLOBAL(uint32_t, 0x00a69884)
#define g_dwBridgeVar_894 GP4_GLOBAL(uint32_t, 0x00a69894)
#define g_szMenuDraw_NumberTextBuf GP4_ARRAY(char, 0x00823100)
#define g_apText_PtrByTextId GP4_ARRAY(char*, 0x00835846)
#define DAT_00836206 GP4_GLOBAL(char*, 0x00836206)
#define DAT_0083595e GP4_ARRAY(uint32_t, 0x0083595e)
#define DAT_0066a658 GP4_GLOBAL(char*, 0x0066a658)
#define bestLapOrder GP4_ARRAY(uint8_t, 0x00675958)
#define g_anTiming_BestLapTime GP4_ARRAY(int32_t, 0x00675970)

static __forceinline void FillList() {
    char text[0x100];
    g_dwBridgeVar_884 = g_wSession_TimeLeftMinBCD_Copy;
    g_dwBridgeVar_878 = 0x00527ca9;
    g_dwBridgeVar_880 = g_szMenuDraw_NumberTextBuf;
    gp4::cdecl_<0x0053d2f5, void>();
    *g_dwBridgeVar_880 = 0;
    gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0066a0e0), DAT_00836206, g_szMenuDraw_NumberTextBuf,
                                 g_apText_PtrByTextId[g_wSession_TimeLeftMinBCD_Copy == 1 ? 0x41 : 0x3b]);
    gp4::cdecl_<0x005b4b50, void>(0x279, text);
    gp4::cdecl_<0x005b4da0, void>(0x829, 0);
    gp4::cdecl_<0x005b4da0, void>(0x15c9, 1);
    gp4::cdecl_<0x005b4650, void>(0x8c4);
    for (int i = 0; i < 10; i++) {
        gp4::cdecl_<0x005db088, int>(text, GP4_ARRAY(const char, 0x0066a0c8), i + 1, DAT_0083595e[i]);
        gp4::cdecl_<0x005b4620, void>(0x8c4, i, 0, text);
        int car = (bestLapOrder[i] & 0x3f) - 1;
        if (car < 0x16) {
            gp4::cdecl_<0x005b4620, void>(0x8c4, i, 1, DAT_0066a658 + car * 0x18);
            int time = g_anTiming_BestLapTime[car];
            if (time < 3600000) {
                g_dwBridgeVar_878 = 0x0052ad57;
                g_dwBridgeVar_880 = g_szMenuDraw_NumberTextBuf;
                g_dwBridgeVar_884 = time;
                g_dwBridgeVar_894 = 0;
                gp4::cdecl_<0x0053d2f5, void>();
                gp4::stdcall_<0x004fdd40, void>(g_szMenuDraw_NumberTextBuf, text, 0x100, 0);
                gp4::cdecl_<0x005b4620, void>(0x8c4, i, 2, text);
            }
        }
    }
    gp4::cdecl_<0x00500080, void>();
}

// Fills the qualifying positions list (control 0x8c4) of the accelerated-time screen: the header line, then
// ten rows of position, driver name and best lap time (when under one hour).
// FUNCTION: GP4 0x004ff070
void __cdecl MenuBridge_FillAccelTimeQualiPositions() {
    if (g_dwGP2001Menu_IsActive != 0) FillList();
}
GP4_IMPL(0x004ff070, MenuBridge_FillAccelTimeQualiPositions, "cdecl() -> void; gfields={0x00abc07c:u32{=0,1}, 0x007c2e9e:u16{=0,1,2,0x15}, 0x00836206:u32{=0x0066a0c8,0x0066a0ec}, 0x0083592e*7/4:u32{=0x0066a0c8,0x0066a0ec,0x0066a0f4}, 0x0083595e*8/4:u32{=0x0066a0c8,0x0066a0ec,0x0066a0f4}, 0x00675958*10/1:u8{=1,2,3,0x16,0x17,0x41}, 0x00675970*23/4:i32{=1000,61234,3599999,3600000,5000000}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b3d52c*4/4:ptr[0x400]:{0x30:i32{=0,1}, 0x3c4:i32{=0}}, 0x0066b410:u32{=0}, 0x0066b498:u32{=0}, 0x00abc07c:u32{=0,1,1,1}, 0x00a5b458:u32{=0}, 0x00aa2d38:u32{=0x006684e8,0x00668000}, 0x00b1b3e0:i32{=0,1,2}, 0x00a562e9:u8{=0}, 0x0066a200:i32{=1,2,3}, 0x00aa2d3c:i32{=1,2,3}, 0x00abc070:i32{=0,1}, 0x00abc074:i32{=1,2,3}, 0x00abc09c:u8{=0,1}, 0x00a539c0:ptr[0x100]:{4:ptr[0x100]:bytes}, 0x00a4dc28:ptr[0x20]:{4:ptr[0xbb0]:{8:u32{=0}, 0xb80:u32{=0}, 0xb84:u32{=0}, 0xba0:u32{=0}}, 8:ptr[0x10]:{0:ptr[0x10]:{4:u32{=0x005a82b0}, 8:u32{=0x005a82b0}}}}, 0x00b2dd0c:ptr[0x26d0]:{0x648:u8{=0}, 0x2694:u8{=1}, 0x2696:u8{=0}}, 0x00b2dd04:u32{=0}, 0x00b2dd1c:u32{=0}, 0x00b47670:ptr[0x18]:{0:nptr[0x18]:{0:u32{=0}, 4:u32{=0xa,0xa,0xa,0,1}, 8:u32{=0x5f,0x1d,0x2b,0x1e,0x1a,1,0x52,3}, 0xc:nptr[0x10]:bytes, 0x10:u32, 0x14:u32}, 4:u32{=0xa,0xa,0xa,0,1}, 8:u32{=0x5f,0x1d,0x2b,0x1e,0x1a,1,0x52,3}, 0xc:nptr[0x10]:bytes, 0x10:u32, 0x14:u32}, 0x00b2dcf8:u8{=0}, 0x00b1d3dc:u32{=0}, 0x00b35afc*96/4:ptr[0x100]:{0x10:i32{=0}, 0x4c:u32{=0}, 0x50:u32{=0}}, 0x009ed5b4:u32{=0,2,4}, 0x00b3de1c:ptr[0x400]:{0x30:u32{=0xb}}, 0x00b3ed28:ptr[0x40]:{0x30:u32{=0xb}}, 0x00b3d52c*8/4:nptr[0x400]:{0:ptr[0x100]:{0x78:u32{=0x005ab250}}, 0x30:u32{=0}}, 0x00b421ac:ptr[0x40]:{0x30:i32{=0,1}}, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x40]:{0:u32{=0x005fa5b8}, 4:u32{=4,5,5}, 0x20:i32[-1..4], 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}, 0x00b471c4:ptr[0x2800]:zero, 0x00b2dd0c:ptr[0x2800]:{0x648:u8{=0}, 0x2694:u8{=1}, 0x2696:u8{=0}, 0x26c8:nptr[0x40]:{0x1c:nptr[0x200]:{0:ptr[0x80]:{0x60:u32{=0x005ba060}}, 0x28:u32{=0,1,2}, 0x30:u32{=3,4,5}}}}, 0x009ed5cc:u8{=0,1}, 0x00b4763c:u32{=0}, 0x00b3f83c:ptr[0x400]:{0x30:i32{=0,1}, 0x3c4:i32{=0}}, 0x00b3f5d0:ptr[0x200]:{0:ptr[0x80]:{0x60:u32{=0x005ba060}}, 0x28:u32{=0,1,2}, 0x30:u32{=0,3,0xb}}, 0x00b42c50:ptr[0x200]:{0:ptr[0x80]:{0x60:u32{=0x005ba060}}, 0x28:u32{=0,1,2}, 0x30:u32{=0,3,0xb}}}")

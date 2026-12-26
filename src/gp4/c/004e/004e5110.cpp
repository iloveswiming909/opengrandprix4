#include <gp4/gp4.h>

#define DAT_00663aa0 GP4_GLOBAL(uint8_t, 0x00663aa0)
#define DAT_007c2ea9 GP4_GLOBAL(uint8_t, 0x007c2ea9)
#define g_nCrewSys_LastGameTime GP4_GLOBAL(uint32_t, 0x00a96a84)
#define DAT_00a95db4 GP4_GLOBAL(uint32_t, 0x00a95db4)
#define DAT_00a96a90 GP4_GLOBAL(uint8_t, 0x00a96a90)
#define DAT_00a96a80 GP4_GLOBAL(uint8_t, 0x00a96a80)
#define g_bCrewSys_TimeWentBackwards GP4_GLOBAL(uint8_t, 0x00a96a8c)
#define g_dwBridgeVar_87C GP4_GLOBAL(uint32_t, 0x00a6987c)
#define DAT_00a95a00 GP4_GLOBAL(uint32_t, 0x00a95a00)
#define DAT_00a539c0 GP4_GLOBAL(void*, 0x00a539c0)
#define DAT_00a539bc GP4_GLOBAL(void*, 0x00a539bc)
#define g_dwView_FocusCarPtr GP4_GLOBAL(uint32_t, 0x00679d30)
#define DAT_00aa1b55 GP4_GLOBAL(uint8_t, 0x00aa1b55)
#define DAT_00a955bc GP4_ARRAY(uint32_t, 0x00a955bc)
#define DAT_00a96a98 GP4_GLOBAL(uint32_t, 0x00a96a98)
#define DAT_00a96a8e GP4_GLOBAL(uint8_t, 0x00a96a8e)
#define g_nCrewSys_FrameDeltaMs GP4_GLOBAL(uint32_t, 0x00a96a88)
#define DAT_00a96a8d GP4_GLOBAL(uint8_t, 0x00a96a8d)
#define DAT_00a96a94 GP4_GLOBAL(uint32_t, 0x00a96a94)
#define g_nCfgTimeStep_fx16 GP4_GLOBAL(uint32_t, 0x007ad8b8)
#define DAT_00a95804 GP4_GLOBAL(uint8_t, 0x00a95804)
#define g_bSave_IsReplayOnlyFile GP4_GLOBAL(uint8_t, 0x007c2e82)

// FUNCTION: GP4 0x004e5110
int __cdecl FUN_004e5110() {
    if (DAT_00663aa0 != 0) {
        g_nCrewSys_LastGameTime = 0;
        DAT_00a95db4 = (uint32_t)DAT_007c2ea9;
        DAT_00a96a90 = 0;
        DAT_00a96a80 = 0;
        g_bCrewSys_TimeWentBackwards = 0;
    }
    {
        gp4::Regs r = {};
        gp4::call_regs(0x0051f851, r);
    }
    DAT_00a95a00 = g_dwBridgeVar_87C;
    gp4::cdecl_<0x004e5430, void>();
    gp4::thiscall_<0x004d9350, void>(DAT_00a539c0);

    uint32_t uVar1 = DAT_00a96a98;
    DAT_00aa1b55 = 0xff;
    int iVar2 = 0;
    do {
        if (DAT_00a955bc[iVar2] == g_dwView_FocusCarPtr) {
            DAT_00aa1b55 = (uint8_t)iVar2;
            break;
        }
        iVar2 = iVar2 + 1;
    } while (iVar2 < 0x16);

    if (g_bCrewSys_TimeWentBackwards == 0) {
        if (DAT_00a95a00 < g_nCrewSys_LastGameTime) {
            g_bCrewSys_TimeWentBackwards = 1;
            DAT_00a96a98 = DAT_00a95a00;
            DAT_00a96a8e = 0;
            g_nCrewSys_FrameDeltaMs = 0;
            DAT_00a96a8d = 2;
            goto LAB_004e528b;
        }
        DAT_00a96a80 = 1;
        g_nCrewSys_FrameDeltaMs = DAT_00a95a00 - g_nCrewSys_LastGameTime;
    } else {
        if (DAT_00a95a00 < g_nCrewSys_LastGameTime) {
            if ((DAT_00a95a00 < DAT_00a96a98) ||
                ((((g_nCfgTimeStep_fx16 * 1000) >> 16) + 5 + DAT_00a96a98) < DAT_00a95a00)) {
                g_nCrewSys_FrameDeltaMs = 0;
                DAT_00a96a98 = DAT_00a95a00;
                DAT_00a96a8d = 2;
            } else {
                DAT_00a96a98 = DAT_00a95a00;
                g_nCrewSys_FrameDeltaMs = DAT_00a95a00 - uVar1;
                DAT_00a96a8d = 1;
            }
            goto LAB_004e528b;
        }
        if (DAT_00a96a94 < g_nCrewSys_LastGameTime - g_nCrewSys_FrameDeltaMs) {
            DAT_00a96a8d = 2;
            DAT_00a96a98 = g_nCrewSys_LastGameTime - g_nCrewSys_FrameDeltaMs;
            gp4::thiscall_<0x004d99e0, int>(DAT_00a539c0);
        }
        g_bCrewSys_TimeWentBackwards = 0;
        g_nCrewSys_FrameDeltaMs = DAT_00a95a00 - g_nCrewSys_LastGameTime;
        DAT_00a96a90 = 1;
    }
    g_nCrewSys_LastGameTime = DAT_00a95a00;
LAB_004e528b:
    if (DAT_00663aa0 != 0) {
        gp4::thiscall_<0x004fc700, void>(DAT_00a539bc, (int)&DAT_00a95804);
        DAT_00663aa0 = 0;
    }
    if ((g_bCrewSys_TimeWentBackwards == 0) && (g_bSave_IsReplayOnlyFile == 0)) {
        gp4::cdecl_<0x004e64f0, int>();
    }
    return gp4::thiscall_<0x004d99e0, int>(DAT_00a539c0);
}
GP4_IMPL(0x004e5110, FUN_004e5110, "cdecl() -> i32; globals=layout=carptrs_00a955bc+carbg_0066fef0+carno_0066ff6c+idx_005162fd+carptr_0051f87e+state_00431ffb+state_004059ef+geom_008943a0+rec_00433c4c+off_00433c4c+saved_00934de8; gfields={0x00a539c0:ptr[0x100]:{4:ptr[0x670]:{0x18:ptr[0x10]:i32[0..0x10], 0x30:i32{=0}, 0x54:i32{=0}, 0xcc:i32{=0}, 0x1fc:ptr[0x10]:u8{=0}, 0x23c:u32{=0,1}, 0x668:i32{=0}}, 0xc:i32[0..3], 0x34:i32[0..3], 0x38:i32[0..4], 0x44:ptr[0x300]:{0:u8{=0}, 0x88:u8{=0}, 0x110:u8{=0}, 0x198:u8{=0}, 0x28*3/0x88:i32[0..2], 0x4e*3/0x88:u8{=0,1}, 0x4f*3/0x88:u8{=0,1}}, 0x48:ptr[0xdc0]:{0x8*3/0xa0:u32{0,0x1ffffff}, 0x68*3/0xa0:f32, 0x6c*3/0xa0:f32, 0x70*3/0xa0:f32, 0x86*3/0xa0:u8{=0,1}, 0x88*3/0xa0:f32, 0x8c*3/0xa0:f32, 0x90*3/0xa0:u8{=0,1}, 0x94*3/0xa0:u32[0..20000], 0x98*3/0xa0:f32, 0x9c*3/0xa0:f32}, 0x68:i32{=0}, 0x6c:ptr[0x20]:{0:u32[0..0x10], 0xc:ptr[0x20]:bytes}}, 0x00a539bc:ptr[0x100]:{0x30:i32[0..4], 0x34:i32[0..4]}, 0x00a51fd8*3/4:nptr[0x41a0]:layout=chain_0048e020, 0x00a96a8c:u8{=1,1,1,0}, 0x00a96a88:u32{=0}, 0x00aa1b54:u8{=0,1}, 0x00aa1b56:u8{=0}, 0x00a94bac:i32{=0}, 0x00a9f520:i32{=0}, 0x00a9f524:i32{=0}, 0x00679be4:u32{=0,0x66fef0,0x67030c,0x67553c}, 0x00aa1ae8:ptr[0x550]:f32[-100..100], 0x00aa0820:ptr[0x110]:f32[-100..100], 0x00663aa0:u8{=0,1}, 0x007c2e82:u8{=0,1}, 0x0066d814:u32[1000..1010], 0x00a96a84:u32[1000..1010], 0x00a96a98:u32[1000..1010], 0x00a96a94:u32[0..2000], 0x007ad8b8:u32[0..2000], 0x00679d30:u32{=0,0x66fef0,0x67030c,0x67553c}}; corr={0x00a96a98:copy_always[0x0066d814]}")

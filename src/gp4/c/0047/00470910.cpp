#include <gp4/gp4.h>

#define g_nCockpitDisp_IsPlayerCar     GP4_GLOBAL(int32_t, 0x008660b8)
#define g_nCockpitDisp_CarPerformance  GP4_GLOBAL(int32_t, 0x008660bc)
#define g_nCockpitDisp_DifficultyLevel GP4_GLOBAL(int32_t, 0x008660c0)
#define g_dwFlagLamps_CockpitMask      GP4_GLOBAL(int32_t, 0x008660c4)
#define DAT_008660cc                   GP4_GLOBAL(int32_t, 0x008660cc)
#define g_anLcdDisp_LapsChars_3        GP4_ARRAY(int32_t, 0x008660d0)
#define g_anLcdDisp_TimeChars_6        GP4_ARRAY(int32_t, 0x008660dc)
#define g_anLcdDisp_FuelChars_4        GP4_ARRAY(int32_t, 0x008660f8)
#define DAT_00866108                   GP4_GLOBAL(int32_t, 0x00866108)
#define g_anLcdDisp_EngineTempChars_3  GP4_ARRAY(int32_t, 0x0086610c)
#define g_nLcdDisp_Position            GP4_GLOBAL(int32_t, 0x00866124)
#define g_nCockpitDisp_SuggestedGear   GP4_GLOBAL(int32_t, 0x00866128)
#define g_nCockpitDisp_GearPlus1       GP4_GLOBAL(int32_t, 0x0086612c)
#define g_dwCockpitDisp_DrvAidIconBits GP4_GLOBAL(uint32_t, 0x00866134)
#define g_dwCockpitDisp_RevLightBits   GP4_GLOBAL(uint16_t, 0x00866138)
#define g_dwBridgeVar_87C              GP4_GLOBAL(int32_t, 0x00a6987c)

#pragma pack(push, 1)
struct CockpitDisplay {
    uint8_t  Unknown00[0x44];
    int32_t  Value044;
    uint8_t  Unknown048[0xa01];
    uint8_t  PositionDigits[0xe];    // 0xa49..0xa56: shown flag, tens lamp, ones lamp
    uint8_t  Unknown0a57[0x4a];
    uint8_t  GearPlus1Lamps[9];      // 0xaa1..0xaa9
    uint8_t  SpeedDigitLamps[0x18];  // 0xaaa..0xac1: three BCD digit lamps
    uint8_t  PerformanceLamps[4];    // 0xac2..0xac5
    uint8_t  SuggestedGearLamps[8];  // 0xac6..0xacd
    uint8_t  Unknown0ace[0xa];
    uint8_t  PlayerCarLamps[3];      // 0xad8..0xada
    uint8_t  Unknown0adb[0xd];
    uint8_t  WarningLamps[3];        // 0xae8..0xaea
    uint8_t  Unknown0aeb[0x17d];
    int32_t  Position0c68;
    int32_t  Value0c6c;
    uint8_t  Unknown0c70[8];
    int32_t  Performance0c78;
    uint8_t  Unknown0c7c[4];
    int32_t  IsPlayerCar0c80;
    uint8_t  Unknown0c84[0x1c];
};
#pragma pack(pop)

static_assert(sizeof(CockpitDisplay) == 0xca0, "CockpitDisplay size");

// Copies the shared LCD/cockpit display state into this display record: clears the lamp bit
// fields, lights the current gear, speed BCD digits, suggested gear, position digits and the
// car-performance/player-car/damage selectors, then decodes the button/flag/difficulty masks
// through the per-field helpers, passes `slot` to 0x00470110 and stores `mode` at +0x44 (which
// is also the return value).
// FUNCTION: GP4 0x00470910
int32_t __fastcall CockpitUpdate(CockpitDisplay* self, void* /*edx*/, int32_t mode, int32_t slot) {
    uint8_t* const b = reinterpret_cast<uint8_t*>(self);

    const int32_t gearLamp = g_nCockpitDisp_GearPlus1 + 0xd9;
    for (int i = 0; i < 9; ++i) {
        self->GearPlus1Lamps[i] = 0;
    }
    if (gearLamp != -1 && gearLamp <= 0xe1) {
        b[gearLamp + 0x9c8] = 1;
    }
    gp4::thiscall_<0x004702c0, void>(self, static_cast<int32_t>(g_dwCockpitDisp_DrvAidIconBits & 0xffff));
    gp4::thiscall_<0x00470860, void>(self, static_cast<int32_t>(g_dwCockpitDisp_RevLightBits));
    {
        gp4::Regs r = {};
        gp4::call_regs(0x00515141, r);   // HUD_CalcViewCarSpeedBCD
    }
    const int32_t speedBcd = g_dwBridgeVar_87C;
    for (int i = 0; i < 6; ++i) {
        reinterpret_cast<uint32_t*>(b + 0xaaa)[i] = 0;
    }
    if (speedBcd != -1) {
        b[((speedBcd >> 8) & 0xf) + 0xaaa] = 1;
        b[((speedBcd >> 4) & 0xf) + 0xaae] = 1;
        b[(speedBcd & 0xf) + 0xab8] = 1;
    }
    const int32_t suggested = g_nCockpitDisp_SuggestedGear;
    for (int i = 0; i < 8; ++i) {
        self->SuggestedGearLamps[i] = 0;
    }
    if (suggested != -1) {
        if (suggested == 9) {
            self->SuggestedGearLamps[7] = 1;
        } else if (suggested != 0 && suggested != 1 &&
                   static_cast<uint32_t>(suggested + 0xfc) <= 0x105) {
            b[suggested + 0xac4] = 1;
        }
    }
    gp4::thiscall_<0x004703a0, void>(self, g_anLcdDisp_FuelChars_4[0], g_anLcdDisp_FuelChars_4[1],
                                     g_anLcdDisp_FuelChars_4[2], g_anLcdDisp_FuelChars_4[3]);
    gp4::thiscall_<0x004704c0, void>(self, DAT_00866108, g_anLcdDisp_EngineTempChars_3[0],
                                     g_anLcdDisp_EngineTempChars_3[1], g_anLcdDisp_EngineTempChars_3[2]);
    gp4::thiscall_<0x00470580, void>(self, g_anLcdDisp_LapsChars_3[0], g_anLcdDisp_LapsChars_3[1],
                                     g_anLcdDisp_LapsChars_3[2]);
    gp4::thiscall_<0x00470630, void>(self, g_anLcdDisp_TimeChars_6[0], g_anLcdDisp_TimeChars_6[1],
                                     g_anLcdDisp_TimeChars_6[2], g_anLcdDisp_TimeChars_6[3],
                                     g_anLcdDisp_TimeChars_6[4], g_anLcdDisp_TimeChars_6[5]);
    const int32_t position = g_nLcdDisp_Position;
    self->Position0c68 = position;
    for (int i = 0; i < 14; ++i) {
        self->PositionDigits[i] = 0;
    }
    if (position != -1) {
        self->PositionDigits[0] = 1;
        if (self->Position0c68 != 0) {
            const int32_t tens = self->Position0c68 / 10;
            if (static_cast<uint32_t>(tens) <= 9) {
                b[tens + 0xa4a] = 1;
                b[self->Position0c68 % 10 + 0xa4d] = 1;
            }
        }
    }
    const int32_t warning = DAT_008660cc;
    self->WarningLamps[0] = 0;
    self->Value0c6c = warning;
    self->WarningLamps[1] = 0;
    self->WarningLamps[2] = 0;
    if (warning != -1 && warning != 0) {
        if (warning == 1) {
            self->WarningLamps[1] = 1;
        } else if (warning == 2) {
            self->WarningLamps[2] = 1;
        }
    }
    {
        gp4::Regs r = {};
        gp4::call_regs(0x0051637d, r);   // HudBridge_GetViewCarDamageWarnWord
    }
    gp4::thiscall_<0x00470130, void>(self, g_dwBridgeVar_87C);
    gp4::thiscall_<0x004707e0, void>(self, g_dwFlagLamps_CockpitMask);
    gp4::thiscall_<0x00470200, void>(self, g_nCockpitDisp_DifficultyLevel);
    const int32_t performance = g_nCockpitDisp_CarPerformance;
    self->PerformanceLamps[0] = 0;
    self->Performance0c78 = performance;
    self->PerformanceLamps[1] = 0;
    self->PerformanceLamps[2] = 0;
    self->PerformanceLamps[3] = 0;
    if (performance != -1) {
        if (performance == 0) {
            self->PerformanceLamps[1] = 1;
        }
        if (performance == 1) {
            self->PerformanceLamps[2] = 1;
        }
        if (performance == 2) {
            self->PerformanceLamps[3] = 1;
        }
    }
    const int32_t isPlayerCar = g_nCockpitDisp_IsPlayerCar;
    self->PlayerCarLamps[0] = 0;
    self->IsPlayerCar0c80 = isPlayerCar;
    self->PlayerCarLamps[1] = 0;
    self->PlayerCarLamps[2] = 0;
    if (isPlayerCar != -1) {
        if (isPlayerCar == 0) {
            self->PlayerCarLamps[0] = 1;
        }
        if (isPlayerCar == 1) {
            self->PlayerCarLamps[1] = 1;
        }
    }
    gp4::thiscall_<0x00470110, void>(self, slot);
    self->Value044 = mode;
    return mode;
}
GP4_IMPL(0x00470910, CockpitUpdate,
    "thiscall(ptr[0xca0]:{*bytes, 0xc3c:i32{=-1,0x20,0x30,0x31,0x39,0x41}, 0xc40:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0xc44:i32{=-1,0x20,0x30,0x31,0x39,0x41}, 0xc48:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0xc4c:i32{=-1,0x20,0x30,0x35,0x39,0x41}}, i32, i32[-8..20]) -> i32; globals=fuzz:i32+layout=ptr_00679d30+order_00418f8f+carst_0040f6d0; gfields={0x0086612c:i32{=-2721,-2500,-218,-217,-216,-100,-1,0,4,8,9,20}, 0x00866134:i32{=0,1,2,0x1234,0x4000,0x8000,0xffff}, 0x00866128:i32{=-300,-253,-252,-100,-1,0,1,2,5,8,9,10}, 0x008660f8:i32{=-1,0x20,0x2d,0x30,0x35,0x39,0x41}, 0x008660fc:i32{=0x20,0x2d,0x30,0x35,0x39,0x41}, 0x00866100:i32{=0x20,0x2d,0x30,0x35,0x39,0x41}, 0x00866104:i32{=0x20,0x2d,0x30,0x35,0x39,0x41}, 0x00866108:i32{=-1,0,1,5}, 0x0086610c:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0x00866110:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0x00866114:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0x008660d0:i32{=-1,0x20,0x30,0x31,0x39}, 0x008660d4:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0x008660d8:i32{=-1,0x20,0x30,0x35,0x39,0x41}, 0x008660dc:i32{=-1,-0x20,0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x008660e0:i32{=0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x008660e4:i32{=0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x008660e8:i32{=0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x008660ec:i32{=0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x008660f0:i32{=0x20,0x2d,0x2f,0x30,0x39,0x41,0x12d}, 0x00866124:i32{=-1,0,1,5,9,10,42,99,100,-5,-15}, 0x008660cc:i32{=-1,0,1,2,3}, 0x008660c0:i32{=-2,-1,0,1,2,3,4,5,6}, 0x008660bc:i32{=-1,0,1,2,3}, 0x008660b8:i32{=-1,0,1,2}}")

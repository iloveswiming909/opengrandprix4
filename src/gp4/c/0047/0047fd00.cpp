#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005f04b8.h>
#include <gp4/types/Class_005f0758.h>

// Per-view HUD message block, 0x218 bytes, two of them at 0x00a4b430 (filled by
// HudMsgBridge_UpdateAndCopyToViewBlock 0x00481020 and the SkyMess_* setters).
#pragma pack(push, 1)
struct HudViewBlock {
    uint8_t autoOnCountdown;    // 0x00
    uint8_t autoOffCountdown;   // 0x01
    uint8_t autoOn;             // 0x02
    uint8_t networkEscape;      // 0x03
    uint8_t waitPause;          // 0x04
    uint8_t pauseRequest;       // 0x05
    uint8_t Unknown06;
    uint8_t quicklapsOver;      // 0x07
    uint8_t raceOver;           // 0x08
    uint8_t practiceOver;       // 0x09
    uint8_t warmupOver;         // 0x0a
    uint8_t Unknown0b[0x0d];
    uint8_t qualifyingOver;     // 0x18
    uint8_t Unknown19[7];
    uint8_t deltaOn;            // 0x20
    uint8_t deltaMode1;         // 0x21
    uint8_t deltaMode2;         // 0x22
    char deltaText[0x41];       // 0x23
    int32_t deltaValue;         // 0x64
    uint8_t msgOn;              // 0x68
    uint8_t Unknown69[3];
    int32_t msgValue;           // 0x6c
    char msgText[0x40];         // 0x70
    uint8_t ridingOn;           // 0xb0
    uint8_t ridingMode1;        // 0xb1
    uint8_t ridingMode2;        // 0xb2
    char ridingName[0x40];      // 0xb3
    uint8_t ridingPositionOn;   // 0xf3
    uint32_t ridingPosition;    // 0xf4
    uint8_t fastestLapOn;       // 0xf8
    uint8_t Unknownf9[3];
    int32_t fastestLapTime;     // 0xfc
    char fastestLapName[0x40];  // 0x100
    uint8_t carIsOutOn;         // 0x140
    char carIsOutName[0x40];    // 0x141
    uint8_t carIsOutNameOn;     // 0x181
    uint8_t raceWonOn;          // 0x182
    uint8_t raceWonNameOn;      // 0x183
    char raceWonName[0x40];     // 0x184
    uint8_t inPitsOn;           // 0x1c4
    uint8_t inPitsNameOn;       // 0x1c5
    char inPitsName[0x42];      // 0x1c6
    uint32_t inPitsPosition;    // 0x208
    uint8_t perfOn;             // 0x20c
    uint8_t Unknown20d[3];
    uint32_t perfPercent;       // 0x210
    uint8_t Unknown214[4];
};

typedef uint16_t WideChar;

// The object CGP4SkyText_Ctor (0x0047f430) builds. Each label is a pointer to the text's pointer; the
// comments give the names the constructor looks up in the .uni text file.
struct CGP4SkyText {
    Class_005f0758 clock;               // 0x00 embedded time formatter (vtable 0x005f0818)
    Class_005f04b8* renderQueue;        // 0x30
    void* fontManager;                  // 0x34
    WideChar** pausedText;              // 0x38 TEXT_SKYMESS_PAUSED
    WideChar** autoOnCountdownText;     // 0x3c TEXT_SKYMESS_AUTO_ON
    WideChar** autoOffCountdownText;    // 0x40 TEXT_SKYMESS_AUTO_OFF
    WideChar** autoText;                // 0x44 TEXT_SKYMESS_AUTO
    WideChar** networkEscapeText;       // 0x48 TEXT_SKYMESS_NETWORK_ESCAPE
    WideChar** waitPauseText;           // 0x4c TEXT_SKYMESS_WAIT_PAUSE
    WideChar** pauseRequestText;        // 0x50 TEXT_SKYMESS_PAUSE_REQ
    WideChar** poleSplitText;           // 0x54 TEXT_MESS_POLE_SPLIT_TIME
    WideChar** poleLapText;             // 0x58 TEXT_MESS_POLE_LAPTIME
    WideChar** ridingWithText;          // 0x5c TEXT_MESS_RIDING_WITH
    WideChar** viewText;                // 0x60 TEXT_MESS_VIEW
    WideChar** fastestLapText;          // 0x64 TEXT_MESS_FASTLAP
    WideChar** isOutText;               // 0x68 TEXT_MESS_IS_OUT
    WideChar** raceWonText;             // 0x6c TEXT_MESS_RACE_WON
    WideChar** inPitsText;              // 0x70 TEXT_MESS_INPITS
    WideChar** occupancyText;           // 0x74 TEXT_MESS_OCCUPY
    WideChar** quicklapsOverText;       // 0x78 TEXT_SKYMESS_QUICKLAPS_OVER
    WideChar** raceOverText;            // 0x7c TEXT_SKYMESS_RACEOVER
    WideChar** practiceOverText;        // 0x80 TEXT_SKYMESS_FREE_OVER
    WideChar** warmupOverText;          // 0x84 TEXT_SKYMESS_PRE_OVER
    WideChar** qualifyingOverText;      // 0x88 TEXT_SKYMESS_QUAL_OVER
    uint8_t Unknown8c[8];
    WideChar text[0x100];               // 0x94
    WideChar timeText[0x100];           // 0x294
};
#pragma pack(pop)

typedef void(__fastcall* SetTimeFn)(Class_005f0758*, void*, int32_t);

#define HUD_VIEW GP4_GLOBAL(int32_t, 0x00a4df50)
#define HUD_BLOCK (GP4_ARRAY(HudViewBlock, 0x00a4b430)[HUD_VIEW])
#define DAT_00a4b860 GP4_GLOBAL(uint8_t, 0x00a4b860)
#define g_nSkyMess_CountdownMs GP4_GLOBAL(int32_t, 0x00a4b428)
#define g_bTwoPlayer_SecondHumanEnabled GP4_GLOBAL(uint8_t, 0x007c2e6c)
#define g_bStartLights_HudShown GP4_GLOBAL(uint8_t, 0x0088ff46)
#define g_dwBridgeVar_878 GP4_GLOBAL(uint32_t, 0x00a69878)
#define g_dwBridgeVar_87C GP4_GLOBAL(int32_t, 0x00a6987c)
#define DAT_00ae6620 GP4_GLOBAL(uint32_t, 0x00ae6620)
#define DAT_00ae6624 GP4_GLOBAL(uint32_t, 0x00ae6624)
#define DAT_005f08e8 GP4_GLOBAL(float, 0x005f08e8)
#define DAT_005f08ec GP4_GLOBAL(float, 0x005f08ec)
#define DAT_005f08f0 GP4_GLOBAL(float, 0x005f08f0)

static const int kFont = 2;

// Horizontal text scale: `factor` times the screen's aspect ratio on screens at least twice as wide as
// high, otherwise 0 (the font then uses the vertical scale for both directions).
static float WideScreenScale(float factor) {
    const uint32_t width = DAT_00ae6620;
    const uint32_t height = DAT_00ae6624;
    if (width / height < 2) {
        return 0.0f;
    }
    return gp4::x87::narrow_f32(gp4::x87::ext_i64((int64_t)(uint64_t)width) * gp4::x87::ext_f32(factor) /
                                gp4::x87::ext_i32((int32_t)height));
}

static void SetFontScale(CGP4SkyText* self, float scale, float wideScale) {
    gp4::thiscall_<0x00477980, void>(self->fontManager, kFont, scale, wideScale);
}

static void DrawLine(CGP4SkyText* self, float y, const WideChar* text) {
    gp4::thiscall_<0x00477950, int32_t>(self->fontManager, 0.5f, y, 0, kFont, text, 1);
}

// Widens an 8-bit string; one that does not fit the 0x100-character buffer becomes empty.
static void Widen(WideChar* out, const char* in) {
    int size = 0;
    while (in[size] != '\0') {
        ++size;
    }
    ++size;
    if (size > 0x100) {
        out[0] = 0;
        return;
    }
    for (int i = 0; i < size; ++i) {
        out[i] = (uint8_t)in[i];
    }
}

// Draws a label with the character after its marker (the string at 0x006434ac) replaced by the
// countdown's seconds digit.
static void DrawCountdown(CGP4SkyText* self, WideChar** label) {
    const uint32_t length = gp4::cdecl_<0x005dd3d4, uint32_t>(*label) & 0xffff;
    WideChar* text = self->text;
    gp4::cdecl_<0x005dd43b, WideChar*>(text, *label, length);
    text[length] = 0;
    WideChar* marker = gp4::cdecl_<0x005dd3fa, WideChar*>(text, GP4_ARRAY(const WideChar, 0x006434ac));
    if (marker != nullptr) {
        marker[1] = (WideChar)((int8_t)(g_nSkyMess_CountdownMs / 1000) + '0');
        DrawLine(self, 0.22f, text);
    }
}

// "m:ss.mmm", or "-:--.---" above ten minutes.
static void FormatLapTime(char* out, int32_t time) {
    if (time > 600000) {
        gp4::cdecl_<0x005db088, int>(out, GP4_ARRAY(const char, 0x006408b4));
        return;
    }
    uint32_t rest = (uint32_t)time;
    uint32_t minutes = 0;
    if (rest >= 60000) {
        minutes = rest / 60000;
        rest -= minutes * 60000;
    }
    uint32_t seconds = 0;
    if (rest >= 1000) {
        seconds = rest / 1000;
        rest -= seconds * 1000;
    }
    gp4::cdecl_<0x005db088, int>(out, GP4_ARRAY(const char, 0x006408a4), minutes, seconds, rest);
}

// "mm:ss.mmm" of a gap. The original removes the hours wrongly: it subtracts
// rest / 60 * 60 * 1000 * 60 * 60 * 1000 (an unbracketed hour constant), which wraps in 32 bits.
static void FormatGap(char* out, int32_t rest) {
    if (rest >= 3600000) {
        rest = (int32_t)((uint32_t)rest - (uint32_t)(rest / 60) * 1251635200u);
    }
    int32_t minutes = 0;
    if (rest >= 60000) {
        minutes = rest / 60000;
        rest -= minutes * 60000;
    }
    int32_t seconds = 0;
    if (rest >= 1000) {
        seconds = rest / 1000;
        rest -= seconds * 1000;
    }
    gp4::cdecl_<0x005db088, int>(out, GP4_ARRAY(const char, 0x0064387c), minutes, seconds, rest);
}

#define SWPRINTF gp4::cdecl_<0x005dd478, int>
#define WIDE_FORMAT(addr) GP4_ARRAY(const WideChar, addr)

// Draws the messages of the current view (HUD_VIEW): the autopilot, network and pause messages always,
// and with `showRaceMessages` the race ones; `showPitClock` == 1 adds the pit stop stopwatch.
// The spec never gives a name of 0x100 characters or more (the game's fields hold 0x40), so Widen's
// "too long" path is not exercised.
// FUNCTION: GP4 0x0047fd00
void __fastcall CGP4SkyText_Draw(CGP4SkyText* self, void* /*edx*/, uint8_t showRaceMessages,
                                 uint8_t showPitClock) {
    char timeBuffer[0x40];
    WideChar line[0x80];

    if (DAT_00a4b860 != 0) {
        return;
    }
    gp4::thiscall_<0x0044cc80, int32_t>(self->renderQueue);
    gp4::thiscall_<0x004779a0, void>(self->fontManager, kFont, 1);
    gp4::thiscall_<0x00477a00, void>(self->fontManager, kFont, 1);
    gp4::thiscall_<0x004778a0, void>(self->fontManager, kFont, 0xffae00);

    if (HUD_BLOCK.autoOnCountdown != 0 && HUD_BLOCK.raceOver == 0) {
        DrawCountdown(self, self->autoOnCountdownText);
    }
    if (HUD_BLOCK.autoOffCountdown != 0) {
        DrawCountdown(self, self->autoOffCountdownText);
    }
    if (HUD_BLOCK.autoOn != 0 && HUD_BLOCK.raceOver == 0) {
        DrawLine(self, 0.22f, *self->autoText);
    }
    if (HUD_BLOCK.networkEscape != 0) {
        DrawLine(self, 0.22f, *self->networkEscapeText);
    }
    if (HUD_BLOCK.waitPause != 0) {
        DrawLine(self, 0.22f, *self->waitPauseText);
    }
    if (HUD_BLOCK.pauseRequest != 0) {
        DrawLine(self, 0.22f, *self->pauseRequestText);
    }

    if (HUD_BLOCK.perfOn != 0) {
        SWPRINTF(line, WIDE_FORMAT(0x006438d4), *self->occupancyText, HUD_BLOCK.perfPercent);
        if (g_bTwoPlayer_SecondHumanEnabled != 0) {
            if (HUD_VIEW == 0) {
                SetFontScale(self, 1.5f, WideScreenScale(DAT_005f08f0));
                DrawLine(self, 0.28f, line);
                SetFontScale(self, 2.0f, WideScreenScale(2.0f));
            }
        } else {
            SetFontScale(self, 2.0f, WideScreenScale(2.0f));
            DrawLine(self, 0.28f, line);
        }
    }

    if (HUD_BLOCK.practiceOver != 0) {
        SetFontScale(self, 1.5f, WideScreenScale(DAT_005f08f0));
        DrawLine(self, 0.22f, *self->practiceOverText);
    }
    if (HUD_BLOCK.warmupOver != 0) {
        SetFontScale(self, 1.5f, WideScreenScale(DAT_005f08f0));
        DrawLine(self, 0.22f, *self->warmupOverText);
    }
    if (HUD_BLOCK.qualifyingOver != 0) {
        SetFontScale(self, 1.5f, WideScreenScale(DAT_005f08f0));
        DrawLine(self, 0.22f, *self->qualifyingOverText);
    }

    if (showRaceMessages != 0) {
        if (HUD_BLOCK.ridingOn != 0) {
            Widen(self->text, HUD_BLOCK.ridingName);
            if (HUD_BLOCK.ridingMode1 != 0) {
                if (HUD_BLOCK.ridingPositionOn != 0) {
                    SWPRINTF(line, WIDE_FORMAT(0x006438c0), *self->ridingWithText, self->text,
                             HUD_BLOCK.ridingPosition);
                } else {
                    SWPRINTF(line, WIDE_FORMAT(0x006438b4), *self->ridingWithText, self->text);
                }
            } else if (HUD_BLOCK.ridingPositionOn != 0) {
                SWPRINTF(line, WIDE_FORMAT(0x006438c0), *self->viewText, self->text,
                         HUD_BLOCK.ridingPosition);
            } else {
                SWPRINTF(line, WIDE_FORMAT(0x006438b4), *self->viewText, self->text);
            }
            if (g_bStartLights_HudShown == 0) {
                SetFontScale(self, 1.5f, WideScreenScale(DAT_005f08f0));
            } else {
                SetFontScale(self, 1.9f, WideScreenScale(DAT_005f08ec));
            }
            DrawLine(self, 0.14f, line);
        }

        if (HUD_BLOCK.carIsOutOn != 0) {
            Widen(self->text, HUD_BLOCK.carIsOutName);
            SWPRINTF(line, WIDE_FORMAT(0x006438a4), self->text, *self->isOutText);
            SetFontScale(self, 1.5f, WideScreenScale(DAT_005f08f0));
            DrawLine(self, 0.14f, line);
        }
        if (HUD_BLOCK.raceWonOn != 0) {
            Widen(self->text, HUD_BLOCK.raceWonName);
            SWPRINTF(line, WIDE_FORMAT(0x006438a4), *self->raceWonText, self->text);
            SetFontScale(self, 1.5f, WideScreenScale(DAT_005f08f0));
            DrawLine(self, 0.14f, line);
        }
        if (HUD_BLOCK.inPitsOn != 0) {
            Widen(self->text, HUD_BLOCK.inPitsName);
            SWPRINTF(line, WIDE_FORMAT(0x006438c0), self->text, *self->inPitsText, HUD_BLOCK.inPitsPosition);
            SetFontScale(self, 2.0f, WideScreenScale(2.0f));
            DrawLine(self, 0.14f, line);
        }
        if (HUD_BLOCK.fastestLapOn != 0) {
            Widen(self->text, HUD_BLOCK.fastestLapName);
            FormatLapTime(timeBuffer, HUD_BLOCK.fastestLapTime);
            Widen(self->timeText, timeBuffer);
            SWPRINTF(line, WIDE_FORMAT(0x0064388c), *self->fastestLapText, self->timeText, self->text);
            SetFontScale(self, 1.6f, WideScreenScale(DAT_005f08e8));
            DrawLine(self, 0.14f, line);
        }
        if (HUD_BLOCK.msgOn != 0) {
            Widen(self->text, HUD_BLOCK.msgText);
            int32_t gap = HUD_BLOCK.msgValue;
            const bool positive = gap >= 0;
            if (!positive) {
                gap = -gap;
            }
            FormatGap(timeBuffer, gap);
            Widen(self->timeText, timeBuffer);
            if (positive) {
                SWPRINTF(line, WIDE_FORMAT(0x00643868), self->text, self->timeText);
            } else {
                SWPRINTF(line, WIDE_FORMAT(0x00643854), self->text, self->timeText);
            }
            SetFontScale(self, 2.0f, WideScreenScale(2.0f));
            DrawLine(self, 0.22f, line);
        }

        gp4::cdecl_<0x0051634b, void>();
        if (showPitClock == 1 && g_dwBridgeVar_878 != 0) {
            const int32_t stopwatch = g_dwBridgeVar_87C;
            gp4::cdecl_<0x005db088, int>(timeBuffer, GP4_ARRAY(const char, 0x00643848), stopwatch / 1000,
                                         stopwatch % 1000);
            Widen(self->text, timeBuffer);
            SWPRINTF(line, WIDE_FORMAT(0x00643840), self->text);
            SetFontScale(self, 2.0f, WideScreenScale(2.0f));
            DrawLine(self, 0.22f, line);
        }

        if (HUD_BLOCK.deltaOn != 0) {
            Widen(self->text, HUD_BLOCK.deltaText);
            (*(SetTimeFn*)self->clock.vtable)(&self->clock, nullptr, HUD_BLOCK.deltaValue);
            FormatLapTime(timeBuffer, HUD_BLOCK.deltaValue);
            Widen(self->timeText, timeBuffer);
            WideChar** label = HUD_BLOCK.deltaMode1 != 0 ? self->poleSplitText : self->poleLapText;
            SWPRINTF(line, WIDE_FORMAT(0x00643828), self->text, *label, self->timeText);
            SetFontScale(self, 2.0f, WideScreenScale(2.0f));
            DrawLine(self, 0.07f, line);
        }

        if (HUD_BLOCK.quicklapsOver != 0) {
            SetFontScale(self, 1.5f, WideScreenScale(DAT_005f08f0));
            DrawLine(self, 0.22f, *self->quicklapsOverText);
        }
        if (HUD_BLOCK.raceOver != 0) {
            SetFontScale(self, 1.5f, WideScreenScale(DAT_005f08f0));
            DrawLine(self, 0.22f, *self->raceOverText);
        }
    }

    gp4::thiscall_<0x004779a0, void>(self->fontManager, kFont, 0);
    gp4::thiscall_<0x00477a00, void>(self->fontManager, kFont, 0);
    gp4::thiscall_<0x004778a0, void>(self->fontManager, kFont, 0xffff00);
    HudViewBlock& block = HUD_BLOCK;
    block.autoOnCountdown = 0;
    block.autoOffCountdown = 0;
    block.autoOn = 0;
    block.networkEscape = 0;
    block.waitPause = 0;
    block.pauseRequest = 0;
}
GP4_IMPL(0x0047fd00, CGP4SkyText_Draw, "thiscall(ptr[0x498]:{0:u32{=0x005f0818}, 4*11/4:u32, 0x30:ptr[0x2ba0]:layout=renderqueue_005f04b8, 0x34:ptr[0xc]:{0:ptr[0x10]:bytes, 4:ptr[0x10]:bytes, 8:ptr[0x4a0]:{*bytes,0:ptr[16]:bytes,4:ptr[16]:bytes,8:ptr[16]:bytes,0xc:ptr[16]:bytes,0x24:f32{=1.0},0x28:f32{=1.0},0x30:i32{=0},0x68*0x100/4:ptr[0x14]:{0:u8[0..3],4:f32[0..1],8:f32[0..1],0xc:f32[0..1],0x10:f32[0..1]},0x468:u32{=2,3,7},0x470:ptr[16]:com=IDirect3DVertexBuffer8,0x474:ptr[0x2060]:{*bytes,8:ptr[16]:com=IDirect3DDevice8,0x1c*6/4:i32[0..0x400],0x34*256/4:u32{=0,1},0x8c:i32{=0,1,2,3},0x434*256/1:u8{0,1,2,0xff},0x44a:u8{=0,0x80},0x554:u32{=0,1,2,3},0x56c:u8{=0,1},0x56d:u8{=0,1},0x574*8/1:u8{0xff,0,1,2},0x58a:u8{=0xff,0xff,3},0x674*256/8:u32{=0,1},0xe74:u8[0..3],0xe78*256/4:u32{=0,1,2},0x1278*256/1:i8[-2..2],0x1378*256/4:u32{=0xffffffff,0,1,2},0x1778*256/8:u32{=0,1},0x177c*256/8:u8[0..7],0x177d*256/8:u8[0..31],0x1f78:u8[0..3],0x1f7c:u32{=0,1},0x1f80:u32{=0,1},0x1f9c:u8{0x80,0x80,1},0x1f9d:u8{=0,1,0x80},0x1fa4:u8{=0,1},0x1fa8:u32{0xa4a260,0x1234,0},0x1fac:u8{=1,0x81},0x1fb0:u32{=0},0x1fc0:u32{=0x1c,0}},0x47c:u8{=0,1},0x47d:u8{=0,1},0x47e:u8{=0,1},0x480:u32,0x484:u32,0x488:u8{0,0x80,0xff},0x489:u8{=0,1}}}, 0x3c*2/4:ptr[4]:{0:u32{=0x006434ac,0x006434ac,0x006438e0}}, 0x44*18/4:ptr[4]:{0*1/4:ptr[0x20]:{0*10/2:u16{=0,0x20,0x41,0x61,0x62,0x63}, 0:u16{=0x41,0x42,0x64}}}, 0x94*0x200/2:u16}, i32{=0,1,1,1,0x100}, i32{=0,1,1}) -> void; globals=layout=state_0044334d+clock_0066d814+sel_0051634b; gfields={0x00a4b430*2/0x218:u8{=0,1}, 0x00a4b431*2/0x218:u8{=0,1}, 0x00a4b432*2/0x218:u8{=0,1}, 0x00a4b433*2/0x218:u8{=0,1}, 0x00a4b434*2/0x218:u8{=0,1}, 0x00a4b435*2/0x218:u8{=0,1}, 0x00a4b437*2/0x218:u8{=0,1}, 0x00a4b438*2/0x218:u8{=0,1}, 0x00a4b439*2/0x218:u8{=0,1}, 0x00a4b43a*2/0x218:u8{=0,1}, 0x00a4b448*2/0x218:u8{=0,1}, 0x00a4b450*2/0x218:u8{=0,1}, 0x00a4b451*2/0x218:u8{=0,1}, 0x00a4b498*2/0x218:u8{=0,1}, 0x00a4b4e0*2/0x218:u8{=0,1}, 0x00a4b4e1*2/0x218:u8{=0,1}, 0x00a4b523*2/0x218:u8{=0,1}, 0x00a4b528*2/0x218:u8{=0,1}, 0x00a4b570*2/0x218:u8{=0,1}, 0x00a4b5b2*2/0x218:u8{=0,1}, 0x00a4b5f4*2/0x218:u8{=0,1}, 0x00a4b63c*2/0x218:u8{=0,1}, 0x00a4b494*2/0x218:u32{=0,1,999,1000,59999,60000,60001,85123,599999,600000,600001,3700000,0x80000000,0xffffffff}, 0x00a4b52c*2/0x218:u32{=0,1,999,1000,59999,60000,60001,85123,599999,600000,600001,3700000,0x80000000,0xffffffff}, 0x00a4b49c*2/0x218:i32{=0,1,0xffffffff,999,1000,1001,59999,60000,61234,3599999,3600000,3700000,7300123,0xffff10ce,0xffc58b7f,0x80000000,0x7fffffff}, 0x00a4b524*2/0x218:u32[0..255], 0x00a4b638*2/0x218:u32[0..255], 0x00a4b640*2/0x218:u32[0..255], 0x00a4b453*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b66b*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b4a0*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b6b8*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b4e3*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b6fb*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b530*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b748*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b571*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b789*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b5b4*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b7cc*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b5f6*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b80e*0xc/1:u8{=0,0x20,0x41,0x42,0x61,0x62,0x7a,0xe9,0xff}, 0x00a4b860:u8{=0,0,0,0,0,0,0,1}, 0x00a4df50:u32{=0,1}, 0x007c2e6c:u8{=0,1}, 0x0088ff46:u8{=0,1}, 0x00ae6620:u32{=640,1024,1280,1600,2560,3200}, 0x00ae6624:u32{=480,600,768,1024}, 0x00a4b428:i32[-2000..20000], 0x009fa9e0:u32{=0,1}}; comfail=off; maxinsn=100000000; wall=1800")

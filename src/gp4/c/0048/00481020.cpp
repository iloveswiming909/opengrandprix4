#include <gp4/gp4.h>

// Per-viewport HUD message blocks of 0x218 bytes at 0x00a4b430: the bridge globals at 0x00a4b328
// are cleared, filled by HudMsg_UpdateAllPerFrame, then copied into the current view's block.
#pragma pack(push, 1)
struct HudViewBlock {
    uint8_t Unknown00[7];
    uint8_t quicklapsOver;      // 0x07
    uint8_t raceOver;           // 0x08
    uint8_t practiceOver;       // 0x09
    uint8_t warmupOver;         // 0x0a
    uint8_t Unknown0b[5];
    uint32_t warmupUntilLo;     // 0x10
    int32_t warmupUntilHi;      // 0x14
    uint8_t qualifyingOver;     // 0x18
    uint8_t pitStopOn;          // 0x19
    uint8_t Unknown1a[2];
    uint32_t pitStopClockMs;    // 0x1c
    uint8_t deltaOn;            // 0x20
    uint8_t deltaMode1;         // 0x21
    uint8_t deltaMode2;         // 0x22
    char deltaText[0x41];       // 0x23
    uint32_t deltaValue;        // 0x64
    uint8_t msgOn;              // 0x68
    uint8_t Unknown69[3];
    uint32_t msgValue;          // 0x6c
    char msgText[0x40];         // 0x70
    uint8_t ridingOn;           // 0xb0
    uint8_t ridingMode1;        // 0xb1
    uint8_t ridingMode2;        // 0xb2
    char ridingName[0x40];      // 0xb3
    uint8_t ridingPositionOn;   // 0xf3
    uint32_t ridingPosition;    // 0xf4
    uint8_t fastestLapOn;       // 0xf8
    uint8_t fastestLapTimeOn;   // 0xf9
    uint8_t Unknownfa[2];
    uint32_t fastestLapTime;    // 0xfc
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
#pragma pack(pop)

#define HUD_BLOCKS GP4_ARRAY(HudViewBlock, 0x00a4b430)
#define HUD_VIEW GP4_GLOBAL(int, 0x00a4b864)

#define COPY_STRING(dst, src)          \
    {                                  \
        char* d = (dst);               \
        const char* s = (src);         \
        char c;                        \
        do {                           \
            c = *s;                    \
            *d = c;                    \
            ++s;                       \
            ++d;                       \
        } while (c != '\0');           \
    }

// FUNCTION: GP4 0x00481020
void __cdecl HudMsgBridge_UpdateAndCopyToViewBlock(gp4::Regs* regs) {
    // Regs routine: esi and edi leave as the callee left them; ecx is the block's byte offset and
    // edx the last value loaded into it (both read by the caller's side).
    if (GP4_GLOBAL(uint8_t, 0x007c2e6c) != 0) {
        HUD_VIEW = GP4_GLOBAL(int, 0x00645950) - 1;
    } else {
        HUD_VIEW = 0;
    }
    GP4_GLOBAL(uint32_t, 0x00a4b328) = 0;
    GP4_GLOBAL(const char*, 0x00a4b32c) = 0;
    GP4_GLOBAL(int, 0x00a4b330) = 0;
    GP4_GLOBAL(uint32_t, 0x00a4b338) = 0;
    GP4_GLOBAL(int, 0x00a4b340) = 0;
    GP4_GLOBAL(uint32_t, 0x00a4b348) = 0;
    GP4_GLOBAL(int, 0x00a4b34c) = 0;
    GP4_GLOBAL(const char*, 0x00a4b358) = 0;
    GP4_GLOBAL(const char*, 0x00a4b35c) = 0;
    GP4_GLOBAL(const char*, 0x00a4b360) = 0;
    GP4_GLOBAL(int, 0x00a4b368) = 0;
    GP4_GLOBAL(int, 0x00a4b36c) = 0;
    GP4_GLOBAL(int, 0x00a4b370) = 0;
    GP4_GLOBAL(int, 0x00a4b374) = 0;
    GP4_GLOBAL(int, 0x00a4b378) = 0;
    gp4::call_regs(0x00517f79, *regs);

    uint32_t pitClock = GP4_GLOBAL(uint32_t, 0x00a4b328);
    int view = HUD_VIEW;
    HudViewBlock* block = &HUD_BLOCKS[view];
    uint32_t edx = pitClock != 0 ? pitClock : (uint32_t)view * 33u;
    if (pitClock != 0) {
        block->pitStopClockMs = pitClock;
        block->pitStopOn = 1;
    } else {
        block->pitStopClockMs = 0;
        block->pitStopOn = 0;
    }

    const char* delta = GP4_GLOBAL(const char*, 0x00a4b32c);
    block->deltaOn = 0;
    if (delta != 0) {
        int until = GP4_GLOBAL(int, 0x0066fd38);
        edx = (uint32_t)until;
        if (until != GP4_GLOBAL(int, 0x0066d814) && until != 0) {
            block->deltaOn = 1;
            COPY_STRING(block->deltaText, delta);
            edx &= 0xffffff00;
            int mode = GP4_GLOBAL(int, 0x00a4b330);
            block->deltaMode1 = 0;
            block->deltaMode2 = 0;
            if (mode == 1) {
                block->deltaMode1 = 1;
            } else if (mode == 2) {
                block->deltaMode2 = 1;
            }
            block->deltaValue = GP4_GLOBAL(uint32_t, 0x00a4b334);
        }
    }

    uint32_t msg = GP4_GLOBAL(uint32_t, 0x00a4b338);
    if (msg != 0) {
        block->msgOn = 1;
        block->msgValue = msg;
        COPY_STRING(block->msgText, GP4_GLOBAL(const char*, 0x00a4b33c));
        edx &= 0xffffff00;
    } else {
        block->msgOn = 0;
    }

    int riding = GP4_GLOBAL(int, 0x00a4b340);
    if (riding != 0) {
        block->ridingOn = 1;
        if (riding == 1) {
            block->ridingMode1 = 1;
        } else {
            block->ridingMode2 = 1;
        }
        COPY_STRING(block->ridingName, GP4_GLOBAL(const char*, 0x00a4b344));
        edx = GP4_GLOBAL(uint32_t, 0x00a4b348);
        block->ridingPosition = edx;
        block->ridingPosition &= 0xff;
        if (block->ridingPosition != 0) {
            block->ridingPositionOn = 1;
        } else {
            block->ridingPositionOn = 0;
        }
    } else {
        block->ridingOn = 0;
        block->ridingMode1 = 0;
        block->ridingMode2 = 0;
    }

    if (GP4_GLOBAL(int, 0x00a4b34c) != 0) {
        block->fastestLapOn = 1;
        block->fastestLapTimeOn = 1;
        block->fastestLapTime = GP4_GLOBAL(uint32_t, 0x00a4b350);
        COPY_STRING(block->fastestLapName, GP4_GLOBAL(const char*, 0x00a4b354));
        edx &= 0xffffff00;
    } else {
        block->fastestLapTimeOn = 0;
        block->fastestLapOn = 0;
    }

    const char* out = GP4_GLOBAL(const char*, 0x00a4b358);
    if (out != 0) {
        block->carIsOutOn = 1;
        COPY_STRING(block->carIsOutName, out);
        edx &= 0xffffff00;
        block->carIsOutNameOn = 1;
    } else {
        block->carIsOutOn = 0;
        block->carIsOutNameOn = 0;
    }

    const char* won = GP4_GLOBAL(const char*, 0x00a4b35c);
    if (won != 0) {
        block->raceWonOn = 1;
        block->raceWonNameOn = 1;
        COPY_STRING(block->raceWonName, won);
        edx &= 0xffffff00;
    } else {
        block->raceWonOn = 0;
        block->raceWonNameOn = 0;
    }

    const char* pits = GP4_GLOBAL(const char*, 0x00a4b360);
    if (pits != 0) {
        block->inPitsOn = 1;
        block->inPitsNameOn = 1;
        COPY_STRING(block->inPitsName, pits);
        edx = GP4_GLOBAL(uint32_t, 0x00a4b364);
        block->inPitsPosition = edx;
        block->inPitsPosition &= 0xff;
    } else {
        block->inPitsOn = 0;
        block->inPitsNameOn = 0;
    }

    if (GP4_GLOBAL(int, 0x00a4b368) != 0) {
        block->raceOver = 1;
    } else {
        block->raceOver = 0;
    }

    if (GP4_GLOBAL(int, 0x00a4b36c) != 0) {
        block->quicklapsOver = 1;
    } else {
        int other = GP4_GLOBAL(int, 0x00a4df50);
        edx = (uint32_t)other * 33u;
        HUD_BLOCKS[other].quicklapsOver = 0;
    }

    if (GP4_GLOBAL(int, 0x00a4b370) != 0) {
        block->practiceOver = 1;
    } else {
        block->practiceOver = 0;
    }

    uint32_t eax;
    if (GP4_GLOBAL(int, 0x00a4b374) != 0) {
        int64_t until = GP4_GLOBAL(int64_t, 0x00a53370) + 3000000;
        block->warmupOver = 1;
        block->warmupUntilLo = (uint32_t)until;
        block->warmupUntilHi = (int32_t)(until >> 32);
        edx = (uint32_t)until;
        eax = (uint32_t)(until >> 32);
    } else {
        int32_t nowHi = GP4_GLOBAL(int32_t, 0x00a53374);
        int32_t untilHi = block->warmupUntilHi;
        edx = nowHi == untilHi ? block->warmupUntilLo : (uint32_t)nowHi;
        eax = nowHi == untilHi ? GP4_GLOBAL(uint32_t, 0x00a53370) : (uint32_t)untilHi;
        if (nowHi > untilHi ||
            (nowHi == untilHi && GP4_GLOBAL(uint32_t, 0x00a53370) > block->warmupUntilLo)) {
            block->warmupOver = 0;
        }
    }

    if (GP4_GLOBAL(int, 0x00a4b378) != 0) {
        block->qualifyingOver = 1;
    } else {
        block->qualifyingOver = 0;
    }

    if (GP4_GLOBAL(uint8_t, 0x00891529) != 0) {
        block->perfOn = 1;
        uint32_t scaled = GP4_GLOBAL(uint32_t, 0x006f2c00) * 100u;
        uint32_t step = GP4_GLOBAL(uint32_t, 0x007ad8b8);
        block->perfPercent = scaled / step;
        edx = scaled % step;
        eax = scaled / step;
    } else {
        block->perfOn = 0;
    }
    regs->eax = eax;
    regs->ecx = (uint32_t)view * 0x218u;
    regs->edx = edx;
}
GP4_IMPL(0x00481020, HudMsgBridge_UpdateAndCopyToViewBlock, "regs() -> (eax, ecx, edx, esi, edi);globals=fuzz:i32; gfields={0x007c2e82:u8{0xff,0,0,0,1}, 0x007ab020:u8{0,2}, 0x007aafd4:u8{0,1}, 0x0066d820:nptr[0x420]:{0x78:u8{0,0x80}}, 0x0066d828:nptr[0x420]:{0x78:u8{0,0x80}}, 0x00852d64:u32, 0x00852d68:u16{0,0x4000,0x6000,0x8000}, 0x0066d7a4:u8{0,1,2}, 0x007c2e75:u8{0xff,0}, 0x007c2ea9:u8{0x44,0,0x80,0x80,0xc0}, 0x00679d30:ptr[0x420]:{0x4c:u32{=5000,7000,100000}, 0x7b:u8{0,0,0,0x20}, 0x82:u8{0x0a,0x0a,0x0a,0}, 0x8d:u8{0,0,0,2}},0x00891520:u8{0,1}, 0x0066d854:u32{=0,1000}, 0x00852d48:u32{=0,0,1000}, 0x00852d44:u32{=0,0,1000,20000}, 0x0066d814:u32{=1000,6000,10000,20000}, 0x0066d84c:u32{=0,0,1000,20000}, 0x0066d850:u32{=0,0,1000,20000}, 0x0066d824:nptr[0x420]:bytes, 0x0066d870:u8{0,1}, 0x0066d818:ptr[0x420]:bytes,0x00852d38:u32{0,1}, 0x0066d8a1:u8{0,1}, 0x0066d8a6:u16{=0,0x41c,0x838,0x564c}, 0x0066d8a8:u16{=0,0x41c,0x838,0x564c}, 0x0066ff6a*22/1052:u8{0,0,0x20,0x80}, 0x0066ff73*22/1052:u8{0,8}, 0x0066ff7d*22/1052:u8{0,0,4,8},0x00645950:u32{=1,2}, 0x007c2e6c:u8{0,1}, 0x00a4df50:u32{=0,1}, 0x00891529:u8{0,1}, 0x007ad8b8:u32{=1,7,1000,65536}, 0x0066fd38:u32{=0,0,0,1000,7}, 0x00a53374:u32{=0,1}, 0x00a4b444:u32{=0,1}, 0x00a4b65c:u32{=0,1}}")

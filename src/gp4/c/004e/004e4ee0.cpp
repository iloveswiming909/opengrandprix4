#include <gp4/gp4.h>

typedef void (__stdcall *OutputDebugStringA_t)(const char* text);

#define DAT_007c2ea9 GP4_GLOBAL(uint8_t, 0x007c2ea9)
#define DAT_00a539bc GP4_GLOBAL(uint32_t, 0x00a539bc)
#define DAT_00a539c0 GP4_GLOBAL(uint32_t, 0x00a539c0)
#define DAT_00a94f70 GP4_ARRAY(uint32_t, 0x00a94f70)
#define DAT_00a95614 GP4_ARRAY(int32_t, 0x00a95614)
#define DAT_00a956e0 GP4_ARRAY(int32_t, 0x00a956e0)
#define DAT_00a95998 GP4_ARRAY(uint8_t, 0x00a95998)
#define DAT_00a959cb GP4_ARRAY(uint8_t, 0x00a959cb)
#define DAT_00a95a10 GP4_ARRAY(uint8_t, 0x00a95a10)
#define DAT_00a95db4 GP4_GLOBAL(uint32_t, 0x00a95db4)
#define DAT_00a95db8 GP4_ARRAY(uint8_t, 0x00a95db8)
#define DAT_00aa1b20 GP4_GLOBAL(int32_t, 0x00aa1b20)
#define DAT_00aa1b40 GP4_GLOBAL(int32_t, 0x00aa1b40)
#define DAT_00aa1b54 GP4_GLOBAL(uint8_t, 0x00aa1b54)
#define DAT_00aa1b56 GP4_GLOBAL(uint8_t, 0x00aa1b56)
#define DAT_00a96b10 GP4_GLOBAL(uint32_t, 0x00a96b10)
#define DAT_00a96b14 GP4_GLOBAL(uint32_t, 0x00a96b14)
#define DAT_00a96b18 GP4_GLOBAL(uint32_t, 0x00a96b18)
#define DAT_00a96b1c GP4_GLOBAL(uint8_t, 0x00a96b1c)
#define DAT_00a96b20 GP4_GLOBAL(uint32_t, 0x00a96b20)
#define DAT_00a96b24 GP4_GLOBAL(uint32_t, 0x00a96b24)
#define DAT_00a96b28 GP4_GLOBAL(uint32_t, 0x00a96b28)

// FUNCTION: GP4 0x004e4ee0
void __cdecl FUN_004e4ee0() {
    const OutputDebugStringA_t debugOut = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    debugOut(GP4_ARRAY(const char, 0x00663d58));

    DAT_00a95db4 = DAT_007c2ea9;
    DAT_00aa1b56 = 1;

    void* const anim = reinterpret_cast<void*>(DAT_00a539bc);
    void* const table = reinterpret_cast<void*>(DAT_00a539c0);

    if (gp4::thiscall_<0x004f97b0, int>(anim) != 0) {
        debugOut(GP4_ARRAY(const char, 0x00663d30));
    }

    gp4::thiscall_<0x004d8a40, int>(table, DAT_00aa1b20, DAT_00aa1b40);
    gp4::thiscall_<0x004d8c30, void>(table);
    gp4::thiscall_<0x004d8d10, int>(table);

    uint8_t* crew = DAT_00a95db8;
    for (int i = 0; i < 22; i++, crew += 0x38) {
        crew[0x00] = 0;
        crew[0x01] = 0;
        crew[0x02] = 0;
        crew[0x14] = 0;
        crew[0x1f] = 0;
        *reinterpret_cast<int32_t*>(crew + 0x20) = -1;
        crew[0x35] = 0;
    }

    const int32_t crewCount = DAT_00aa1b40;
    const int32_t pitCrewCount = DAT_00aa1b20;
    const uint8_t teamPitCrewMode = DAT_00aa1b54;

    if (crewCount > 0) {
        for (int32_t i = 0; i < crewCount; i++) {
            DAT_00a956e0[i] = -1;
            DAT_00a95614[i] = (i < pitCrewCount && teamPitCrewMode == 0) ? 0x1f : 0;
        }
    }

    if (teamPitCrewMode == 0) {
        for (int32_t i = 0; i < 0x16; i++) {
            DAT_00a956e0[i] = i;
        }
    }

    for (int i = 0; i < 0x33; i++) {
        DAT_00a95998[i] = 0;
        DAT_00a959cb[i] = 0;
    }

    DAT_00a96b10 = 0;
    DAT_00a96b14 = 0;
    DAT_00a96b18 = 0;

    const int32_t recoveryCount = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(anim) + 0x38);
    uint8_t* recovery = DAT_00a95a10;
    for (int32_t i = 0; i < recoveryCount; i++, recovery += 0x18) {
        recovery[0x00] = 0;
        *reinterpret_cast<int32_t*>(recovery + 0x08) = -1;
    }

    DAT_00a96b1c = 0;
    DAT_00a96b20 = 0;
    DAT_00a96b24 = 0;
    DAT_00a96b28 = 0;

    for (int i = 0; i < 0x33; i++) {
        DAT_00a95998[i] = 0;
        DAT_00a959cb[i] = 0;
    }

    for (int i = 0; i < 0x13b; i++) {
        DAT_00a94f70[i] = 0;
    }
}
GP4_IMPL(0x004e4ee0, FUN_004e4ee0,
         "cdecl() -> void; gfields={0x007c2ea9:u8[0..3], 0x00a539bc:ptr[0x100]:{0x38:u32[0..21]}, "
         "0x00a539c0:ptr[0x100]:{0x0c:u32[0..4], 0x38:i32[-1..4], 0x44:ptr[0x300]:bytes, "
         "0x48:ptr[0x280]:bytes, 0x4c:u32[0..0x40], 0x50:ptr[0x48]:bytes, 0x58:ptr[0x60]:bytes}, "
         "0x00aa1b20:i32[0..21], 0x00aa1b40:i32[-3..16], 0x00aa1b54:u8{=0,1}}")

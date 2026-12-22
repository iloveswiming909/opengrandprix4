#include <gp4/gp4.h>

#define g_bCrewSys_TeamPitCrewMode GP4_GLOBAL(char, 0x00aa1b54)
#define trackIndex   GP4_GLOBAL(int32_t, 0x007ad894)

#pragma pack(push, 1)
struct Unknown_004fa220 {
    uint8_t  Unknown000[0x183];
    uint8_t  Flag183;            // set when the chosen path/float pair marks "in session"
    uint8_t  Unknown184[0xb8];
    int32_t  Slot23c;            // int read from the stream (fscanf, fmt at 0x00642998)
    char     Path240[0x50];      // "<dir>Race\" or "<dir>Qualifying\"
    char     AnimFile290[0x130]; // "AnimSetup.set" / "AnimSetupMonaco.set" (trackIndex == 6)
    float    Time3c0;            // 8.0 when g_bCrewSys_TeamPitCrewMode, else 15.0
};
#pragma pack(pop)

// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bCrewSys_TeamPitCrewMode.
// FUNCTION: GP4 0x004fa220
int __fastcall FUN_004fa220(Unknown_004fa220* self, void* /*edx*/, void* stream, const char* dir) {
    gp4::cdecl_<0x005dd16e, int>((int)stream, 0x00642998, (int)&self->Slot23c);
    if (g_bCrewSys_TeamPitCrewMode == 0) {
        self->Time3c0 = 15.0f;
    } else {
        self->Time3c0 = 8.0f;
    }
    const char* anim = (trackIndex == 6)
        ? GP4_ARRAY(const char, 0x006669dc)   // "AnimSetupMonaco.set"
        : GP4_ARRAY(const char, 0x006669cc);  // "AnimSetup.set"
    gp4::cdecl_<0x005db088, int>(self->AnimFile290, anim);
    const char* fmt;
    if (self->Slot23c == 0) {
        if (g_bCrewSys_TeamPitCrewMode == 0) {
            self->Flag183 = 1;
            fmt = GP4_ARRAY(const char, 0x006616cc);  // "%sQualifying\"
        } else {
            self->Flag183 = 0;
            fmt = GP4_ARRAY(const char, 0x00661684);  // "%sRace\"
        }
    } else {
        if (g_bCrewSys_TeamPitCrewMode == 0) {
            self->Flag183 = 0;
            fmt = GP4_ARRAY(const char, 0x006616cc);  // "%sQualifying\"
        } else {
            self->Flag183 = 1;
            fmt = GP4_ARRAY(const char, 0x00661684);  // "%sRace\"
        }
    }
    gp4::cdecl_<0x005db088, int>(self->Path240, fmt, (int)dir);
    return 0;
}
GP4_IMPL(0x004fa220, FUN_004fa220, "thiscall(ptr[0x400]:{*bytes, 0x23c:u32{=0,1,0xfffffff9}}, ptr[0x60]:layout=crt_filex, ptr[0x40]:{0*63/1:u8{=65,98,46,0}, 63:u8{=0}}) -> i32; gfields={0x00aa1b54:u8{=0,1}, 0x007ad894:i32[0..10]}")

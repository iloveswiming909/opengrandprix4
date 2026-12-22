#include <gp4/gp4.h>

#define g_pWeatherManager GP4_GLOBAL(uint8_t*, 0x00a53348)
#define g_nWeatherTargetLevel GP4_GLOBAL(int32_t, 0x00a71864)
#define g_nWeatherCommittedPreset GP4_GLOBAL(int32_t, 0x00a71868)
#define g_bWeatherFastBlendRequest GP4_GLOBAL(uint8_t, 0x00a7186c)
#define g_dwWeatherLastChangeTime GP4_GLOBAL(uint32_t, 0x00a71870)

#pragma pack(push, 1)
struct WeatherParams { uint32_t values[9]; };
struct WeatherState {
    uint8_t unused00[0x18];
    WeatherParams current;
    uint8_t unused3c[0xd4 - 0x3c];
    uint32_t nextChangeTime;
    uint8_t unusedD8[0xe8 - 0xd8];
    uint8_t blending;
    uint8_t unusedE9[3];
    uint32_t blendStartTime;
    uint32_t blendDuration;
    WeatherParams blendTarget;
    WeatherParams blendSource;
    int32_t level;
    uint8_t stateMachine[0x14];
    uint8_t autoChange;
};
#pragma pack(pop)

typedef uint32_t(__stdcall* TimeGetTime_t)();

// Moves the weather to a new preset: at once when the target level changes, otherwise (with automatic
// changes on and no blend running) after 180 s. The preset comes from the state machine at +0x140.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004c8af0
void __fastcall UpdateWeatherState(WeatherState* self, void* /*edx*/) {
    uint32_t duration;
    if (g_bWeatherFastBlendRequest) {
        duration = 4000;
        g_bWeatherFastBlendRequest = 0;
    } else {
        duration = 10000;
    }
    uint32_t now = GP4_IAT(TimeGetTime_t, 0x005f036c)();
    if (now < self->nextChangeTime) return;

    if (self->level == g_nWeatherTargetLevel) {
        if (!self->autoChange || self->blending) return;
        uint32_t elapsed = now - g_dwWeatherLastChangeTime;
        if (now < g_dwWeatherLastChangeTime) elapsed--;
        if (elapsed < 180000) return;
        int preset = gp4::thiscall_<0x004c7b50, int>(self->stateMachine, self->level);
        if (g_nWeatherCommittedPreset == preset) return;
        WeatherParams params = *(WeatherParams*)(g_pWeatherManager + 0x18);
        g_dwWeatherLastChangeTime = now;
        gp4::thiscall_<0x004c88c0, void>(self, &params, preset);
        self->blending = 1;
        self->nextChangeTime = now + duration;
        uint32_t start = GP4_IAT(TimeGetTime_t, 0x005f036c)();
        self->blendDuration = duration;
        self->blendTarget = params;
        self->blendStartTime = start;
        self->blendSource = self->current;
        g_nWeatherCommittedPreset = preset;
    } else {
        int target = g_nWeatherTargetLevel;
        self->level = target;
        if (target >= 8) self->level = 7;
        int preset = gp4::thiscall_<0x004c7b50, int>(self->stateMachine, self->level);
        if (g_nWeatherCommittedPreset == preset) return;
        WeatherParams params = *(WeatherParams*)(g_pWeatherManager + 0x18);
        gp4::thiscall_<0x004c88c0, void>(self, &params, preset);
        self->blending = 1;
        self->nextChangeTime = now + duration;
        uint32_t start = GP4_IAT(TimeGetTime_t, 0x005f036c)();
        self->blendDuration = duration;
        self->blendTarget = params;
        self->blendStartTime = start;
        self->blendSource = self->current;
        g_nWeatherCommittedPreset = preset;
    }
}
GP4_IMPL(0x004c8af0, UpdateWeatherState, "thiscall(ptr[0x160]:{*bytes, 0xd4:u32{=0,1,0xffffffff}, 0xe8:u8{=0,0,1}, 0x13c:i32{=0,1,2,7}, 0x140:i32{=0xc,0,1}, 0x148:u32{=0x00b31000}, 0x14c:u32{=0x00b31024}, 0x154:u8{=0,1,1}}) -> void; gfields={0x00a53348:ptr[0x40]:bytes, 0x00a71864:i32{=0,1,2,7,8,9}, 0x00a71868:i32[0..3], 0x00a7186c:u8{=0,1}, 0x00a71870:u32{=0,1,0x80000000,0xffffffff}}")

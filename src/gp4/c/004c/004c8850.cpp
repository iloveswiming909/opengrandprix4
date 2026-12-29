#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Weather_004c8850 {
    uint8_t Unknown00[0x13c];
    uint32_t TargetLevel13c;
    uint8_t Fsm140[0x18];
};
#pragma pack(pop)

#define g_pWeatherManager GP4_GLOBAL(uint32_t, 0x00a53348)
#define g_nWeatherTargetLevel GP4_GLOBAL(uint32_t, 0x00a71864)
#define g_nWeatherCommittedPreset GP4_GLOBAL(uint32_t, 0x00a71868)

// Latches the global weather state 0x00a71864 into the object, steps the weather state machine at
// +0x140 to it, loads the preset for the resulting state from the 9-dword block at +0x18 of the
// record behind 0x00a53348 and records the result in 0x00a71868.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004c8850
void __fastcall CWeatherManager_ApplyTargetStateImmediately(Weather_004c8850* self, void* /*edx*/) {
    uint32_t local[9];
    const uint32_t state = g_nWeatherTargetLevel;
    self->TargetLevel13c = state;
    const int32_t preset = gp4::thiscall_<0x004c7b50, int32_t>(self->Fsm140, static_cast<int32_t>(state));
    const uint32_t* src = reinterpret_cast<const uint32_t*>(
        static_cast<uintptr_t>(g_pWeatherManager) + 0x18u);
    for (int i = 0; i < 9; i++) {
        local[i] = src[i];
    }
    gp4::thiscall_<0x004c88c0, void>(self, local, static_cast<uint32_t>(preset));
    gp4::thiscall_<0x004c8070, void>(self, local, 1);
    g_nWeatherCommittedPreset = static_cast<uint32_t>(preset);
}
GP4_IMPL(0x004c8850, CWeatherManager_ApplyTargetStateImmediately,
         "thiscall(ptr[0x180]:{*bytes, 4:ptr[0x2150]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:ptr[0x200]:bytes, 0xc:nptr[0x200]:{*bytes, 0x1b0:u32{=0}}, "
         "0x10:ptr[0x100]:{0x20:u32{=0}}, 0x44:u32{=0,0xffffffff}, 0xd8:u8{=0,1}, "
         "0x140:i32{=0xc,0,1}, 0x148:u32{=0x00b31000}, 0x14c:u32{=0x00b31024}, 0x154:u8[0..1]}) -> void; "
         "gfields={0x00a53348:ptr[0x40]:{0x18*9/4:f32[-0.25..1.25]}, "
         "0x00a71864:u32[0..12], "
         "0x00a71800*16/4:f32[0.0..1.5], 0x00a71820:f32[0.125..0.75], 0x00a71828*6/4:f32[0.0..255.0], "
         "0x009fb40c:ptr[0x70]:bytes, "
         "0x00b31000:i32{=0xd,0,1,2}, 0x00b31004:i32[0..3], 0x00b31008:i32[0..3], "
         "0x00b3100c:i32{=0xd,0,1,2}, 0x00b31010:i32[0..3], 0x00b31014:i32[0..3], "
         "0x00b31018:i32{=0xd,0,1,2}, 0x00b3101c:i32[0..3], 0x00b31020:i32[0..3]}")

#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct WeatherManager_004c8750 {
    uint8_t Unknown00[8];
    void* Object08;
    uint8_t Unknown0c[0x44 - 0xc];
    int32_t Value44;
    int32_t Value48;
    uint8_t Unknown4c[0x54 - 0x4c];
    uint8_t Data54[0xd8 - 0x54];
    uint8_t ActiveD8;
    uint8_t Unknownd9[3];
    uint32_t StopIndexDC;
    uint32_t CountE0;
    uint32_t IndexE4;
    uint8_t BlendingE8;
    uint8_t Unknowne9[3];
    uint32_t StartTimeEC;
    uint32_t DurationF0;
    uint8_t ParamsF4[0x24];
    uint8_t Params118[0x24];
};
#pragma pack(pop)

typedef uint32_t(__stdcall* TimeGetTime_t)();

// Per frame: while a weather blend is running (+0xe8), interpolates between the two parameter sets by the elapsed
// fraction of the duration and applies the lighting; while +0xd8 is set, refreshes one slice per frame through
// 0x00454010, cycling the index until it reaches the stop index.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004c8750
void __fastcall CWeatherManager_UpdateBlendPerFrame(WeatherManager_004c8750* self, void* /*edx*/) {
    if (self->BlendingE8 != 0) {
        uint32_t now = GP4_IAT(TimeGetTime_t, 0x005f036c)();
        uint32_t start = self->StartTimeEC;
        uint32_t elapsed;
        if (now < start) {
            elapsed = start - now - 1;
        } else {
            elapsed = now - start;
        }
        uint32_t duration = self->DurationF0;
        if (elapsed >= duration) {
            self->BlendingE8 = 0;
            elapsed = duration;
        }
        float t;
        if (duration > 0) {
            t = gp4::x87::narrow_f32(gp4::x87::ext_i64(static_cast<int64_t>(elapsed)) /
                                     gp4::x87::ext_i32(static_cast<int32_t>(duration)));
        } else {
            t = 1.0f;
        }
        uint8_t blended[0x24];
        gp4::cdecl_<0x004c7c80, int32_t>(blended, self->Params118, self->ParamsF4, t);
        gp4::thiscall_<0x004c8070, int32_t>(self, blended, 0);
    }
    if (self->ActiveD8 != 0) {
        gp4::thiscall_<0x00454010, int32_t>(self->Object08, self->Value44, self->Data54, self->Value48,
                                            self->CountE0, self->IndexE4);
        uint32_t index = self->IndexE4 + 1;
        self->IndexE4 = index;
        if (index >= self->CountE0) {
            self->IndexE4 = 0;
        }
        if (self->IndexE4 == self->StopIndexDC) {
            self->ActiveD8 = 0;
        }
    }
}
GP4_IMPL(0x004c8750, CWeatherManager_UpdateBlendPerFrame,
         "thiscall(ptr[0x140]:{*bytes, 4:ptr[0x2150]:{8:ptr[16]:com=IDirect3DDevice8}, 8:ptr[0x2b8]:{*bytes, 0x1ec:u32[0..3], 0x1f0:ptr[0x570]:{*bytes, 4*3/0x1cc:ptr[0x258]:{*bytes, 0x23c:u8{=0,1}, 0x244:f32, 0x248:f32, 0x24c:f32}, 0xc*3/0x1cc:u32{=0,2,0x10,0x12}, 0x24*3/0x1cc:u32{=4,8}, 0x130*3/0x1cc:u32{=0}, 0x134*3/0x1cc:u32{=0}, 0x13c*3/0x1cc:ptr[16]:com=IDirect3DVertexBuffer8, 0x140*3/0x1cc:ptr[16]:com=IDirect3DIndexBuffer8, 0x178*3/0x1cc:u32[0..4], 0x1a0*3/0x1cc:f32, 0x1a4*3/0x1cc:f32, 0x1a8*3/0x1cc:f32, 0x1ac*3/0x1cc:f32, 0x1b0*3/0x1cc:f32, 0x1b4*3/0x1cc:f32}, 0x1f4:u32[0..8], 0x23c:u8{=0,1,1,1}, 0x2a0:ptr[0x200]:bytes, 0x2a8*3/4:u32[0..4]}, 0xc:nptr[0x200]:{*bytes, 0x1b0:u32{=0}}, 0x10:ptr[0x100]:{0x20:u32{=0}}, 0x44:u32{=0,0xffffffff}, 0xd8:u8{=0,1}, 0xdc:u32[0..3], 0xe0:u32[1..4], 0xe4:u32[1..2], 0xe8:u8{=0,1}, 0xec:u32{=0,1000,0x7fffffff,0xffffffff}, 0xf0:u32{=0,1,500,100000,0x7fffffff}, 0xf4*9/4:f32[-0.25..1.25], 0x118*9/4:f32[-0.25..1.25]}) -> void; gfields={0x00a71800*16/4:f32[0.0..1.5], 0x00a71820:f32[0.125..0.75], 0x00a71828*6/4:f32[0.0..255.0], 0x009fb40c:ptr[0x70]:bytes}")

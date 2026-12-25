#include <gp4/gp4.h>

#pragma pack(push, 1)
struct TweenSysEvent {
    int32_t a;
    int32_t b;
    int32_t c;
    int32_t d;
    int32_t e;
    float f[8];
};
#pragma pack(pop)

#define DAT_00a9ed00 GP4_ARRAY(TweenSysEvent, 0x00a9ed00)
#define DAT_00a9f520 GP4_GLOBAL(int32_t, 0x00a9f520)
#define DAT_00a9f524 GP4_GLOBAL(int32_t, 0x00a9f524)

typedef void (__stdcall* OutputDebugStringA_t)(const char*);

// Scans the 40-entry event ring from 0x00a9f520 up to 0x00a9f524 for an entry whose first field
// equals a and whose other twelve fields all differ from the arguments.
// FUNCTION: GP4 0x004f4cf0
bool __stdcall TweenSysEvents_Event(int a, int b, int c, int d, int e, float f0, float f1, float f2,
                                    float f3, float f4, float f5, float f6, float f7)
{
    for (int i = DAT_00a9f520; i != DAT_00a9f524;) {
        const TweenSysEvent& ev = DAT_00a9ed00[i];
        if (ev.a == a && ev.b != b && ev.c != c && ev.d != d && ev.e != e && ev.f[0] != f0 &&
            ev.f[1] != f1 && ev.f[2] != f2 && ev.f[3] != f3 && ev.f[4] != f4 && ev.f[5] != f5 &&
            ev.f[6] != f6 && ev.f[7] != f7) {
            GP4_IAT(OutputDebugStringA_t, 0x5f0290)("TweenSysEvents::Event in buffer.\n");
            return true;
        }
        if (++i >= 40)
            i = 0;
    }
    return false;
}
GP4_IMPL(0x004f4cf0, TweenSysEvents_Event, "stdcall(i32{=0}, i32{=0}, i32{=0}, i32{=0}, i32{=0}, f32{=0.0}, f32{=0.0}, f32{=0.0}, f32{=0.0}, f32{=0.0}, f32{=0.0}, f32{=0.0}, f32{=0.0}) -> u8; gfields={0x00a9f520:u32[0..39], 0x00a9f524:u32[0..39], 0x00a9ed00*40/0x34:u32{=0,1}, 0x00a9ed04*40/0x34:u32{=0,1,2,3,4,5,6,7}, 0x00a9ed08*40/0x34:u32{=0,1,2,3,4,5,6,7}, 0x00a9ed0c*40/0x34:u32{=0,1,2,3,4,5,6,7}, 0x00a9ed10*40/0x34:u32{=0,1,2,3,4,5,6,7}, 0x00a9ed14*40/0x34:f32{=0.0,1.0,2.0,3.0,4.0,5.0,6.0,7.0}, 0x00a9ed18*40/0x34:f32{=0.0,1.0,2.0,3.0,4.0,5.0,6.0,7.0}, 0x00a9ed1c*40/0x34:f32{=0.0,1.0,2.0,3.0,4.0,5.0,6.0,7.0}, 0x00a9ed20*40/0x34:f32{=0.0,1.0,2.0,3.0,4.0,5.0,6.0,7.0}, 0x00a9ed24*40/0x34:f32{=0.0,1.0,2.0,3.0,4.0,5.0,6.0,7.0}, 0x00a9ed28*40/0x34:f32{=0.0,1.0,2.0,3.0,4.0,5.0,6.0,7.0}, 0x00a9ed2c*40/0x34:f32{=0.0,1.0,2.0,3.0,4.0,5.0,6.0,7.0}, 0x00a9ed30*40/0x34:f32{=0.0,1.0,2.0,3.0,4.0,5.0,6.0,7.0}}")

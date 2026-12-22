#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f04d8 GP4_GLOBAL(float, 0x005f04d8)

// The original keeps its temporaries in the caller's argument slots, so the arguments are
// declared as one by-value block: Obj holds the float target, Key the integer difference.
struct Args_004ab6e0 {
    void* Obj;
    uint32_t Key;
    int Offset;
    float Scale;
    float* OutScale;
};

// Search for the scale that brings the callee's result below the target; stops after 8 scalings.
// FUNCTION: GP4 0x004ab6e0
int __cdecl SceneParam_ScaleToTarget(Args_004ab6e0 a) {
    void* const self = a.Obj;
    const uint32_t key = a.Key;
    int first = gp4::thiscall_<0x0048aa70, int>(self, key, a.Scale);
    int target = first - a.Offset;
    a.Key = (uint32_t)target;
    *(float*)&a.Obj = (float)target;
    int r;
    int8_t left = 8;
    for (;;) {
        a.Scale = a.Scale * DAT_005f0424;
        left--;
        r = gp4::thiscall_<0x0048aa70, int>(self, key, a.Scale);
        int d = target - r;
        a.Key = (uint32_t)((d ^ (d >> 31)) - (d >> 31));
        uint16_t sw = gp4::x87::fcom(gp4::x87::ext_i32((int)a.Key) / gp4::x87::ext_f32(*(float*)&a.Obj), gp4::x87::ext_f32(DAT_005f04d8));
        bool lt = (sw & 0x500) == 0x100;
        if ((lt && r < first) || r < target) {
            left = 0;
            if (r < target) break;
        }
        if (left == 0) break;
    }
    *a.OutScale = a.Scale;
    return r;
}
GP4_IMPL(0x004ab6e0, SceneParam_ScaleToTarget,
         "cdecl(ptr[0x4800]:{0x174*25/0x2a0:u8{=0,1}, 0x17c*25/0x2a0:u32{=0,0,1}, 0x194*0x400/4:u32[0..3], 0x1194*0x400/4:u32[0..3], 0x2194*0x400/4:u32[0..3], 0x3194*0x2d0/4:u32[0..3]}, u32[0..3], i32[-3..3], f32[-0.5..1.5], ptr[16]:bytes) -> i32")

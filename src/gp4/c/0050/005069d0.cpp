#include <gp4/gp4.h>
#include <gp4/dinput8.h>

// Scales a force-feedback magnitude by 3/2, clamps to +-10000 and updates the DirectInput effect.
// FUNCTION: GP4 0x005069d0
int __stdcall FF_SetEffect(int device, int a, int b, int c) {
    IDirectInputEffect* effect = (IDirectInputEffect*)GP4_ARRAY(uint32_t, 0x00ae68b8)[device * 10];
    if (effect == nullptr) {
        return device * 5;
    }
    if (GP4_GLOBAL(uint8_t, 0x007a8e0c) != 0) {
        int mode = GP4_ARRAY(int, 0x00ae6acc)[device];
        GP4_GLOBAL(int, 0x00ae6988) = mode;
        int v = (a * 3) / 2;
        if (mode == 1) {
            GP4_GLOBAL(int, 0x00ae69b4) = 0;
            v = (b * 3) / 2;
        } else {
            GP4_GLOBAL(int, 0x00ae69b4) = b;
        }
        if (v >= 10001) v = 10000;
        else if (v < -10000) v = -10000;
        GP4_GLOBAL(int, 0x00ae6af4) = v;
        GP4_GLOBAL(int, 0x00ae69b8) = c;
        return effect->SetParameters(&GP4_GLOBAL(int, 0x00ae696c), 0x20000140);
    }
    return 0;
}
GP4_IMPL(0x005069d0, FF_SetEffect, "stdcall(i32[0..3], i32[-8000..8000], i32[-8000..8000], i32) -> i32; globals=fuzz:i32; gfields={0x00ae68b8*4/40:nptr[16]:com=IDirectInputEffect, 0x007a8e0c:u8{=0,1}, 0x00ae6acc*4/4:u32{=0,1,2}, 0x00ae696c:u32{=0x38}, 0x00ae6988:u32{=1,2}, 0x00ae698c:ptr[0x20]:bytes, 0x00ae6990:ptr[0x20]:bytes, 0x00ae6994:u32{=0}, 0x00ae6998:u32{=4}, 0x00ae699c:ptr[0x10]:bytes}")

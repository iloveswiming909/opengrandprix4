#include <gp4/gp4.h>
#include <gp4/dsound.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

// Refills every streamed channel that has a sound buffer and a channel flag of 1.
// FUNCTION: GP4 0x005ae660
int32_t __fastcall FUN_005ae660(CAAudioDriverDX8EAX* self) {
    for (uint16_t ch = 0; ch < self->channelCount; ch++) {
        if (self->buffers[ch] != 0 && self->channelFlags[ch] == 1) {
            gp4::thiscall_<0x005ae6a0, int32_t>(self, (uint32_t)ch);
        }
    }
    return 0;
}
GP4_IMPL(0x005ae660, FUN_005ae660, "thiscall(ptr[0x290]:{*bytes, 0:ptr[0x40]:{0x3c:u32{=0x005a82b0}}, 0x1c:ptr[8]:layout=crt_filex_pair, 0x20:ptr[8]:u32[0..0x10000], 0x24:ptr[8]:u32{=0,4,0x1000,0x3ff8,0x3ffc}, 0x28:ptr[8]:u32{=0x4000}, 0x2c:ptr[2]:u8{=0,1,1}, 0x30:ptr[2]:u8{=0,1}, 0x36:u16{=0,1,2}, 0x25c:ptr[8]:{0:ptr[16]:com=IDirectSoundBuffer8{length=0x4000}, 4:ptr[16]:com=IDirectSoundBuffer8{length=0x4000}}}) -> i32; comfail=off:IDirectSoundBuffer8::Lock")

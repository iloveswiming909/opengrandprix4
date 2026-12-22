#include <gp4/gp4.h>
#include <string.h>
#include <gp4/dsound.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

typedef int32_t(__fastcall* ChannelMethod_005ae6a0)(CAAudioDriverDX8EAX* self, void* /*edx*/, uint32_t index);

// Refills one streamed channel (index & 0xffff) of the sound engine: computes the free span from
// the channel's last fill position (+0x24) to the buffer's play cursor (wrapped at the stream
// size +0x28, stopping four bytes short of the cursor), locks the buffer there, clears the
// region, reads that much from the channel's file handle (+0x1c) and unlocks. On a short read it
// either loops the file (per-channel flag +0x30 == 1: seek to 0 and read the remainder) or calls
// virtual slot +0x3c (0x005ae8e0, releases the channel). Then it stores the new write position
// modulo +0x28 back into +0x24 and the file position into +0x20.
// FUNCTION: GP4 0x005ae6a0
int32_t __fastcall Channel_StreamRefill(CAAudioDriverDX8EAX* self, void* /*edx*/, int32_t index) {
    const uint32_t ch = (uint32_t)index & 0xffff;
    void** files = GP4_FIELD(void**, self, 0x1c);
    uint32_t* streamPos = GP4_FIELD(uint32_t*, self, 0x20);
    uint32_t* lastPos = GP4_FIELD(uint32_t*, self, 0x24);
    uint32_t* streamSize = GP4_FIELD(uint32_t*, self, 0x28);
    uint8_t* loopFlags = GP4_FIELD(uint8_t*, self, 0x30);
    IDirectSoundBuffer8* buffer = self->buffers[ch];

    uint32_t playCursor = 0;
    uint32_t writeCursor = 0;
    buffer->GetCurrentPosition(&playCursor, &writeCursor);

    int32_t available = (int32_t)(playCursor - lastPos[ch]) - 4;
    if (available < 0) {
        available = (int32_t)(streamSize[ch] - lastPos[ch] - 4 + playCursor);
    }
    if (available != 0) {
        void* ptr1;
        void* ptr2;
        uint32_t len1;
        uint32_t len2;
        uint8_t finished = 0;
        buffer->Lock(lastPos[ch], (uint32_t)available, &ptr1, &len1, &ptr2, &len2, 0);
        if (len1 != 0) {
            memset(ptr1, 0, len1);
            const uint32_t before = gp4::cdecl_<0x004d4770, uint32_t>(files[ch]);
            gp4::cdecl_<0x004d4790, uint32_t>(files[ch], ptr1, len1);
            const uint32_t written = gp4::cdecl_<0x004d4770, uint32_t>(files[ch]) - before;
            if (written < len1) {
                if (loopFlags[ch] == 1) {
                    gp4::cdecl_<0x004d4720, int32_t>(files[ch], 0, 0);
                    gp4::cdecl_<0x004d4790, uint32_t>(files[ch], (uint8_t*)ptr1 + written, len1 - written);
                } else {
                    finished = 1;
                }
            }
        }
        if (len2 != 0) {
            memset(ptr2, 0, len2);
            const uint32_t before = gp4::cdecl_<0x004d4770, uint32_t>(files[ch]);
            gp4::cdecl_<0x004d4790, uint32_t>(files[ch], ptr2, len2);
            const uint32_t written = gp4::cdecl_<0x004d4770, uint32_t>(files[ch]) - before;
            if (written < len2) {
                if (loopFlags[ch] == 1) {
                    gp4::cdecl_<0x004d4720, int32_t>(files[ch], 0, 0);
                    gp4::cdecl_<0x004d4790, uint32_t>(files[ch], (uint8_t*)ptr2 + written, len2 - written);
                } else {
                    finished = 1;
                }
            }
        }
        lastPos[ch] = (lastPos[ch] + len1 + len2) % streamSize[ch];
        streamPos[ch] = gp4::cdecl_<0x004d4770, uint32_t>(files[ch]);
        buffer->Unlock(ptr1, len1, ptr2, len2);
        if (finished == 1) {
            reinterpret_cast<ChannelMethod_005ae6a0>(self->vtable[0x3c / 4])(self, nullptr, (uint32_t)index);
        }
    }
    return 0;
}
GP4_IMPL(0x005ae6a0, Channel_StreamRefill, "thiscall(ptr[0x290]:{*bytes, 0:ptr[0x40]:{0x3c:u32{=0x005a82b0}}, 0x1c:ptr[8]:layout=crt_filex_pair, 0x20:ptr[8]:u32[0..0x10000], 0x24:ptr[8]:u32{=0,4,0x1000,0x3ff8,0x3ffc}, 0x28:ptr[8]:u32{=0x4000}, 0x2c:ptr[2]:u8{=0,1,1}, 0x30:ptr[2]:u8{=0,1}, 0x36:u16{=0,1,2}, 0x25c:ptr[8]:{0:ptr[16]:com=IDirectSoundBuffer8{length=0x4000}, 4:ptr[16]:com=IDirectSoundBuffer8{length=0x4000}}}, i32{=0,1}) -> i32; comfail=off:IDirectSoundBuffer8::Lock")

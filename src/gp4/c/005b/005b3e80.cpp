#include <gp4/gp4.h>
#include <gp4/dsound.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_005b3e80 {
    uint8_t Unknown00[0x1c];
    void** Files1c;
    uint32_t* FilePos20;
    uint32_t* WritePos24;
    uint32_t* BufferSize28;
    uint8_t Unknown2c[4];
    uint8_t* Loop30;
    uint8_t Unknown34[0x25c - 0x34];
    IDirectSoundBuffer** Buffers25c;
};
#pragma pack(pop)

// Refills the streaming DirectSound ring buffer of one channel from its file, from the last write
// position up to four bytes short of the play cursor; a looping channel restarts the file at its end.
// FUNCTION: GP4 0x005b3e80
int32_t __fastcall FUN_005b3e80(Unknown_005b3e80* self, void* /*edx*/, int32_t channel) {
    uint32_t playCursor = 0;
    uint32_t writeCursor = 0;
    void* part1;
    void* part2;
    uint32_t size1;
    uint32_t size2;

    uint32_t position = self->WritePos24[channel];
    self->Buffers25c[channel]->GetCurrentPosition(&playCursor, &writeCursor);
    int32_t bytes = (int32_t)(playCursor - position - 4);
    if (bytes < 0) {
        bytes = self->BufferSize28[channel] - position + playCursor - 4;
    }
    self->Buffers25c[channel]->Lock(position, bytes, &part1, &size1, &part2, &size2, 0);

    if (size1 != 0) {
        memset(part1, 0, size1);
        uint32_t before = gp4::cdecl_<0x004d4770, uint32_t>(self->Files1c[channel]);
        gp4::cdecl_<0x004d4790, uint32_t>(self->Files1c[channel], part1, size1);
        uint32_t got = gp4::cdecl_<0x004d4770, uint32_t>(self->Files1c[channel]) - before;
        if (got < size1 && self->Loop30[channel] == 1) {
            gp4::cdecl_<0x004d4720, int>(self->Files1c[channel], 0, 0);
            gp4::cdecl_<0x004d4790, uint32_t>(self->Files1c[channel], (uint8_t*)part1 + got, size1 - got);
        }
    }
    if (size2 != 0) {
        memset(part2, 0, size2);
        uint32_t before = gp4::cdecl_<0x004d4770, uint32_t>(self->Files1c[channel]);
        gp4::cdecl_<0x004d4790, uint32_t>(self->Files1c[channel], part2, size2);
        uint32_t got = gp4::cdecl_<0x004d4770, uint32_t>(self->Files1c[channel]) - before;
        if (got < size2 && self->Loop30[channel] == 1) {
            gp4::cdecl_<0x004d4720, int>(self->Files1c[channel], 0, 0);
            gp4::cdecl_<0x004d4790, uint32_t>(self->Files1c[channel], (uint8_t*)part2 + got, size2 - got);
        }
    }
    self->WritePos24[channel] = (size1 + size2 + position) % self->BufferSize28[channel];
    self->FilePos20[channel] = gp4::cdecl_<0x004d4770, uint32_t>(self->Files1c[channel]);
    self->Buffers25c[channel]->Unlock(part1, size1, part2, size2);
    return 0;
}
GP4_IMPL(0x005b3e80, FUN_005b3e80,
         "thiscall(ptr[0x2a0]:{0x1c:ptr[0x10]:{0*4/4:u32{=0x009edc80}}, 0x20:ptr[0x10]:bytes, 0x24:ptr[0x10]:{0*4/4:u32{=1,5,0x11,0x21,0x31,0x35,0x39}}, 0x28:ptr[0x10]:{0*4/4:u32{=0x40}}, 0x30:ptr[0x8]:u8{=0,1}, 0x25c:ptr[0x10]:{0*4/4:ptr[16]:com=IDirectSoundBuffer{length=0x40}}}, i32{=0,1,2}) -> i32; globals=layout=crtw_009edc80; gfields={0x009edc80:ptr[0x1000]:bytes, 0x009edc84:u32[0..0x40], 0x009edc8c:u32{=0x49,0x9}, 0x009edc90:u32{=0}, 0x00b47c20:u32{=0x20}, 0x00b47b20:ptr[0x480]:{4:u8{=1}, 8:u32{=1}}}; comfail=off:IDirectSoundBuffer::Lock")

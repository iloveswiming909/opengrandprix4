#include <gp4/gp4.h>
#include <gp4/dsound.h>

#pragma pack(push, 1)
struct Unknown_005b3e40 {
    uint8_t Unknown00[0x2c];
    uint8_t* Playing2c;
    uint8_t Unknown30[0x36 - 0x30];
    uint16_t Count36;
    uint8_t Unknown38[0x25c - 0x38];
    IDirectSoundBuffer** Buffers25c;
};
#pragma pack(pop)

// Refills the ring buffer (0x005b3e80) of every channel that has a buffer and whose playing flag is 1.
// FUNCTION: GP4 0x005b3e40
int32_t __fastcall FUN_005b3e40(Unknown_005b3e40* self, void* /*edx*/) {
    for (int32_t channel = 0; channel < self->Count36; channel++) {
        if (self->Buffers25c[channel] != 0 && self->Playing2c[channel] == 1) {
            gp4::thiscall_<0x005b3e80, int32_t>(self, channel);
        }
    }
    return 0;
}
GP4_IMPL(0x005b3e40, FUN_005b3e40,
         "thiscall(ptr[0x2a0]:{0x1c:ptr[0x10]:{0*4/4:u32{=0x009edc80}}, 0x20:ptr[0x10]:bytes, 0x24:ptr[0x10]:{0*4/4:u32{=1,5,0x11,0x21,0x31,0x35,0x39}}, 0x28:ptr[0x10]:{0*4/4:u32{=0x40}}, 0x2c:ptr[0x8]:u8{=0,1}, 0x30:ptr[0x8]:u8{=0,1}, 0x36:u16{=0,1,2,3}, 0x25c:ptr[0x10]:{0*4/4:nptr[16]:com=IDirectSoundBuffer{length=0x40}}}) -> i32; globals=layout=crtw_009edc80; gfields={0x009edc80:ptr[0x1000]:bytes, 0x009edc84:u32[0..0x40], 0x009edc8c:u32{=0x49,0x9}, 0x009edc90:u32{=0}, 0x00b47c20:u32{=0x20}, 0x00b47b20:ptr[0x480]:{4:u8{=1}, 8:u32{=1}}}; comfail=off:IDirectSoundBuffer::Lock")

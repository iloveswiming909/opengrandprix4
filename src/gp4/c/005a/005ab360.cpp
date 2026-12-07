#include <gp4/gp4.h>

struct Sound_005ab360;
typedef int32_t(__fastcall* SoundSlot28)(Sound_005ab360* sound, void* edx, uint32_t channel);

#pragma pack(push, 1)
struct Sound_005ab360 {
    const uint32_t* Vptr00;
};
struct Unknown_005ab360 {
    uint8_t Unknown00[0x1c];
    Sound_005ab360* Sound1c;
    uint8_t Unknown20[0x34];
    uint16_t Channel54;
    uint8_t Unknown56;
    uint8_t Flag57;
};
#pragma pack(pop)

// When 0x005aaf70 reports 1 in al, sets the byte at +0x57 to 1 and returns virtual slot 0x28
// (vtable +0x28) of the sound object at +0x1c called with the channel word at +0x54;
// otherwise returns 1.
// FUNCTION: GP4 0x005ab360
int32_t __fastcall FUN_005ab360(Unknown_005ab360* self, void* /*edx*/) {
    uint8_t r = gp4::thiscall_<0x005aaf70, uint8_t>(self);
    if (r != 1) {
        return 1;
    }
    Sound_005ab360* sound = self->Sound1c;
    uint16_t channel = self->Channel54;
    self->Flag57 = r;
    const uint32_t* vtable = sound->Vptr00;
    return ((SoundSlot28)vtable[0x28 / 4])(sound, nullptr, channel);
}
// The sound object is the class with vtable 0x005f9eb8 (built by 0x005b2b70); its slot +0x28
// (0x005b41c0), +0x78 (0x005b3cd0) and +0x80 (0x005b3a50) read the DirectSound buffer tables
// at +0x25c/+0x260, the lock byte +0x3c, the flag bytes at [+0x2c] and the channel object at +4.
GP4_IMPL(0x005ab360, FUN_005ab360, "thiscall(ptr[0x100]:{0x1c:ptr[0x290]:{0:u32{=0x005f9eb8}, 4:ptr[0x20]:{0xc:ptr[0x20]:u32{=0,1}, 0x10:ptr[0x20]:bytes}, 0x2c:ptr[0x20]:zero, 0x3c:u8{=0,1}, 0x25c:ptr[0x20]:{0*8/4:nptr[16]:com=IDirectSoundBuffer}, 0x260:ptr[0x20]:{0*8/4:nptr[16]:com=IDirectSoundBuffer}}, 0x3b:u8{=0,1}, 0x54:u16{=0xffff,0,1,7}, 0x56:u8{=0,1,2}, 0x57:u8{=0,2}}) -> i32")

#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0774 GP4_GLOBAL(float, 0x005f0774)

static int32_t Ftol_005aabd0(float v)
{
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(v));
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

// Per-voice update: reads four channel parameters from the object at this+8, pushes the volume and
// frequency to the voice (this-0xc), updates its 3D position when there is a source object at
// this+4, and starts or stops the voice when the playing flag differs from this+0x4a.
// FUNCTION: GP4 0x005aabd0
int32_t __fastcall FUN_005aabd0(uint8_t* self, void* /*edx*/)
{
    uint32_t outPlaying;
    uint32_t outVolume;
    uint32_t outFrequency;
    uint32_t outUnused;
    uint8_t playing;
    float volume;
    float frequency;

    gp4::thiscall_<0x005ac770, int32_t>(*(void**)(self + 8), 0, &outPlaying);
    gp4::thiscall_<0x005ac770, int32_t>(*(void**)(self + 8), 1, &outVolume);
    gp4::thiscall_<0x005ac770, int32_t>(*(void**)(self + 8), 2, &outFrequency);
    gp4::thiscall_<0x005ac770, int32_t>(*(void**)(self + 8), 3, &outUnused);
    gp4::thiscall_<0x005ab610, int32_t>((void*)outPlaying, &playing);
    gp4::thiscall_<0x005ab630, int32_t>((void*)outVolume, &volume);
    gp4::thiscall_<0x005ab630, int32_t>((void*)outFrequency, &frequency);

    if (volume > DAT_005f0774)
        volume = 10000.0f;

    uint8_t* voice = self - 0xc;
    gp4::thiscall_<0x005aad10, int32_t>(voice, Ftol_005aabd0(volume));
    gp4::thiscall_<0x005aada0, int32_t>(voice, Ftol_005aabd0(frequency));

    void* source = *(void**)(self + 4);
    if (source != nullptr) {
        uint32_t x, y, z;
        gp4::thiscall_<0x004d4cf0, int32_t>(source, &x, &y, &z);
        gp4::thiscall_<0x005aa660, int32_t>(voice, x, y, z);
        gp4::thiscall_<0x004d4d20, int32_t>(*(void**)(self + 4), &x, &y, &z);
        gp4::thiscall_<0x005aa930, int32_t>(voice, x, y, z);
    }

    if (self[0x4a] == 0) {
        if (playing == 1)
            gp4::thiscall_<0x005aa570, int32_t>(voice);
    } else if (playing == 0) {
        gp4::thiscall_<0x005aa600, int32_t>(voice);
    }
    return 0;
}
GP4_IMPL(0x005aabd0, FUN_005aabd0, "thiscall(ptr[0x2a0]+0xc:{0x10:nptr[0x40]:bytes, 0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16, 6:u16{=4,8}, 8:ptr[0x40]:{0:ptr[0x20]:{0x10:u32{=0}, 0x14:u8{=0,1,2}}, 4:ptr[0x20]:{0x10:u32{=1}, 0x14:f32{=0,-100.5,9999.5,10000,10001,70000.5,-20000}}, 8:ptr[0x20]:{0x10:u32{=1}, 0x14:f32{=0,100.5,22050.25,44100}}, 0xc:ptr[0x20]:{0x10:u32{=0}}}, 0xc:ptr[0x20]:bytes}, 0x1c:ptr[0x2a0]:{0:u32{=0x005f9eb8}, 0x130*24/4:f32, 4:ptr[0x20]:layout=chan_005b2190, 0x2c:ptr[0x20]:zero, 0x14:ptr[0x100]:bytes, 0x18:ptr[0x80]:{0*32/4:u32{=0}}, 0x20:ptr[0x100]:bytes, 0x25c:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSoundBuffer}, 0x260:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSound3DBuffer}}, 0x2c:f32, 0x30:f32, 0x34:f32, 0x3b:u8{=0,1}, 0x54:u16[0..7], 0x56:u8{=0,1}, 0x70:u16{=0,1,2,3,0xffff}, 0x72:u8{=0,1}, 0x76:u8{=0,1}, 0x8c:i8{=-1,0,-2,-3}, 0x9c:f32[-4..4], 0xa2:u16[0..0x3000]}) -> i32")

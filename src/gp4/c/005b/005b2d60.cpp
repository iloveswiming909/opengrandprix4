#include <gp4/gp4.h>
#include <gp4/dsound.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

#pragma pack(push, 1)
struct WaveFormat {
    uint16_t formatTag;
    uint16_t channels;
    uint32_t samplesPerSec;
    uint32_t avgBytesPerSec;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    uint16_t cbSize;
};

struct BufferDesc {
    uint32_t size;
    uint32_t flags;
    uint32_t bufferBytes;
    uint32_t reserved;
    void* format;
    uint32_t algorithm[4];
};
#pragma pack(pop)

typedef int32_t(__fastcall* SlotFloat)(CAAudioDriverDX8EAX* self, void* edx, float v);
typedef int32_t(__fastcall* SlotTwo)(CAAudioDriverDX8EAX* self, void* edx, int32_t a, int32_t b);

// Vtable 0x005f9eb8 counterpart of 0x005ac930: creates the IDirectSound8, sets the cooperative
// level, makes the primary buffer and its 3D listener, selects 22050 Hz 16-bit stereo and runs
// three virtual setters. Returns 0 or an error code 3000/0xbb9..0xbbd.
// FUNCTION: GP4 0x005b2d60
int32_t __fastcall FUN_005b2d60(CAAudioDriverDX8EAX* self, void* /*edx*/) {
    IDirectSound8** ppDS = reinterpret_cast<IDirectSound8**>(&self->unk_1a4);
    if (gp4::stdcall_<0x005ec51c, int>(0, ppDS, 0) < 0) {  // DirectSoundCreate8
        return 3000;
    }
    if ((*ppDS)->SetCooperativeLevel(*reinterpret_cast<void**>(&self->byteTable[8]), 3) < 0) {
        return 0xbb9;
    }
    BufferDesc* desc = reinterpret_cast<BufferDesc*>(self->pad_1a8);
    for (int i = 0; i < 9; ++i) {
        reinterpret_cast<uint32_t*>(desc)[i] = 0;
    }
    desc->size = sizeof(BufferDesc);
    desc->flags = 0x91;
    if ((*ppDS)->CreateSoundBuffer(desc, &self->object_1cc, 0) < 0) {
        return 0xbba;
    }
    IDirectSoundBuffer8* primary = static_cast<IDirectSoundBuffer8*>(self->object_1cc);
    if (primary->QueryInterface(GP4_ARRAY(const GUID_, 0x005f62d0),
                                reinterpret_cast<void**>(&self->listener)) < 0) {
        return 0xbbb;
    }
    uint32_t* params = reinterpret_cast<uint32_t*>(self->pad_1d4);
    params[0] = 0x40;
    self->listener->GetAllParameters(params);
    WaveFormat format;
    format.formatTag = 1;
    format.channels = 2;
    format.samplesPerSec = 22050;
    format.avgBytesPerSec = 88200;
    format.blockAlign = 4;
    format.bitsPerSample = 16;
    format.cbSize = 0;
    if (static_cast<IDirectSoundBuffer8*>(self->object_1cc)->SetFormat(&format) < 0) {
        return 0xbbd;
    }
    self->flag_03b = 1;
    ((SlotFloat)self->vtable[0x154 / 4])(self, 0, 1.0f);
    ((SlotFloat)self->vtable[0x158 / 4])(self, 0, 1.0f);
    ((SlotTwo)self->vtable[0xe4 / 4])(self, 0, 4, 4);
    return 0;
}
GP4_IMPL(0x005b2d60, FUN_005b2d60,
         "thiscall(ptr[0x290]:{0:ptr[0x160]:{0xe4:u32{=0x005a82a0},0x154:u32{=0x0046b3c0},0x158:u32{=0x0046b3c0}},0x198:u32}) -> i32")

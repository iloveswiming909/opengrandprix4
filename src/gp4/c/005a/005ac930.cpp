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
#pragma pack(pop)

typedef int32_t(__fastcall* SlotFloat)(CAAudioDriverDX8EAX* self, void* edx, float v);
typedef int32_t(__fastcall* SlotTwo)(CAAudioDriverDX8EAX* self, void* edx, int32_t a, int32_t b);

// CAAudioDriverDX8EAX vtable slot 31: enumerates sound devices, creates the IDirectSound8, sets
// the cooperative level, makes the primary buffer and its 3D listener, selects 22050 Hz 16-bit
// stereo, probes EAX and runs three virtual setters. Returns 0 or an error code 3000/0xbb9..0xbbd.
// FUNCTION: GP4 0x005ac930
int32_t __fastcall FUN_005ac930(CAAudioDriverDX8EAX* self, void* /*edx*/) {
    gp4::stdcall_<0x005a49a8, int>(0x005ac920, 0);  // DirectSoundEnumerateA
    self->unk_288 = 0;
    IDirectSound8** ppDS = reinterpret_cast<IDirectSound8**>(&self->unk_1a4);
    if (gp4::stdcall_<0x005ec51c, int>(0, ppDS, 0) < 0) {  // DirectSoundCreate8
        return 3000;
    }
    IDirectSound8* ds = *ppDS;
    if (ds->SetCooperativeLevel(reinterpret_cast<void*>(GP4_FIELD(uint32_t, self, 0x198)), 3) < 0) {
        return 0xbb9;
    }
    uint32_t* desc = reinterpret_cast<uint32_t*>(self->pad_1a8);
    for (int i = 0; i < 9; i++) desc[i] = 0;
    desc[0] = 0x24;
    desc[1] = 0x11;
    ds = *ppDS;
    if (ds->CreateSoundBuffer(desc, &self->object_1cc, nullptr) < 0) {
        return 0xbba;
    }
    IUnknown_* buf = reinterpret_cast<IUnknown_*>(self->object_1cc);
    if (buf->QueryInterface(reinterpret_cast<const GUID_*>(0x005f62d0), reinterpret_cast<void**>(&self->listener)) < 0) {
        return 0xbbb;
    }
    uint32_t* params = reinterpret_cast<uint32_t*>(self->pad_1d4);
    params[0] = 0x40;
    self->listener->GetAllParameters(params);

    WaveFormat fmt;
    fmt.formatTag = 1;
    fmt.channels = 2;
    fmt.samplesPerSec = 0x5622;
    fmt.avgBytesPerSec = 0x15888;
    fmt.blockAlign = 4;
    fmt.bitsPerSample = 0x10;
    fmt.cbSize = 0;
    IDirectSoundBuffer8* primary = reinterpret_cast<IDirectSoundBuffer8*>(self->object_1cc);
    if (primary->SetFormat(&fmt) < 0) {
        return 0xbbd;
    }
    if (gp4::thiscall_<0x005ae370, int>(self) == 0) {
        self->flag_274 = static_cast<uint8_t>(gp4::thiscall_<0x005ae270, int>(self));
    } else {
        self->flag_274 = 0;
    }
    self->unk_288 = self->flag_274;
    ((SlotFloat)self->vtable[0x154 / 4])(self, nullptr, 1.0f);
    ((SlotFloat)self->vtable[0x158 / 4])(self, nullptr, 1.0f);
    ((SlotTwo)self->vtable[0xe4 / 4])(self, nullptr, 4, 4);
    self->flag_03b = 1;
    return 0;
}
GP4_IMPL(0x005ac930, FUN_005ac930, "thiscall(ptr[0x290]:layout=type_CAAudioDriverDX8EAX) -> i32")

#include <gp4/gp4.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>
#include <gp4/dsound.h>

#pragma pack(push, 1)
struct Wfx_ {                  // WAVEFORMATEX
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
};
struct Ds3dBuf_ {              // DS3DBUFFER
    uint32_t dwSize;
    float vPosition[3];
    float vVelocity[3];
    uint32_t dwInsideConeAngle;
    uint32_t dwOutsideConeAngle;
    float vConeOrientation[3];
    int32_t lConeOutsideVolume;
    float flMinDistance;
    float flMaxDistance;
    uint32_t dwMode;
};
struct ChanState_ {            // at +0x20c, inside CAAudioDriverDX8EAX::pad_1d4
    float scale_20c;
    float scale_210;
    int32_t bytes_214;
    Ds3dBuf_ ds3d;             // +0x218
};
struct DsDesc_ {               // DSBUFFERDESC
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwBufferBytes;
    uint32_t dwReserved;
    Wfx_* lpwfxFormat;
    GUID_ guid3DAlgorithm;
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);
typedef void(__fastcall* Method80_t)(CAAudioDriverDX8EAX*, void*, uint32_t);

// Creates a DirectSound buffer for one voice channel: releases the old buffer through virtual
// slot +0x80, builds the DSBUFFERDESC + WAVEFORMATEX, calls IDirectSound8::CreateSoundBuffer into
// the table at +0x25c, and on the 3D path queries the IDirectSound3DBuffer (+0x260) plus the EAX
// property set (+0x278, the pEAXSource table) and resets the channel's 3D parameters (+0x218).
// Called by PlayVoice (0x005acad0). The object vtable is a test stub at slot +0x80.
// FUNCTION: GP4 0x005ad390
int32_t __fastcall CAAudioDriverDX8EAX_CreateChannelBuffer(CAAudioDriverDX8EAX* self, void* /*edx*/, uint32_t id,
        int32_t bufferBytes, int32_t bits, int32_t rate, int32_t /*unused*/,
        uint8_t flag7, uint8_t want3D, int32_t channels) {
    if (self->mode_04c == 0 || self->mode_04c == 1 || self->mode_04c == 2) {
        want3D = 0;
    }
    if (bufferBytes == 0) {
        return 0x36b2;
    }
    if (flag7 == 1) {
        if (want3D == 1) {
            if (self->byteTable[5] == 0) {
                return 1;
            }
        } else if (self->byteTable[4] == 0) {
            return 1;
        }
    }
    const uint32_t ch = id & 0xffff;
    if (self->buffers[ch] != nullptr) {
        reinterpret_cast<Method80_t>(self->vtable[0x20])(self, nullptr, id);
    }

    DsDesc_ desc = {};
    Wfx_ wfx;
    desc.dwSize = 0x24;
    desc.dwFlags = (self->pad_038[1] == 1) ? 0x80a2u : 0xa2u;
    if (flag7 == 1) {
        desc.dwFlags |= 4;
    } else {
        desc.dwFlags |= 8;
    }
    if (want3D == 1) {
        desc.dwFlags |= 0x10;
        desc.guid3DAlgorithm = GP4_GLOBAL(GUID_, 0x005f62a0);
    } else {
        desc.dwFlags |= 0x40;
    }
    desc.dwBufferBytes = bufferBytes;
    const int32_t blockAlign = (bits & 0xff) * (channels & 0xff) / 8;
    wfx.wFormatTag = 1;
    wfx.nChannels = static_cast<uint16_t>(channels & 0xff);
    wfx.nSamplesPerSec = static_cast<uint32_t>(rate);
    wfx.nAvgBytesPerSec = static_cast<uint32_t>(static_cast<uint16_t>(blockAlign) * rate);
    wfx.nBlockAlign = static_cast<uint16_t>(blockAlign);
    wfx.wBitsPerSample = static_cast<uint16_t>(bits & 0xff);
    wfx.cbSize = 0;
    desc.lpwfxFormat = &wfx;

    HRESULT_ hr = reinterpret_cast<IDirectSound8*>(self->unk_1a4)
        ->CreateSoundBuffer(&desc, &self->buffers[ch], nullptr);
    if (hr < 0) {
        return 0xbbc;
    }
    IUnknown_** eaxSource = reinterpret_cast<IUnknown_**>(self->unk_278);
    if (want3D == 1) {
        hr = self->buffers[ch]->QueryInterface(&GP4_GLOBAL(GUID_, 0x005f62c0),
                                             reinterpret_cast<void**>(&self->buffers3d[ch]));
        if (hr < 0) {
            return 0xbbb;
        }
    } else {
        self->buffers3d[ch] = nullptr;
        eaxSource[ch] = nullptr;
    }

    uint32_t caps[5];
    caps[0] = 0x14;
    self->buffers[ch]->GetCaps(caps);

    if (self->flag_274 == 1 && (want3D & self->unk_288) != 0) {
        if (eaxSource[ch] == nullptr) {
            hr = self->buffers3d[ch]->QueryInterface(&GP4_GLOBAL(GUID_, 0x005f62b0),
                                                   reinterpret_cast<void**>(&eaxSource[ch]));
            if (hr < 0) {
                return 0xc81;
            }
        } else {
            GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x009ecf44));
        }
    }

    ChanState_* chan = reinterpret_cast<ChanState_*>(self->pad_1d4 + 0x38);
    chan->bytes_214 = bufferBytes;
    if (want3D != 0) {
        chan->ds3d.dwSize = 0x40;
        self->buffers3d[ch]->GetAllParameters(&chan->ds3d);
        chan->scale_20c = 1.0f;
        chan->scale_210 = 1.0f;
        chan->ds3d.vPosition[0] = 0.0f;
        chan->ds3d.vPosition[1] = 0.0f;
        chan->ds3d.vPosition[2] = 0.0f;
        chan->ds3d.vVelocity[0] = 0.0f;
        chan->ds3d.vVelocity[1] = 0.0f;
        chan->ds3d.vVelocity[2] = 0.0f;
        chan->ds3d.flMinDistance = 1.0f;
        chan->ds3d.flMaxDistance = 1000000000.0f;
        chan->ds3d.dwMode = 0;
        if (self->buffers3d[ch] != nullptr) {
            self->buffers3d[ch]->SetAllParameters(&chan->ds3d, self->unk_264);
        }
        self->buffers3d[ch]->SetMode(0, self->unk_264);
    } else if (self->flag_274 != 0 && self->eaxListener == nullptr) {
        gp4::thiscall_<0x005adc30, int32_t>(self);
    }
    return 0;
}
GP4_IMPL(0x005ad390, CAAudioDriverDX8EAX_CreateChannelBuffer, "thiscall(ptr[0x290]:{0:ptr[0x84]:{0x80:u32{=0x0046b3c0}}, 0x36:u16[0..5], 0x39:u8{=0,1}, 0x4c:i32{=0,1,2,3,3,3}, 0x1a4:ptr[16]:com=IDirectSound8, 0x194:u8{=0,1}, 0x195:u8{=0,1}, 0x25c:ptr[0x40]:i32{=0,0,1}, 0x260:ptr[0x40]:bytes, 0x264:u32{=0,1}, 0x274:u8{=1,2}, 0x278:ptr[0x40]:i32{=0,0,0,1}, 0x284:u32{=0,1}, 0x288:u8{=1}}, i32[0..15], i32{0,0x400,0x1000,0x2000}, i32{8,16}, i32{8000,11025,22050,44100}, i32, i32{=0,1}, i32{=0,1}, i32{1,2}) -> i32")

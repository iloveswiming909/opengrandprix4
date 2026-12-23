#include <gp4/gp4.h>
#include <gp4/dsound.h>

#pragma pack(push, 1)
// DirectSound 3D buffer parameters (DS3DBUFFER).
struct Unknown_005b3620_Params {
    uint32_t dwSize;
    float position[3];
    float velocity[3];
    uint32_t insideConeAngle;
    uint32_t outsideConeAngle;
    float coneOrientation[3];
    int32_t coneOutsideVolume;
    float minDistance;
    float maxDistance;
    uint32_t mode;
};

struct Unknown_005b3620_Format {   // WAVEFORMATEX
    uint16_t formatTag;
    uint16_t channels;
    uint32_t samplesPerSec;
    uint32_t avgBytesPerSec;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    uint16_t cbSize;
};

struct Unknown_005b3620_Desc {   // DSBUFFERDESC
    uint32_t dwSize;
    uint32_t flags;
    uint32_t bufferBytes;
    uint32_t reserved;
    Unknown_005b3620_Format* format;
    uint32_t algorithm[4];
};

struct Unknown_005b3620_Caps {   // DSBCAPS
    uint32_t dwSize;
    uint32_t flags;
    uint32_t bufferBytes;
    uint32_t unlockTransferRate;
    uint32_t playCpuOverhead;
};

struct Unknown_005b3620 {
    const uint32_t* Vptr00;
    uint8_t Unknown04[0x36 - 4];
    uint16_t Count36;
    uint8_t Unknown38[0x194 - 0x38];
    uint8_t Flag194;
    uint8_t Flag195;
    uint8_t Unknown196[0x1a4 - 0x196];
    IDirectSound8* Device1a4;
    uint8_t Unknown1a8[0x214 - 0x1a8];
    uint32_t BufferBytes214;
    Unknown_005b3620_Params Params218;
    uint8_t Unknown258[0x25c - 0x258];
    IDirectSoundBuffer** Buffers25c;
    IDirectSound3DBuffer** Buffers3d260;
};
#pragma pack(pop)

typedef uint8_t(__fastcall* Slot78_005b3620)(Unknown_005b3620*, void*, uint32_t);
typedef void(__fastcall* Slot80_005b3620)(Unknown_005b3620*, void*, uint32_t);

// Creates the DirectSound buffer of one channel (the low 16 bits of the id) with a PCM format built from
// the bit depth, rate and channel count, after stopping channels whose slot 0x78 query fails and the
// channel itself. With use3d == 1 it also queries the 3D interface and sets default 3D parameters.
// FUNCTION: GP4 0x005b3620
int32_t __fastcall FUN_005b3620(Unknown_005b3620* self, void* /*edx*/, uint32_t id, uint32_t bufferBytes,
                                uint32_t bits, uint32_t rate, uint32_t unused, uint32_t skipCheck,
                                uint32_t use3d, uint32_t channels) {
    if ((uint8_t)channels > 1) {
        use3d = 0;
    }
    if ((uint8_t)skipCheck == 1) {
        if ((uint8_t)use3d == 1) {
            if (self->Flag195 == 0) {
                return 1;
            }
        } else if (self->Flag194 == 0) {
            return 1;
        }
    }
    for (uint32_t i = 0; (uint16_t)i < self->Count36; i++) {
        if (self->Buffers25c[i & 0xffff] != 0) {
            if (!((Slot78_005b3620)self->Vptr00[0x78 / 4])(self, 0, i)) {
                ((Slot80_005b3620)self->Vptr00[0x80 / 4])(self, 0, i);
            }
        }
    }
    const uint32_t index = id & 0xffff;
    if (self->Buffers25c[index] != 0) {
        ((Slot80_005b3620)self->Vptr00[0x80 / 4])(self, 0, id);
    }

    Unknown_005b3620_Desc desc = {0};
    Unknown_005b3620_Format format;
    desc.dwSize = 0x24;
    uint32_t flags = ((uint8_t)skipCheck != 1) * 4 + 0xa6;
    if ((uint8_t)use3d == 1) {
        flags |= 0x20010;
    } else {
        flags |= 0x40;
    }
    desc.flags = flags;
    format.channels = (uint8_t)channels;
    desc.bufferBytes = bufferBytes;
    format.blockAlign = (uint16_t)((int32_t)((bits & 0xff) * (channels & 0xff)) / 8);
    format.formatTag = 1;
    format.samplesPerSec = rate;
    format.avgBytesPerSec = format.blockAlign * rate;
    format.bitsPerSample = (uint8_t)bits;
    format.cbSize = 0;
    desc.format = &format;
    if (self->Device1a4->CreateSoundBuffer(&desc, &self->Buffers25c[index], 0) < 0) {
        return 0xbbc;
    }
    if ((uint8_t)use3d == 1) {
        if (self->Buffers25c[index]->QueryInterface(GP4_ARRAY(const GUID_, 0x005f62c0),
                                                    (void**)&self->Buffers3d260[index]) < 0) {
            return 0xbbb;
        }
    } else {
        self->Buffers3d260[index] = 0;
    }
    Unknown_005b3620_Caps caps;
    caps.dwSize = 0x14;
    self->Buffers25c[index]->GetCaps(&caps);
    self->BufferBytes214 = desc.bufferBytes;
    if ((uint8_t)use3d != 0) {
        self->Params218.dwSize = 0x40;
        self->Buffers3d260[index]->GetAllParameters(&self->Params218);
        self->Params218.velocity[0] = 0.0f;
        self->Params218.velocity[1] = 0.0f;
        self->Params218.velocity[2] = 0.0f;
        self->Params218.position[0] = 0.0f;
        self->Params218.position[1] = 0.0f;
        self->Params218.position[2] = 0.0f;
        self->Params218.maxDistance = 1e9f;
        self->Params218.minDistance = 1.0f;
        *(float*)((uint8_t*)self + 0x210) = 1.0f;
        *(float*)((uint8_t*)self + 0x20c) = 1.0f;
        self->Params218.mode = 0;
        if (self->Buffers3d260[index] != 0) {
            self->Buffers3d260[index]->SetAllParameters(&self->Params218, 0);
        }
        self->Buffers3d260[index]->SetMode(0, 0);
    }
    return 0;
}
GP4_IMPL(0x005b3620, FUN_005b3620,
         "thiscall(ptr[0x2a0]:{*bytes, 0:u32{=0x005f9eb8}, 4:ptr[0x14]:{0xc:ptr[0x40]:u32{0,1,2}, 0x10:ptr[0x10]:bytes}, 0x1c:ptr[0x40]:{0*16/4:ptr[0x40]:bytes}, 0x2c:ptr[0x20]:u8{=0,1}, 0x36:u16{=0,1,2,3,4}, 0x194:u8{=0,1}, 0x195:u8{=0,1}, 0x1a4:ptr[16]:com=IDirectSound8, 0x25c:ptr[0x40]:{0*16/4:nptr[16]:com=IDirectSoundBuffer}, 0x260:ptr[0x40]:{0*16/4:nptr[16]:com=IDirectSound3DBuffer}}, u32{=0,1,2,3,0x10001}, i32, u32{=8,16,0x10008}, i32, i32, u32{=0,1,2}, u32{=0,1,0x100}, u32{=1,2,0x101}) -> i32")

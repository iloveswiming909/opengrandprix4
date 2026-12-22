#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/dsound.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

#pragma pack(push, 1)
// The voice record handed to the engine (the record the voice layout voice_005aaf70 describes:
// 0x005ab2a0/0x005ab2b0/0x005aaf50/0x005aaf60 are its getters/setters). Provisional field names,
// from what this method does with them.
struct SoundVoice {
    uint8_t Unknown00[0x18];
    uint16_t Unknown18;          // passed to 0x005ad390 (not read there)
    uint8_t Unknown1a[6];
    uint32_t Position[3];        // 0x20: copied raw into DS3DBUFFER.vPosition
    uint32_t Velocity[3];        // 0x2c: copied raw into DS3DBUFFER.vVelocity
    uint16_t Volume;             // 0x38: attenuation, clamped to 10000 and negated
    uint8_t Looping;             // 0x3a
    uint8_t Streamed;            // 0x3b: 1 = data read from a file
    const char* FileName;        // 0x3c
    void* Directory;             // 0x40: current-path block selected through 0x004d47d0
    uint8_t Unknown44[8];
    uint8_t Unknown4c;           // 0x4c
    uint8_t Unknown4d[3];
    int32_t DataOffset;          // 0x50: file offset of the data
    uint8_t Unknown54[4];
    uint32_t Frequency;          // 0x58
    uint8_t Unknown5c;           // 0x5c
    uint8_t Unknown5d[3];
    uint32_t Unknown60;          // 0x60
    uint8_t Unknown64[8];
    uint16_t Unknown6c;          // 0x6c
    uint16_t Unknown6e;          // 0x6e
    uint8_t Unknown70[2];
    uint8_t Is3D;                // 0x72
    uint8_t Unknown73;
    int16_t Pan;                 // 0x74
    uint8_t Unknown76[2];
    uint32_t BufferMode;         // 0x78: 0..3, selects the hardware/software attempts
    uint8_t Unknown7c[0x20];
    float FrequencyScale;        // 0x9c
    int16_t Pan3D;               // 0xa0
    uint16_t VolumeOffset;       // 0xa2
    uint32_t DataSize;           // 0xa4
    const uint8_t* Data;         // 0xa8
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringAFn)(const char*);
typedef void(__stdcall* SleepFn)(uint32_t);
typedef void(__fastcall* EngineMethod)(CAAudioDriverDX8EAX* self, void* /*edx*/);
typedef int32_t(__fastcall* EngineMethod2)(CAAudioDriverDX8EAX* self, void* /*edx*/, uint32_t channel, uint16_t value);

static inline void CallSlot(CAAudioDriverDX8EAX* self, uint32_t offset) {
    reinterpret_cast<EngineMethod>(self->vtable[offset / 4])(self, nullptr);
}

// CRT float-to-int routine 0x005daabc on the float loaded on the x87 stack.
static inline int32_t FloatToInt(float value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext_f32(value));
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static inline int32_t CreateChannelBuffer(CAAudioDriverDX8EAX* self, uint16_t channel, uint32_t size,
                                          const SoundVoice* sample, uint32_t hardware,
                                          uint8_t flag20, uint8_t flag18) {
    return gp4::thiscall_<0x005ad390, int32_t>(self, channel, size, sample->Unknown5c, sample->Unknown60,
                                               sample->Unknown18, hardware, flag20, flag18);
}

// Slot 33 (+0x84) of CAAudioDriverDX8EAX: starts a sample on a channel. Takes a channel through
// PrioritySlots_Allocate (0x005b1f80) on the slot table at +4, stores it in *outChannel, creates the
// channel's sound buffer through 0x005ad390 (hardware/software order by the sample's mode +0x78),
// fills it (from the sample's data, or from its file for a streamed sample), restores a lost buffer,
// sets volume, frequency, pan and the 3D parameters, then plays it (or queues it via 0x005a9dd0).
// FUNCTION: GP4 0x005acad0
int32_t __fastcall Class_005f9c80_PlayVoice(CAAudioDriverDX8EAX* self, void* /*edx*/, SoundVoice* sample,
                                uint32_t priority, uint16_t* outChannel) {
    const uint8_t streamed = sample->Streamed;
    uint32_t caps[0x18];
    caps[0] = 0x60;
    reinterpret_cast<IDirectSound8*>(self->unk_1a4)->GetCaps(caps);

    uint16_t channel;
    const int32_t status = gp4::thiscall_<0x005b1f80, int32_t>(self->unk_004, priority, &channel);
    if (status != 0) {
        return status;
    }
    gp4::thiscall_<0x005a9560, int32_t>(self, sample, priority, &channel);

    uint32_t fileLength = 0;
    void* file = nullptr;
    if (streamed == 1) {
        if (sample->FileName == nullptr) {
            return 0x36b0;
        }
        const uint32_t saved = gp4::cdecl_<0x004d47f0, uint32_t>();
        gp4::cdecl_<0x004d47d0, uint32_t>(sample->Directory);
        file = gp4::cdecl_<0x004d4690, void*>(sample->FileName, 0);
        gp4::cdecl_<0x004d47d0, uint32_t>(saved);
        if (file == nullptr) {
            return 0x36b1;
        }
        gp4::cdecl_<0x004d4720, int>(file, 0, 2);
        fileLength = gp4::cdecl_<0x004d4770, uint32_t>(file);
        gp4::cdecl_<0x004d4720, int>(file, 0, 0);
    }

    void* ptr1 = nullptr;
    void* ptr2 = nullptr;
    uint32_t bytes1;
    *outChannel = channel;
    uint32_t size = sample->DataSize;
    uint8_t flag18 = 1;
    if (streamed == 1) {
        flag18 = sample->Unknown4c;
        size = gp4::thiscall_<0x005ab2a0, uint32_t>(sample);
        if (size > fileLength) {
            gp4::thiscall_<0x005ab2b0, int32_t>(sample, fileLength);
            size = fileLength;
        }
    }
    uint8_t flag20 = sample->Is3D;
    if (self->mode_04c != 4) {
        flag20 = 0;
    }

    switch (sample->BufferMode) {
    case 0:
        if (CreateChannelBuffer(self, channel, size, sample, 0, flag20, flag18) != 0) {
            return 0xbc3;
        }
        break;
    case 1:
        if (CreateChannelBuffer(self, channel, size, sample, 0, flag20, flag18) != 0 &&
            CreateChannelBuffer(self, channel, size, sample, 1, flag20, flag18) != 0) {
            return 0xbc4;
        }
        break;
    case 2:
        if (CreateChannelBuffer(self, channel, size, sample, 1, flag20, flag18) != 0) {
            return 0xbc2;
        }
        break;
    case 3:
        if (CreateChannelBuffer(self, channel, size, sample, 1, flag20, flag18) != 0 &&
            CreateChannelBuffer(self, channel, size, sample, 0, flag20, flag18) != 0) {
            GP4_IAT(OutputDebugStringAFn, 0x005f0290)(GP4_ARRAY(const char, 0x009ecf14));
            return 0xbc4;
        }
        break;
    }

    if (self->buffers[channel] == nullptr) {
        return 1;
    }
    GP4_FIELD(uint32_t, self, 0x214) = size;
    if (self->buffers[channel]->Lock(0, size, &ptr1, &bytes1, &ptr2, &ptr2, 0) < 0) {
        return 0xbbe;
    }

    if (streamed == 1) {
        GP4_FIELD(void**, self, 0x1c)[channel] = file;
        GP4_FIELD(uint32_t*, self, 0x24)[channel] = 0;
        gp4::cdecl_<0x004d4720, int>(file, sample->DataOffset, 0);
        gp4::cdecl_<0x004d4790, uint32_t>(file, ptr1, bytes1);
        GP4_FIELD(uint32_t*, self, 0x24)[channel] = 0;
        self->channelFlags[channel] = 1;
        GP4_FIELD(uint8_t*, self, 0x30)[channel] = sample->Looping;
        GP4_FIELD(uint32_t*, self, 0x28)[channel] = gp4::thiscall_<0x005ab2a0, uint32_t>(sample);
    } else {
        const uint32_t count = sample->DataSize;
        uint32_t* dst = static_cast<uint32_t*>(ptr1);
        const uint32_t* src = reinterpret_cast<const uint32_t*>(sample->Data);
        for (uint32_t n = count >> 2; n != 0; --n) {
            *dst++ = *src++;
        }
        uint8_t* dstb = reinterpret_cast<uint8_t*>(dst);
        const uint8_t* srcb = reinterpret_cast<const uint8_t*>(src);
        for (uint32_t n = count & 3; n != 0; --n) {
            *dstb++ = *srcb++;
        }
    }

    self->buffers[channel]->Unlock(ptr1, GP4_FIELD(uint32_t, self, 0x214), nullptr, 0);
    if (self->buffers == nullptr) {
        return 0xbbf;
    }
    uint32_t bufferStatus;
    if (self->buffers[channel]->GetStatus(&bufferStatus) < 0) {
        return 0xbc0;
    }
    if (bufferStatus & 2) {
        self->buffers[channel]->Restore();
        do {
            if (self->buffers[channel]->Restore() == (int32_t)0x88780096) {
                GP4_IAT(SleepFn, 0x005f024c)(10);
            }
        } while (self->buffers[channel]->Restore() != 0);
    }
    if (self->buffers[channel]->GetStatus(&bufferStatus) < 0) {
        return 0xbc0;
    }
    if (bufferStatus & 1) {
        self->buffers[channel]->SetCurrentPosition(0);
        return 0;
    }

    CallSlot(self, 0x10);
    uint32_t playFlags = 0;
    if (sample->Looping == 1) {
        playFlags = 1;
    }
    if (streamed == 1) {
        playFlags = 1;
    }
    self->buffers[channel]->SetCurrentPosition(0);

    uint16_t volume = sample->Volume;
    uint32_t frequency = sample->Frequency;
    if (sample->Is3D == 1) {
        if (self->mode_04c == 1) {
            volume += sample->VolumeOffset;
        } else {
            volume += GP4_FIELD(uint16_t, self, 0xb4);
        }
        if (self->state_040 == 2) {
            frequency *= FloatToInt(sample->FrequencyScale);
        }
    } else if (self->mode_04c != 1) {
        volume += GP4_FIELD(uint16_t, self, 0xb6);
    }
    if (volume > 10000) {
        volume = 10000;
    }
    self->buffers[channel]->SetVolume(-static_cast<int32_t>(volume));

    if (streamed == 0 && self->entries_018[channel] != nullptr) {
        gp4::thiscall_<0x005b1e30, int32_t>(self->entries_018[channel], frequency);
    }
    self->buffers[channel]->SetFrequency(frequency);

    const uint8_t is3D = sample->Is3D;
    if (is3D != 0) {
        if (self->mode_04c == 1) {
            self->buffers[channel]->SetPan(sample->Pan3D);
        }
        if (self->mode_04c == 4 && self->listener != nullptr && self->buffers3d[channel] != nullptr) {
            uint32_t* params = &GP4_FIELD(uint32_t, self, 0x218);   // DS3DBUFFER
            params[0] = 0x40;
            self->buffers3d[channel]->GetAllParameters(params);
            params[4] = sample->Velocity[0];
            params[5] = sample->Velocity[1];
            params[6] = sample->Velocity[2];
            params[1] = sample->Position[0];
            params[2] = sample->Position[1];
            params[3] = sample->Position[2];
            if (self->buffers3d[channel] != nullptr) {
                self->buffers3d[channel]->SetAllParameters(params, self->unk_264);
            }
            self->buffers3d[channel]->SetMinDistance(gp4::thiscall_<0x005aaf50, float>(sample), self->unk_264);
            self->buffers3d[channel]->SetMaxDistance(gp4::thiscall_<0x005aaf60, float>(sample), self->unk_264);
        }
    } else {
        self->buffers[channel]->SetPan(sample->Pan);
    }

    reinterpret_cast<EngineMethod2>(self->vtable[0xd4 / 4])(self, nullptr, channel, sample->Unknown6e);
    reinterpret_cast<EngineMethod2>(self->vtable[0xd0 / 4])(self, nullptr, channel, sample->Unknown6c);

    if (GP4_FIELD(uint8_t, self, 0x70) == 1 && is3D == 1) {
        gp4::thiscall_<0x005a9dd0, int32_t>(self, channel, (uint8_t)(playFlags == 1),
                                            GP4_FIELD(uint32_t, self, 0x21c), GP4_FIELD(uint32_t, self, 0x220),
                                            GP4_FIELD(uint32_t, self, 0x224), GP4_FIELD(uint32_t, self, 0x21c),
                                            GP4_FIELD(uint32_t, self, 0x220), GP4_FIELD(uint32_t, self, 0x224),
                                            GP4_FIELD(uint32_t, self, 0x24c), GP4_FIELD(uint32_t, self, 0x250));
        CallSlot(self, 0x14);
        return 0;
    }
    if (self->buffers[channel]->Play(0, 0, playFlags) >= 0) {
        CallSlot(self, 0x14);
        return 0;
    }
    CallSlot(self, 0x14);
    return 0xbc1;
}
GP4_IMPL(0x005acad0, Class_005f9c80_PlayVoice, "thiscall(ptr[0x290]:{*bytes, 0:u32{=0x005f9c80}, 4:ptr[0x18]:{4:u32{=0}, 8:u8{=0}, 0xa:u16{=1,2,4}, 0xc:ptr[0x40]:u32{=0,1,1}, 0x10:ptr[0x10]:u8{=0,1,2,3}, 0x14:u16{=0,1,3}}, 0x14:ptr[0x100]:bytes, 0x18:ptr[0x100]:{0*16/4:nptr[0x40]:bytes}, 0x1c:ptr[0x100]:bytes, 0x24:ptr[0x100]:bytes, 0x28:ptr[0x100]:bytes, 0x2c:ptr[0x100]:bytes, 0x30:ptr[0x100]:bytes, 0x36:u16{=1,4}, 0x3c:u8{=0}, 0x3d:u8{=0}, 0x40:i32{=0,1,2}, 0x4c:i32{=0,1,2,4}, 0x50:u16{=0,1}, 0x54:ptr[0x100]:bytes, 0x58:ptr[0x100]:bytes, 0x5c:ptr[0x100]:bytes, 0x60:ptr[0x100]:bytes, 0x64:ptr[0x100]:bytes, 0x68:ptr[0x100]:bytes, 0x6c:ptr[0x100]:bytes, 0x70:u8{=0,1}, 0xb4:u16[0..6000], 0xb6:u16[0..6000], 0x1a4:ptr[16]:com=IDirectSound8, 0x1d0:nptr[16]:com=IDirectSound3DListener, 0x25c:ptr[0x100]:{0*16/4:nptr[16]:com=IDirectSoundBuffer8}, 0x260:ptr[0x100]:{0*16/4:nptr[16]:com=IDirectSound3DBuffer}, 0x264:u32{=0,1}, 0x274:u8{=0}, 0x278:ptr[0x100]:zero, 0x284:u32{=0}, 0x288:u8{=0}}, ptr[0x100]:{*bytes, 0x1c:ptr[0x290]:layout=sound_005f9eb8, 0x20*6/4:f32, 0x38:u16[0..12000], 0x3a:u8{=0,1}, 0x3b:u8{=0,1,2}, 0x3c:nptr[0x40]:u8{=0x41,0x42,0}, 0x40:nptr[0x40]:u8{=0x41,0x5c,0}, 0x48:u32[0..64], 0x4c:u8{=0,1}, 0x50:u32[0..16], 0x54:u16{=0xffff,0,1}, 0x56:u8{=0,1,2}, 0x58:u32[0..44100], 0x5c:u8{=0,1,8,16}, 0x60:u32[0..64], 0x64:f32{=1.0,10.0}, 0x68:f32{=100.0,1000.0}, 0x72:u8{=0,1}, 0x74:i16[-10000..10000], 0x78:u32{=0,1,2,3,4}, 0x9c:f32{=0.5,1.0,2.0}, 0xa0:i16[-10000..10000], 0xa2:u16[0..6000], 0xa4:u32{=0,3,8,17}, 0xa8:ptr[0x40]:bytes}, u32{=0,1,2,3,5}, ptr[4]:bytes) -> i32")

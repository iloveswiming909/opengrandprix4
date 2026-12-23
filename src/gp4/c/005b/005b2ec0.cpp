#include <gp4/gp4.h>
#include <gp4/dsound.h>
#include <string.h>

#pragma pack(push, 1)
// Description of one voice to start (the first argument).
struct Unknown_005b2ec0_Voice {
    uint8_t Unknown00[0x18];
    uint16_t Value18;
    uint8_t Unknown1a[6];
    float Position20[3];
    float Velocity2c[3];
    uint16_t Attenuation38;
    uint8_t Loop3a;
    uint8_t Streamed3b;
    const char* Name3c;
    uint32_t Value40;
    uint8_t Unknown44[8];
    uint8_t Channels4c;
    uint8_t Unknown4d[0xb];
    uint32_t Frequency58;
    uint8_t Bits5c;
    uint8_t Unknown5d[3];
    uint32_t Rate60;
    uint8_t Unknown64[0xe];
    uint8_t Use3d72;
    uint8_t Unknown73;
    int16_t Pan74;
    uint8_t Unknown76[2];
    uint32_t Mode78;
    uint8_t Unknown7c[0x28];
    uint32_t DataBytesa4;
    const void* Dataa8;
};

struct Unknown_005b2ec0 {
    const uint32_t* Vptr00;
    uint8_t Unknown04[0x14];
    void** Objects18;
    uint32_t* Files1c;
    uint8_t Unknown20[4];
    uint32_t* Table24;
    uint32_t* Table28;
    uint8_t* Table2c;
    uint8_t* Table30;
    uint8_t Unknown34[0x1a4 - 0x34];
    IDirectSound8* Device1a4;
    uint8_t Unknown1a8[0x1d0 - 0x1a8];
    IDirectSound3DListener* Listener1d0;
    uint8_t Unknown1d4[0x214 - 0x1d4];
    uint32_t BufferBytes214;
    uint32_t Params218[0x10];   // DS3DBUFFER
    uint8_t Unknown258[4];
    IDirectSoundBuffer** Buffers25c;
    IDirectSound3DBuffer** Buffers3d260;
};
#pragma pack(pop)

typedef int(__fastcall* Slot14c_005b2ec0)(Unknown_005b2ec0*, void*, Unknown_005b2ec0_Voice*, int, uint16_t*);
typedef void(__stdcall* SleepFn_005b2ec0)(uint32_t);

// The file position. Kept out of line: next to the two seek calls the compiler derives this address
// from theirs, which hides the call from the shape gate.
static __declspec(noinline) uint32_t SampleFilePosition_005b2ec0(int file) {
    return gp4::cdecl_<0x004d4770, uint32_t>(file);
}

static __forceinline int Create_005b2ec0(Unknown_005b2ec0* self, uint32_t id, uint32_t bytes,
                                         Unknown_005b2ec0_Voice* voice, uint32_t channels, uint8_t skipCheck) {
    const uint8_t use3d = voice->Use3d72;
    const uint8_t bits = voice->Bits5c;
    return gp4::thiscall_<0x005b3620, int>(self, id, bytes, (uint32_t)bits, voice->Rate60, (uint32_t)voice->Value18,
                                           (uint32_t)skipCheck, (uint32_t)use3d, channels);
}

// Starts a voice on a free DirectSound channel: creates its buffer, fills it from a sample file or from
// memory, applies volume, frequency, pan and 3D parameters and plays it.
// FUNCTION: GP4 0x005b2ec0
int __fastcall FUN_005b2ec0(Unknown_005b2ec0* self, void* /*edx*/, Unknown_005b2ec0_Voice* voice, int arg1,
                            uint16_t* outChannel) {
    uint8_t deviceCaps[0x60];
    const uint8_t streamed = voice->Streamed3b;
    *(uint32_t*)deviceCaps = 0x60;
    self->Device1a4->GetCaps(deviceCaps);

    uint16_t channel;
    int result = ((Slot14c_005b2ec0)self->Vptr00[0x14c / 4])(self, 0, voice, arg1, &channel);
    if (result != 0) {
        return result;
    }
    gp4::thiscall_<0x005a9560, int>(self, voice, arg1, &channel);

    uint32_t fileBytes = 0;
    int file = 0;
    if (streamed == 1) {
        const char* name = voice->Name3c;
        if (name == 0) {
            return 0x36b0;
        }
        const uint32_t dir = voice->Value40;
        const uint32_t previous = gp4::cdecl_<0x004d47f0, uint32_t>();
        gp4::cdecl_<0x004d47d0, uint32_t>(dir);
        file = gp4::cdecl_<0x004d4690, int>(name, 0);
        gp4::cdecl_<0x004d47d0, uint32_t>(previous);
        if (file == 0) {
            return 0x36b1;
        }
        gp4::cdecl_<0x004d4720, int>(file, 0, 2);
        fileBytes = SampleFilePosition_005b2ec0(file);
        gp4::cdecl_<0x004d4720, int>(file, 0, 0);
    }

    void* audio1 = 0;
    void* audio2 = 0;
    uint32_t audioBytes1;
    uint32_t audioBytes2;
    *outChannel = channel;

    uint32_t bytes = voice->DataBytesa4;
    uint8_t channels = 1;
    if (streamed == 1) {
        channels = voice->Channels4c;
        bytes = gp4::thiscall_<0x005ab2a0, uint32_t>(voice);
        if (bytes > fileBytes) {
            bytes = fileBytes;
            gp4::thiscall_<0x005ab2b0, int>(voice, fileBytes);
        }
    }

    switch (voice->Mode78) {
    case 0:
        if (Create_005b2ec0(self, channel, bytes, voice, channels, 0) != 0) {
            return 0xbc3;
        }
        break;
    case 1:
        if (Create_005b2ec0(self, channel, bytes, voice, channels, 0) != 0) {
            if (Create_005b2ec0(self, channel, bytes, voice, channels, 1) != 0) {
                return 0xbc4;
            }
        }
        break;
    case 2:
        if (Create_005b2ec0(self, channel, bytes, voice, channels, 1) != 0) {
            return 0xbc2;
        }
        break;
    case 3:
        if (Create_005b2ec0(self, channel, bytes, voice, channels, 1) != 0) {
            if (Create_005b2ec0(self, channel, bytes, voice, channels, 0) != 0) {
                return 0xbc4;
            }
        }
        break;
    }

    if (self->Buffers25c[channel] == 0) {
        return 1;
    }
    self->BufferBytes214 = bytes;
    if (self->Buffers25c[channel]->Lock(0, bytes, &audio1, &audioBytes1, &audio2, &audioBytes2, 0) < 0) {
        return 0xbbe;
    }
    if (streamed == 1) {
        self->Files1c[channel] = file;
        self->Table24[channel] = 0;
        gp4::cdecl_<0x004d4790, uint32_t>(file, audio1, audioBytes1);
        self->Table24[channel] = 0;
        self->Table2c[channel] = 1;
        self->Table30[channel] = voice->Loop3a;
        self->Table28[channel] = gp4::thiscall_<0x005ab2a0, uint32_t>(voice);
    } else {
        memcpy(audio1, voice->Dataa8, voice->DataBytesa4);
    }
    self->Buffers25c[channel]->Unlock(audio1, self->BufferBytes214, 0, 0);
    audio1 = 0;
    if (self->Buffers25c == 0) {
        return 0xbbf;
    }

    uint32_t status;
    if (self->Buffers25c[channel]->GetStatus(&status) < 0) {
        return 0xbc0;
    }
    if (status & 2) {
        self->Buffers25c[channel]->Restore();
        const SleepFn_005b2ec0 sleep = GP4_IAT(SleepFn_005b2ec0, 0x005f024c);
        do {
            if (self->Buffers25c[channel]->Restore() == (HRESULT_)0x88780096) {
                sleep(10);
            }
        } while (self->Buffers25c[channel]->Restore() != 0);
    }
    if (self->Buffers25c[channel]->GetStatus(&status) < 0) {
        return 0xbc0;
    }
    if (status & 1) {
        self->Buffers25c[channel]->SetCurrentPosition(0);
        return 0;
    }

    uint32_t playFlags = 0;
    if (voice->Loop3a == 1) {
        playFlags = 1;
    }
    if (streamed == 1) {
        playFlags = 1;
    }
    self->Buffers25c[channel]->SetCurrentPosition(0);
    self->Buffers25c[channel]->SetVolume(-(int32_t)voice->Attenuation38);
    const uint32_t frequency = voice->Frequency58;
    if (self->Objects18[channel] != 0) {
        gp4::thiscall_<0x005b1e30, int>(self->Objects18[channel], frequency);
    }
    self->Buffers25c[channel]->SetFrequency(frequency);
    self->Buffers25c[channel]->SetPan(voice->Pan74);

    if (voice->Use3d72 == 1) {
        self->Params218[0] = 0x40;
        self->Buffers3d260[channel]->GetAllParameters(self->Params218);
        // velocity, then position, copied as raw dwords
        const uint8_t* source = (const uint8_t*)voice;
        self->Params218[4] = *(const uint32_t*)(source + 0x2c);
        self->Params218[5] = *(const uint32_t*)(source + 0x30);
        self->Params218[6] = *(const uint32_t*)(source + 0x34);
        self->Params218[1] = *(const uint32_t*)(source + 0x20);
        self->Params218[2] = *(const uint32_t*)(source + 0x24);
        self->Params218[3] = *(const uint32_t*)(source + 0x28);
        if (self->Buffers3d260[channel] != 0) {
            self->Buffers3d260[channel]->SetAllParameters(self->Params218, 1);
        }
        self->Buffers3d260[channel]->SetPosition(voice->Position20[0], voice->Position20[1], voice->Position20[2], 1);
        self->Buffers3d260[channel]->SetMinDistance(gp4::thiscall_<0x005aaf50, float>(voice), 1);
        self->Buffers3d260[channel]->SetMaxDistance(gp4::thiscall_<0x005aaf60, float>(voice), 1);
        self->Listener1d0->CommitDeferredSettings();
    } else {
        self->Buffers25c[channel]->SetPan(voice->Pan74);
    }

    if (self->Buffers25c[channel]->Play(0, 0, playFlags) < 0) {
        return 0xbc1;
    }
    return 0;
}
GP4_IMPL(0x005b2ec0, FUN_005b2ec0,
         "thiscall(ptr[0x2a0]:{0:u32{=0x005f9eb8}, 4:ptr[0x20]:{4:u32{=0}, 8:u8{=0}, 0xa:u16{=0,1,2,4}, 0xc:ptr[0x40]:u32{=0,0,1}, 0x10:ptr[0x40]:bytes, 0x14:u16{=0,1,2,3}}, 0x14:ptr[0x40]:bytes, 0x18:ptr[0x40]:{0*16/4:nptr[0x100]:bytes}, 0x1c:ptr[0x40]:{0*16/4:ptr[0x40]:bytes}, 0x24:ptr[0x40]:bytes, 0x28:ptr[0x40]:bytes, 0x2c:ptr[0x40]:u8{=0,1}, 0x30:ptr[0x40]:bytes, 0x36:u16{=1,2,3,4}, 0x40:i32{0,1,2,3}, 0x4c:i32{0,1,2,3}, 0x194:u8{=0,1}, 0x195:u8{=0,1}, 0x1a4:ptr[16]:com=IDirectSound8, 0x1d0:ptr[16]:com=IDirectSound3DListener, 0x25c:ptr[0x40]:{0*16/4:nptr[16]:com=IDirectSoundBuffer}, 0x260:ptr[0x40]:{0*16/4:ptr[16]:com=IDirectSound3DBuffer}}, ptr[0xb0]:{0x18:u16, 0x20*6/4:f32{=0.0,1.0,-2.5,100.0}, 0x38:u16, 0x3a:u8{=0,1}, 0x3b:u8{=0,1}, 0x3c:nptr[0x40]:{0:u8[0x61..0x7a], 1:u8[0x61..0x7a], 2:u8[0x61..0x7a]}, 0x40:u32{=0,0x9fb2d4}, 0x48:u32[1..0x20], 0x4c:u8{=0,1}, 0x58:u32, 0x5c:u8{=8,16}, 0x60:u32{=11025,22050}, 0x64:f32{=1.0,2.0}, 0x68:f32{=3.0,4.0}, 0x72:u8{=0,1}, 0x74:i16, 0x78:u32{=0,1,2,3,4}, 0xa4:u32[0..0x20], 0xa8:ptr[0x40]:bytes}, i32, ptr[8]:bytes) -> i32")

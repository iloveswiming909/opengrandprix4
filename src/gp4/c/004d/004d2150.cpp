#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Voice_004d2150 {
    uint8_t Unknown00[0x4c];
    uint8_t Unknown4C;
    uint8_t Unknown4D[0x2b];
    uint32_t Unknown78;
};
struct Music_004d2150 {
    uint8_t Unknown00[0x68];
    uint8_t Playing68;
    uint8_t Unknown69[3];
    Voice_004d2150* Stream6c;
    int8_t DriveLetter70;
    uint8_t Unknown71[3];
    uint8_t* Unknown74;
    uint8_t Track78;
    uint8_t Started79;
    uint8_t Unknown7a[2];
    int32_t Unknown7c;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_004d2150)();
typedef void*(__stdcall* HeapAlloc_004d2150)(void*, uint32_t, uint32_t);

// Opens the CD or install music stream for the current track: allocates the 0xb0-byte voice, builds the
// "tkN.st1" path (with the drive letter when 0x004d17c0 finds the CD), configures the voice and starts it.
// Returns 0.
// FUNCTION: GP4 0x004d2150
int32_t __fastcall Music_StartTrackStream(Music_004d2150* self) {
    void* mem = GP4_IAT(HeapAlloc_004d2150, 0x005f02a8)(GP4_IAT(GetProcessHeap_004d2150, 0x005f02a4)(), 0, 0xb0);
    Voice_004d2150* voice = nullptr;
    if (mem != nullptr) {
        voice = reinterpret_cast<Voice_004d2150*>(gp4::thiscall_<0x005aa160, uint32_t>(
            mem, 0, 0, *reinterpret_cast<uint32_t*>(self->Unknown74 + 0x238), 1));
    }
    self->Stream6c = voice;
    if (voice != nullptr) {
        // The original's frame around the path buffer (saved allocation below, exception record above): kept
        // so the CD search in 0x004d17c0, which reads stale stack bytes, runs at the same depth.
        struct {
            char path[100];
            uint32_t exceptionRecord[2];
        } frame;
        gp4::thiscall_<0x005ab210, int32_t>(voice, 1);
        if (static_cast<uint8_t>(gp4::thiscall_<0x004d17c0, uint32_t>(self)) != 0) {
            gp4::cdecl_<0x005db088, int>(frame.path, GP4_ARRAY(const char, 0x006602b8), (int)self->DriveLetter70,
                                         self->Track78 + 1);
        } else {
            gp4::cdecl_<0x005db088, int>(frame.path, GP4_ARRAY(const char, 0x006602a4), self->Track78 + 1);
        }
        gp4::thiscall_<0x005ab250, int32_t>(self->Stream6c, 0, frame.path);
        gp4::thiscall_<0x005aada0, int32_t>(self->Stream6c, 0x5622);
        self->Stream6c->Unknown4C = 2;
        gp4::thiscall_<0x005ab270, int32_t>(self->Stream6c, 0x15888);
        gp4::thiscall_<0x005aae70, int32_t>(self->Stream6c, 0);
        gp4::thiscall_<0x005aad10, int32_t>(self->Stream6c, 10000);
        gp4::thiscall_<0x005ab040, int32_t>(self->Stream6c, 0);
        gp4::thiscall_<0x005ab3f0, void>(self->Stream6c, self->Unknown7c);
        self->Stream6c->Unknown78 = 0;
        gp4::thiscall_<0x005aa570, int32_t>(self->Stream6c);
        self->Started79 = 1;
        self->Playing68 = 1;
    }
    return 0;
}
GP4_IMPL(0x004d2150, Music_StartTrackStream, "thiscall(ptr[0x100]:{0x70:u8, 0x74:ptr[0x240]:{0x238:ptr[8]:{0:ptr[0xc8]:{0x2c:u32{=0x005a82b0,0x005a8270}, 0x38:u32{=0x005a82a0}, 0x3c:u32{=0x005a82b0}, 0x78:u32{=0x005a82b0,0x005a8270}, 0x80:u32{=0x005a82b0}, 0x84:u32{=0x005a8350}, 0x8c:u32{=0x005a82a0}, 0x90:u32{=0x005a82a0}, 0x9c:u32{=0x005a82a0}, 0xa0:u32{=0x005a82a0}, 0xbc:u32{=0x005cb680}}}}, 0x78:u8, 0x7c:u32}) -> i32; gfields={0x008339ae:u8{=3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,0}}; allocfail=1; seed=25")

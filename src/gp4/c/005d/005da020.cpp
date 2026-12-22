#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005da020 {
    void* Bink;                    // +0x00
    uint32_t Value04;              // +0x04
    IDirect3DTexture8* Texture;    // +0x08
    int32_t Value0c;               // +0x0c
    int32_t Value10;               // +0x10
    int32_t Value14;               // +0x14
    int32_t Value18;               // +0x18
    int32_t Value1c;               // +0x1c
    int32_t Value20;               // +0x20
    int32_t Value24;               // +0x24
    int32_t VideoW;                // +0x28
    int32_t VideoH;                // +0x2c
    int32_t TexW;                  // +0x30
    int32_t TexH;                  // +0x34
    uint8_t Unknown38[0xc];        // +0x38
    char* Path;                    // +0x44
    uint8_t Unknown48[0x100];      // +0x48
    int32_t Value148;              // +0x148
    float Volume;                  // +0x14c
    uint8_t NoTexture;             // +0x150
    uint8_t Unknown151[0xf];       // +0x151
};
#pragma pack(pop)

typedef void* (__stdcall* BinkOpen_t)(const char*, uint32_t);
typedef void (__stdcall* BinkSetVolume_t)(void*, uint32_t, int32_t);
typedef void (__stdcall* OutputDebugStringA_t)(const char*);

struct BinkHeader_ { int32_t Width; int32_t Height; };

static int str_diff(const char* a, const char* b) {
    for (;;) {
        if (*a != *b) return static_cast<uint8_t>(*a) < static_cast<uint8_t>(*b) ? -1 : 1;
        if (*a == 0) return 0;
        ++a;
        ++b;
    }
}

static char* copy_str(char* d, const char* s) {
    while ((*d = *s) != 0) {
        ++d;
        ++s;
    }
    return d;
}

// Opens a Bink video into this+0x00 and creates the matching D3D8 texture at this+0x08.
// The path is built into the buffer at this+0x44: video root ("ON HDD" registry string picks
// the hard-disc root vs the CD layout) + subdir + file name. Texture size is the next power
// of two over the frame size (the sar loops count the shift).
// FUNCTION: GP4 0x005da020
int __fastcall BinkVideo_Open(Unknown_005da020* self, void* /*edx*/,
    int32_t arg0, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4,
    int32_t arg5, const char* fileName, float volume)
{
    self->Value18 = arg2;
    self->Value148 = arg0;
    self->Value20 = arg5;
    self->Value14 = arg1;
    self->Value0c = arg3;
    self->Value10 = arg4;
    self->Volume = volume;
    if (fileName != nullptr) {
        const char* base = GP4_GLOBAL(const char*, 0x009ed5dc);
        const char* tail;
        if (str_diff(base, GP4_ARRAY(const char, 0x009ed5e0)) == 0) {
            base = GP4_GLOBAL(const char*, 0x009ed5d4);
            tail = GP4_ARRAY(const char, 0x009edbb0);
        } else {
            tail = GP4_ARRAY(const char, 0x009edbb8);
        }
        char* dst = self->Path;
        dst = copy_str(dst, base);
        dst = copy_str(dst, tail);
        copy_str(dst, fileName);
    }
    self->Value24 = GP4_GLOBAL(uint32_t, 0x00b2e598) == 0x17 ? 10 : 3;
    self->Bink = GP4_IAT(BinkOpen_t, 0x5f03e4)(self->Path, 0);
    if (self->Bink == nullptr) {
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)(GP4_ARRAY(const char, 0x009edb88));
        return 0;
    }
    BinkHeader_* bink = static_cast<BinkHeader_*>(self->Bink);
    self->VideoW = bink->Width;
    self->VideoH = bink->Height;
    self->TexW = bink->Width - 1;
    self->TexH = bink->Height - 1;
    uint32_t shift = 1;
    if (self->TexW != 1) {
        int32_t halved;
        do {
            halved = self->TexW >> 1;
            ++shift;
            self->TexW = halved;
        } while (halved != 1);
    }
    self->TexW = 1 << shift;
    shift = 1;
    if (self->TexH != 1) {
        int32_t halved;
        do {
            halved = self->TexH >> 1;
            ++shift;
            self->TexH = halved;
        } while (halved != 1);
    }
    self->TexH = 1 << shift;
    if (GP4_D3D_DEVICE->CreateTexture(self->TexW, self->TexH, 1, 0,
            GP4_GLOBAL(uint32_t, 0x00b2e598), 1, &self->Texture) < 0) {
        self->NoTexture = 1;
        self->Texture = nullptr;
    }
    gp4::thiscall_<0x005da600, int>(self);
    gp4::Regs regs{};
    regs.st_in = 1;
    gp4::x87::set_in_st(regs, 0,
        gp4::x87::ext_f32(volume) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005fab50)));
    gp4::call_regs(0x005daabc, regs);
    GP4_IAT(BinkSetVolume_t, 0x5f03e0)(self->Bink, 0, static_cast<int32_t>(regs.eax));
    return 0;
}
GP4_IMPL(0x005da020, BinkVideo_Open,
    "thiscall(ptr[0x160]:{0x44:ptr[0x800]:bytes}, i32, i32, i32, i32, i32, i32, "
    "nptr[0x100]:{0x40:u8{=0}}, f32) -> i32; globals=layout=d3ddev_00b2e808; "
    "gfields={0x00b2e598:u32{=0x17,0x16}, 0x009ed5dc:u32{=0x009ed5e0,0x009edbb8}, "
    "0x009ed5d4:u32{=0x009ed5e0}}; emu=skip:win32 _BinkOpen@8+_BinkSetVolume@12")

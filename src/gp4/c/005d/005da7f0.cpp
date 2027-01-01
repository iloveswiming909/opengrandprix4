#include <gp4/gp4.h>
#include <string.h>

typedef void(__stdcall* BinkCloseFn)(uint32_t);
typedef void(__stdcall* DebugFn)(const char*);

#pragma pack(push, 1)
struct VideoPlayer {
    uint32_t Bink;          // +0x00
    void* VertexBuffer;     // +0x04
    uint8_t Unknown08[4];
    int32_t Value0c;
    int32_t Value10;
    int32_t Value14;
    int32_t Value18;
    uint8_t Unknown1c[4];
    int32_t Value20;
    uint8_t Unknown24[0x20];
    char* Path;             // +0x44
    uint8_t Unknown48[0x100];
    int32_t Value148;
    float Value14c;
};
#pragma pack(pop)

// Builds "<base>Videos\<name>", closes the current video and vertex buffer, and reopens.
// FUNCTION: GP4 0x005da7f0
int32_t __fastcall FUN_005da7f0(VideoPlayer* self, void* /*edx*/, const char* name) {
    strcpy(self->Path, GP4_GLOBAL(const char*, 0x009ed5d4));
    strcat(self->Path, GP4_ARRAY(const char, 0x009edbb0));
    strcat(self->Path, name);
    GP4_IAT(BinkCloseFn, 0x005f03c8)(self->Bink);
    if (self->VertexBuffer != 0) {
        void* device = GP4_GLOBAL(void*, 0x00b2e808);
        typedef int(__stdcall* SetStreamFn)(void*, int, int, int);
        (*reinterpret_cast<SetStreamFn**>(device))[0x14c / 4](device, 0, 0, 0);
        typedef int(__stdcall* ReleaseFn)(void*);
        void* buffer = self->VertexBuffer;
        if ((*reinterpret_cast<ReleaseFn**>(buffer))[2](buffer) != 0)
            GP4_IAT(DebugFn, 0x005f0290)(GP4_ARRAY(const char, 0x009edc0c));
        self->VertexBuffer = 0;
    }
    return gp4::thiscall_<0x005da020, int32_t>(self, self->Value148, self->Value14, self->Value18, self->Value0c,
                                               self->Value10, self->Value20, 0, self->Value14c);
}
GP4_IMPL(0x005da7f0, FUN_005da7f0, "thiscall(ptr[0x160]:{0:ptr[0x20]:{0:u32{=320,640}, 4:u32{=240,480}, 8:u32[1..400], 0xc:u32[1..40], 0x10:u32[0..40], 0x14:u32{=25}, 0x18:u32{=1}}, 4:nptr[0x10]:com=IDirect3DVertexBuffer8, 0xc:i32[0..3], 0x10:i32[0..3], 0x14:i32[0..3], 0x18:i32[0..3], 0x20:i32[0..3], 0x44:ptr[0x800]:bytes, 0x148:i32[0..3], 0x14c:f32{=1.0,0.5}}, ptr[0x20]:{0*16/1:u8{0x41,0x42,0}}) -> i32; comfail=off:Lock; globals=layout=d3ddev_00b2e808; gfields={0x009ed5d4:ptr[0x40]:{0*32/1:u8{0x41,0x42,0}}}")

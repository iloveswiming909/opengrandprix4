#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004fb120 {
    uint8_t Unknown00[0x5c];
    uint32_t State5c[0x1a];
    uint8_t ShaderArgC4[0x12c - 0xc4];
    uint8_t Matrix12c[0x180 - 0x12c];
    uint8_t Flag180;
    uint8_t Unknown181;
    uint8_t Flag182;
    uint8_t Unknown183;
    uint8_t Flag184;
    uint8_t Unknown185[0x188 - 0x185];
    uint32_t* Count188Ptr;
    uint8_t Unknown18c[0x1ec - 0x18c];
    void* CrewVbBuffer1ec;
    uint8_t Unknown1f0[0x62c - 0x1f0];
    void* CrewRecord62c;
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef void (__stdcall* OutputDebugStringA_t)(const char*);

// Allocates the crew vertex buffer (64 bytes per bone), creates the skinning shader and the crew
// VB when asked for, sets the projection and, unless +0x184 is set, a directional light. The error
// return after 0x004f2c20 can never be taken: that callee always returns 0.
// FUNCTION: GP4 0x004fb120
int32_t __fastcall FUN_004fb120(Unknown_004fb120* self, void* /*edx*/) {
    const GetProcessHeap_t getProcessHeap = GP4_IAT(GetProcessHeap_t, 0x5f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x5f02a8);
    const OutputDebugStringA_t outputDebugString = GP4_IAT(OutputDebugStringA_t, 0x5f0290);
    const uint32_t count = *(const uint32_t*)((const uint8_t*)self->Count188Ptr + 4);
    self->CrewVbBuffer1ec = heapAlloc(getProcessHeap(), 0, count << 6);
    if (self->Flag180 != 0) {
        const int32_t result = gp4::thiscall_<0x004f6d90, int32_t>(self, (int32_t)(uintptr_t)((uint8_t*)self + 0xc4));
        if (result != 0) {
            return (int32_t)0x80004005;
        }
    }
    if (self->Flag182 != 0) {
        const int32_t result = gp4::thiscall_<0x004f2c20, int32_t>(self);
        if (result != 0) {
            outputDebugString(GP4_ARRAY(const char, 0x00666a68));
            return (int32_t)0x80004005;
        }
    }
    gp4::stdcall_<0x0055d5e9, int32_t>((int32_t)(uintptr_t)((uint8_t*)self + 0x12c), 0x3f490fdb, 0x3faaaaab, 0x3f000000, 0x42480000);
    if (self->Flag184 == 0) {
        for (int32_t i = 0; i < 0x1a; i++) {
            self->State5c[i] = 0;
        }
        self->State5c[0] = 3;
        self->State5c[1] = 0x3f800000;
        self->State5c[2] = 0x3f800000;
        self->State5c[3] = 0x3f800000;
        self->State5c[4] = 0x3f800000;
        self->State5c[16] = 0;
        self->State5c[17] = 0xbf800000;
        self->State5c[18] = 0;
        self->State5c[19] = 0x461c4000;
    }
    return 0;
}
GP4_IMPL(0x004fb120, FUN_004fb120, "thiscall(ptr[0x630]:{0x180:u8{=0,1}, 0x182:u8{=0,1}, 0x184:u8{=0,1}, 0x188:ptr[8]:{4:u32{=1,2,40}}, 0xe8:ptr[0x10]:{4:ptr[0xba0]:{0xb80:u32{=0}, 0xb90:u32{=0}, 0xb98:i32{=0xffffffff}, 4:ptr[0x10]:{8:ptr[0x10]:com=IDirect3DDevice8}}, 8:ptr[0x10]:com=IDirect3DDevice8}}) -> i32; files={*.vso!:buf[0x10]:{0:u32{=0xfffe0101}, 4:u32{=0}, 8:u32{=0}, 0xc:u32{=0xffff}}}")

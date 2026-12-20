#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#define DAT_009faa40 GP4_ARRAY(uint8_t, 0x009faa40)
#define DAT_009faba0 GP4_ARRAY(uint8_t, 0x009faba0)
#define DAT_009faba8 GP4_ARRAY(char, 0x009faba8)
#define G32(a) GP4_GLOBAL(uint32_t, a)

#pragma pack(push, 1)
struct Renderer_0044d190 { uint8_t Unknown00[8]; IDirect3DDevice8* Device08; };
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

// Queries the device for D3D info blocks 6 and 5 into globals, formats them with the message at 0x63e4c0
// into the buffer at 0x9faba8 and (when `output` is set) sends that to OutputDebugStringA.
// FUNCTION: GP4 0x0044d190
uint8_t* __fastcall DeviceDiagnosticsDump(Renderer_0044d190* self, void* /*edx*/, const char* label, int32_t output) {
    self->Device08->GetInfo(6, &DAT_009faba0[0], 8);
    IDirect3DDevice8* dev = self->Device08;
    dev->GetInfo(5, &DAT_009faa40[0], 0x160);
    gp4::cdecl_<0x005db088, int>(
        &DAT_009faba8[0], &GP4_ARRAY(const char, 0x0063e4c0)[0], label,
        G32(0x009faac4), G32(0x009faacc), G32(0x009faad8), G32(0x009faadc), G32(0x009faae0),
        G32(0x009faae4), G32(0x009faae8), G32(0x009faaec), G32(0x009faac8), G32(0x009faadc),
        G32(0x009fab48), G32(0x009fab50), G32(0x009fab5c), G32(0x009fab60), G32(0x009fab64),
        G32(0x009fab68), G32(0x009fab6c), G32(0x009fab70), G32(0x009fab4c), G32(0x009fab60),
        G32(0x009faba0), G32(0x009faba4));
    if (static_cast<uint8_t>(output) != 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(&DAT_009faba8[0]);
    }
    return &DAT_009faa40[0];
}
GP4_IMPL(0x0044d190, DeviceDiagnosticsDump, "thiscall(ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, ptr[0x40]:u8{=0x41,0x42,0x43}, i32{=0,1}) -> i32")

#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Renderer_0044d100 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device08;
    uint8_t Unknown0c[0x24c4 - 0xc];
    uint16_t Red24c4[0x100];
    uint16_t Green26c4[0x100];
    uint16_t Blue28c4[0x100];
    uint8_t Pending2ac4;
    uint8_t Unknown2ac5[0x2ad8 - 0x2ac5];
    uint32_t Flags2ad8;
};
#pragma pack(pop)

// Widens each of the three 256-entry gamma tables by copying the low byte into the high byte, then sets the
// device's gamma ramp (calibrated when `calibrate` is set and flag 0x100000 is on). Only when flag 0x20000 is on.
// FUNCTION: GP4 0x0044d100
void __fastcall FUN_0044d100(Renderer_0044d100* self, void* /*edx*/, int32_t calibrate) {
    const uint32_t flags = self->Flags2ad8;
    if ((flags & 0x20000) != 0) {
        uint32_t mode = 0;
        if (static_cast<uint8_t>(calibrate) != 0 && (flags & 0x100000) != 0) {
            mode = 1;
        }
        for (int32_t i = 0; i < 0x100; i++) {
            self->Red24c4[i] = static_cast<uint16_t>((self->Red24c4[i] << 8) | self->Red24c4[i]);
            self->Green26c4[i] = static_cast<uint16_t>((self->Green26c4[i] << 8) | self->Green26c4[i]);
            self->Blue28c4[i] = static_cast<uint16_t>((self->Blue28c4[i] << 8) | self->Blue28c4[i]);
        }
        self->Device08->SetGammaRamp(mode, reinterpret_cast<const D3DGAMMARAMP*>(&self->Red24c4[0]));
        self->Pending2ac4 = 0;
    }
}
GP4_IMPL(0x0044d100, FUN_0044d100, "thiscall(ptr[0x2ae0]:{0*2744/4:u32, 8:ptr[16]:com=IDirect3DDevice8, 0x2ad8:u32{=0,0x20000,0x100000,0x120000}}, i32{=0,1,0x100}) -> void")

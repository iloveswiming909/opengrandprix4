#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_0044d000 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device08;
    uint8_t Unknown0c[0x24b8];
    uint16_t Ramp24c4[3][256];
    uint8_t Flag2ac4;
    uint8_t Flag2ac5;
    uint8_t Unknown2ac6[0x12];
    uint32_t Flags2ad8;
};
#pragma pack(pop)

// Returns the cached gamma ramp; on first use reads it from the device and widens it to 16 bits
// (duplicating whichever byte holds the data).
// FUNCTION: GP4 0x0044d000
uint16_t* __fastcall FUN_0044d000(Unknown_0044d000* self) {
    if ((self->Flags2ad8 & 0x20000) == 0) {
        return nullptr;
    }
    if (self->Flag2ac5 == 0) {
        self->Device08->GetGammaRamp(reinterpret_cast<D3DGAMMARAMP*>(self->Ramp24c4));
        uint16_t high = 0;
        for (int i = 0; i < 256; i++) {
            high |= (self->Ramp24c4[0][i] | self->Ramp24c4[2][i] | self->Ramp24c4[1][i]) & 0xff00;
        }
        if (high == 0) {
            for (int i = 0; i < 256; i++) {
                self->Ramp24c4[0][i] = (uint16_t)((self->Ramp24c4[0][i] << 8) | self->Ramp24c4[0][i]);
                self->Ramp24c4[1][i] = (uint16_t)((self->Ramp24c4[1][i] << 8) | self->Ramp24c4[1][i]);
                self->Ramp24c4[2][i] = (uint16_t)((self->Ramp24c4[2][i] << 8) | self->Ramp24c4[2][i]);
            }
        } else {
            for (int i = 0; i < 256; i++) {
                self->Ramp24c4[0][i] |= self->Ramp24c4[0][i] >> 8;
                self->Ramp24c4[1][i] |= self->Ramp24c4[1][i] >> 8;
                self->Ramp24c4[2][i] |= self->Ramp24c4[2][i] >> 8;
            }
        }
        self->Flag2ac5 = 1;
    }
    self->Flag2ac4 = 1;
    return &self->Ramp24c4[0][0];
}
GP4_IMPL(0x0044d000, FUN_0044d000, "thiscall(ptr[0x2ae0]:{8:ptr[4]:{0:ptr[0x60]:{0x4c:u32{=0x005a82a0}}}, 0x24c4*768/2:u16{=0,1,0x7f,0x80,0xff}, 0x24ce:u16{=0,0,0x100,0x8000}, 0x26ce:u16{=0,0,0,0x1200}, 0x2ac0:u16{=0,0,0,0xab00}, 0x2ac5:u8{=0,0,1}, 0x2ad8:u32{=0,0x20000,0xffffffff}}) -> i32")

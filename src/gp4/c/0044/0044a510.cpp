#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct CGP4DEVICE_Caps {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device08;
    uint8_t Unknown0c[4];
    int32_t DeviceType10;
    uint8_t Flags14;
    uint8_t Unknown15[0x557];
    uint8_t HasFlag20_56c;
    uint8_t HasFlag40_56d;
    uint8_t Unknown56e[0x255e];
    D3DCAPS8 Caps2acc;
};
#pragma pack(pop)

// Queries the D3D8 device capabilities (through IDirect3D8::GetDeviceCaps when the device type is 1 and
// bit 0x40 of the flags byte is set, else IDirect3DDevice8::GetDeviceCaps), records PrimitiveMiscCaps
// bits 0x20 and 0x40 as two flag bytes and keeps the D3DCAPS8 copy at +0x2acc.
// FUNCTION: GP4 0x0044a510
void __fastcall FUN_0044a510(CGP4DEVICE_Caps* self, void* /*edx*/) {
    D3DCAPS8 caps = {};  // the original copies whatever stack bytes a failed query leaves
    int hr;
    self->HasFlag20_56c = 0;
    self->HasFlag40_56d = 0;
    if (self->DeviceType10 == 1 && (self->Flags14 & 0x40) != 0) {
        IDirect3D8* d3d;
        self->Device08->GetDirect3D(&d3d);
        hr = d3d->GetDeviceCaps(0, self->DeviceType10, &caps);
        d3d->Release();
    } else {
        hr = self->Device08->GetDeviceCaps(&caps);
    }
    if (hr >= 0) {
        if ((caps.PrimitiveMiscCaps & 0x20) != 0) {
            self->HasFlag20_56c = 1;
        }
        if ((caps.PrimitiveMiscCaps & 0x40) != 0) {
            self->HasFlag40_56d = 1;
        }
    }
    self->Caps2acc = caps;
}
GP4_IMPL(0x0044a510, FUN_0044a510, "thiscall(ptr[0x3000]:{8:ptr[16]:com=IDirect3DDevice8, 0x10:u32{=0,1}, 0x14:u8{=0,0x40}}) -> void; comfail=off")

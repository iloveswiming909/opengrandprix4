#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005ce020 {
    IDirect3DVertexBuffer8* Buffer00;
    uint8_t Unknown04[0x14];
    uint32_t Color18;
    uint8_t Unknown1c[0xc];
    int32_t Large28;        // != 0: lock 0x240 bytes (24 vertices), else 0x60 (4 vertices)
    uint8_t Unknown2c[4];
    uint32_t Flags30;       // bit 0 set when the colour has no alpha byte
};
#pragma pack(pop)

// Stores `color` and writes it into the dword at +0xc of every 0x18-byte vertex of the locked
// vertex buffer (4 vertices, or 24 when +0x28 is set), then flags whether its top byte is zero.
// FUNCTION: GP4 0x005ce020
void __fastcall FUN_005ce020(Unknown_005ce020* self, void* /*edx*/, uint32_t color) {
    self->Color18 = color;
    if (self->Buffer00 != nullptr) {
        uint8_t* data = reinterpret_cast<uint8_t*>(&color);
        uint32_t count = 4;
        uint32_t size = 0x60;
        if (self->Large28 != 0) {
            count = 0x18;
            size = 0x240;
        }
        self->Buffer00->Lock(0, size, &data, 0);
        for (uint32_t i = 0; i < count; i++) {
            *reinterpret_cast<uint32_t*>(data + 0xc) = color;
            data += 0x18;
        }
        if (self->Buffer00 != nullptr) {
            self->Buffer00->Unlock();
        }
    }
    if ((self->Color18 & 0xff000000u) == 0) {
        self->Flags30 = self->Flags30 | 1;
    } else {
        self->Flags30 = self->Flags30 & 0xfffffffeu;
    }
}
GP4_IMPL(0x005ce020, FUN_005ce020, "thiscall(ptr[0x40]:{0:nptr[16]:com=IDirect3DVertexBuffer8{length=576}, 0x28:u32{=0,1}, 0x30:u32[0..3]}, u32{=0,0x01000000,0x00ffffff,0x80808080}) -> void; comfail=off")

// Lane A2 probe: pin enough vertex-buffer bytes for both lock sizes.

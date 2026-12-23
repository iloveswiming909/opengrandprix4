#include <gp4/gp4.h>
#include <gp4/com.h>

#pragma pack(push, 1)
struct Unknown_005b3dc0 {
    void** Vptr00;
    uint8_t Unknown04[0x36 - 4];
    uint16_t Count36;
    uint8_t Unknown38[3];
    uint8_t Flag3b;
    uint8_t Unknown3c[0x194 - 0x3c];
    uint8_t Flag194;
    uint8_t Flag195;
    uint8_t Unknown196[0x1a0 - 0x196];
    uint8_t Flag1a0;
    uint8_t Unknown1a1[3];
    IUnknown_* Object1a4;
    uint8_t Unknown1a8[0x1cc - 0x1a8];
    IUnknown_* Object1cc;
    IUnknown_* Object1d0;
};
#pragma pack(pop)

typedef void(__fastcall* Slot80_005b3dc0)(Unknown_005b3dc0*, void*, int32_t);

// Calls virtual method 0x80 for every channel, releases the three COM objects and resets the state flags.
// FUNCTION: GP4 0x005b3dc0
int32_t __fastcall FUN_005b3dc0(Unknown_005b3dc0* self, void* /*edx*/) {
    if (self->Count36 > 0) {
        int32_t channel = 0;
        do {
            ((Slot80_005b3dc0)self->Vptr00[0x80 / 4])(self, 0, channel);
            channel++;
        } while ((uint16_t)channel < self->Count36);
    }
    if (self->Object1d0 != 0) {
        self->Object1d0->Release();
        self->Object1d0 = 0;
    }
    if (self->Object1cc != 0) {
        self->Object1cc->Release();
        self->Object1cc = 0;
    }
    if (self->Object1a4 != 0) {
        self->Object1a4->Release();
        self->Object1a4 = 0;
    }
    self->Flag1a0 = 0;
    self->Flag195 = 1;
    self->Flag194 = 1;
    self->Flag3b = 0;
    return 0;
}
GP4_IMPL(0x005b3dc0, FUN_005b3dc0,
         "thiscall(ptr[0x1e0]:{*bytes, 0:ptr[0x90]:{0x80:u32{=0x005a82b0,0x005a8270}}, 0x36:u16{=0,1,2,3}, 0x1a4:nptr[16]:com=IDirectSoundBuffer, 0x1cc:nptr[16]:com=IDirectSound3DListener, 0x1d0:nptr[16]:com=IDirectSound8}) -> i32")

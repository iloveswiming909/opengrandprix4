#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005ab120 {
    uint8_t Unknown00[0x1c];
    int32_t** Sound1c;
    uint8_t Unknown20[0x5d];
    uint8_t Flag7d;
    uint8_t Unknown7e[6];
    uint8_t Done84;
    uint8_t Unknown85[0x1f];
    int32_t Ptra4;
    int32_t Ptra8;
    int32_t Resultac;
};
#pragma pack(pop)

typedef int32_t(__fastcall* Slot2)(void* self, void* edx, void* a, int32_t b);
typedef int32_t(__fastcall* Slot3)(void* self, void* edx, int32_t a, int32_t b, int32_t c);

// FUNCTION: GP4 0x005ab120
int32_t __fastcall SoundSlot_BindVoice(Unknown_005ab120* self, void* /*edx*/, int32_t flag) {
    if (self->Done84 == 1) {
        return 0x1773;
    }
    if (self->Ptra8 == 0) {
        return 0x1775;
    }
    int32_t b = self->Ptra4;
    if (b == 0) {
        return 0x1775;
    }
    if (self->Sound1c == nullptr) {
        return 0x1776;
    }
    int32_t local = 0;
    int32_t r = reinterpret_cast<Slot2>((*self->Sound1c)[0x70 / 4])(self->Sound1c, nullptr, &local, b);
    if (r != 0) {
        return r;
    }
    int32_t p = self->Ptra8;
    r = reinterpret_cast<Slot3>((*self->Sound1c)[0x60 / 4])(self->Sound1c, nullptr, local, p, self->Ptra4);
    if (r != 0) {
        return r;
    }
    if ((uint8_t)flag == 1 && self->Ptra8 != 0 && self->Flag7d == 0) {
        gp4::cdecl_<0x00446a60, int32_t>(self->Ptra8);
        self->Ptra8 = 0;
    }
    self->Done84 = 1;
    self->Resultac = local;
    return 0;
}
GP4_IMPL(0x005ab120, SoundSlot_BindVoice, "thiscall(ptr[0x100]:{0x1c:nptr[0x290]:{0:ptr[0x80]:{0x60:u32{=0x005a9d40,0x005a8350}, 0x70:u32{=0x005a8620}}, 0xc:ptr[0x10]:{0:ptr[0x40]:{0x14:u32{=0x005a82b0,0x005a8270}}}}, 0x7d:u8{=0,1}, 0x84:u8{=0,1}, 0xa4:i32{=0,1,5}, 0xa8:nptr[0x40]:bytes}, i32{=0,1,0x101}) -> i32")

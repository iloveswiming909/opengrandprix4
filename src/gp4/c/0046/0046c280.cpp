#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046c280_Point {  // 0x14 bytes
    float Prev00;
    float X04;
    float Y08;
    float Unknown0c;
    float Zero10;
};

struct Unknown_0046c280 {
    int32_t Unknown00;
    int32_t Unknown04;
    uint8_t Unknown08[0x21c];
    int32_t Param224;
    Unknown_0046c280_Point Points228[15];
    uint8_t Flag354;
    uint8_t Mode355;
    uint8_t Flag356;
};
#pragma pack(pop)

#define DAT_005f0768 GP4_GLOBAL(float, 0x005f0768)
#define DAT_005f076c GP4_GLOBAL(float, 0x005f076c)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046c280
Unknown_0046c280* __fastcall CAnim_Ctor(Unknown_0046c280* self, void* /*edx*/, int32_t param, uint8_t mode) {
    self->Param224 = param;
    self->Mode355 = mode;
    for (int i = 0; i < 15; i++) {
        Unknown_0046c280_Point* p = &self->Points228[i];
        p->Zero10 = 0.0f;
        if (self->Mode355 == 1) {
            p->X04 = (float)gp4::cdecl_<0x005db0e7, int>() * DAT_005f076c;
            p->Y08 = (float)gp4::cdecl_<0x005db0e7, int>() * DAT_005f0768;
        } else {
            p->X04 = (float)gp4::cdecl_<0x005db0e7, int>() * DAT_005f076c;
            p->Y08 = (float)gp4::cdecl_<0x005db0e7, int>() * DAT_005f0768;
        }
        p->Prev00 = p->X04;
    }
    self->Unknown04 = 0;
    self->Unknown00 = 0;
    self->Flag354 = 0;
    self->Flag356 = 0;
    return self;
}
GP4_IMPL(0x0046c280, CAnim_Ctor, "thiscall(ptr[0x360]:bytes, i32, u8{0,1,2}) -> u32")

#include <gp4/gp4.h>

struct Unknown_005cfde0_Object {
    virtual void Slot00() = 0;
    virtual void Slot04(float x, float y, int flag) = 0;
};

#pragma pack(push, 1)
struct Unknown_005cfde0 {
    uint8_t Unknown00[0x1c];
    float Unknown1c;
    float Unknown20;
    uint8_t Object24[0x5e0];
    uint8_t Object604[0x5e0];
    uint8_t Objectbe4[0x5e0];
    uint8_t Object11c4[0x5e0];
    uint8_t Object17a4[0x5e0];
    float Unknown1d84;
    float Unknown1d88;
    float Unknown1d8c;
};
#pragma pack(pop)

#define DAT_005fa740 GP4_GLOBAL(float, 0x005fa740)
#define DAT_005fa748 GP4_GLOBAL(float, 0x005fa748)

// FUNCTION: GP4 0x005cfde0
void __fastcall FUN_005cfde0(Unknown_005cfde0* self, void*, float x, float y) {
    self->Unknown1d84 = x;
    self->Unknown1d88 = y;
    reinterpret_cast<Unknown_005cfde0_Object*>(self->Object24)->Slot04(x - self->Unknown1c, y, 0);
    reinterpret_cast<Unknown_005cfde0_Object*>(self->Objectbe4)->Slot04(
        self->Unknown1d84 - self->Unknown20,
        self->Unknown1d88 - self->Unknown1d8c * DAT_005fa748, 0);
    reinterpret_cast<Unknown_005cfde0_Object*>(self->Object604)->Slot04(
        self->Unknown1d84 - self->Unknown20,
        self->Unknown1d8c + self->Unknown1d88, 0);
    reinterpret_cast<Unknown_005cfde0_Object*>(self->Object17a4)->Slot04(
        self->Unknown1d84 - self->Unknown20,
        (self->Unknown1d88 - self->Unknown1d8c * DAT_005fa748) - self->Unknown1d8c * DAT_005fa740, 0);
    reinterpret_cast<Unknown_005cfde0_Object*>(self->Object11c4)->Slot04(
        self->Unknown1d84 - self->Unknown20,
        self->Unknown1d8c * DAT_005fa748 + self->Unknown1d8c + self->Unknown1d88, 0);
}
GP4_IMPL(0x005cfde0, FUN_005cfde0, "thiscall(ptr[0x1d90]:{0x1c:f32[-1000..1000], 0x20:f32[-1000..1000], 0x24*5/0x5e0:u32{=0x005fa138}, 0x1d8c:f32[-1000..1000]}, f32[-1000..1000], f32[-1000..1000]) -> void")

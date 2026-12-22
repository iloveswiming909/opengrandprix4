#include <gp4/gp4.h>

#define DAT_005f0514 GP4_GLOBAL(float, 0x005f0514)

#pragma pack(push, 1)
struct Unknown_00464fb0_State {
    uint8_t  Unknown000[0x23c];
    uint8_t  Enabled23c;
    uint8_t  Unknown23d[3];
    uint32_t Color240;
    float    Offset244[3];
    uint32_t Color250;
};

struct Unknown_00464fb0 {
    uint8_t                 Unknown000[4];
    Unknown_00464fb0_State* State4;
    uint8_t                 Unknown008[0x1a0 - 8];
    float                   Vec1a0[3];
    float                   Color1ac[6];
};
#pragma pack(pop)

// Copies a colour (six packed bytes scaled to floats) and a negated offset
// vector from the state object into the render object when it is enabled.
// FUNCTION: GP4 0x00464fb0
void __fastcall FUN_00464fb0(Unknown_00464fb0* self, void* /*edx*/) {
    Unknown_00464fb0_State* s = self->State4;
    if (s->Enabled23c != 0) {
        self->Color1ac[0] = (float)((s->Color240 >> 16) & 0xff) * DAT_005f0514;
        self->Color1ac[1] = (float)((s->Color240 >> 8) & 0xff) * DAT_005f0514;
        self->Color1ac[2] = (float)(s->Color240 & 0xff) * DAT_005f0514;
        self->Color1ac[3] = (float)((s->Color250 >> 16) & 0xff) * DAT_005f0514;
        self->Color1ac[4] = (float)((s->Color250 >> 8) & 0xff) * DAT_005f0514;
        self->Color1ac[5] = (float)(s->Color250 & 0xff) * DAT_005f0514;
        uint32_t* dst = reinterpret_cast<uint32_t*>(self->Vec1a0);
        const uint32_t* src = reinterpret_cast<const uint32_t*>(s->Offset244);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        self->Vec1a0[0] = -self->Vec1a0[0];
        self->Vec1a0[1] = -self->Vec1a0[1];
        self->Vec1a0[2] = -self->Vec1a0[2];
    }
}
GP4_IMPL(0x00464fb0, FUN_00464fb0, "thiscall(ptr[0x1c8]:{0x4:ptr[0x258]:{0x23c:u8{=0,1}, 0x240:u32, 0x244:f32, 0x248:f32, 0x24c:f32, 0x250:u32}}) -> void; globals=fuzz:i32")

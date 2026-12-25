#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00482fa0 {
    uint8_t* Map00;                          // +0x00 byte map of 0x200-byte rows
    uint8_t Unknown04[0x18c];
    uint8_t Table190[0x100];                 // +0x190
    uint8_t Unknown290[0x100];
    uint8_t Table390[0x100];                 // +0x390
    uint8_t Unknown490[0x40494 - 0x490];
    uint8_t* Map40494;                       // +0x40494 0x200 x 0x200 byte map (wraps)
    uint8_t Unknown40498[0xc];
    uint8_t Blend404a4;                      // +0x404a4 blend weight
};
#pragma pack(pop)

// The 16-bit form of 0x00482df0: looks up the wrapping map (+0x40494) at (x, y) and the map at
// +0 at (row, col), maps their positive difference through the byte tables and packs the blend
// as a 4:4:4:4 colour. The 8-bit products are shifted right by 10, so both channels are zero.
// Builds the 256-entry colour table 0xa4bbd8 once, while the flag 0x643999 is set.
// FUNCTION: GP4 0x00482fa0
uint16_t __fastcall FUN_00482fa0(Unknown_00482fa0* self, void* /*edx*/, int x, int y, int row,
                                 int col) {
    uint8_t a = self->Map40494[((y & 0x1ff) << 9) + (x & 0x1ff)];
    uint8_t b = self->Map00[(row << 9) + col];
    if (GP4_GLOBAL(uint8_t, 0x00643999) != 0) {
        GP4_GLOBAL(uint8_t, 0x00643999) = 0;
        uint8_t alpha = 0xe6;
        for (int i = 0; i < 0x80; i++) {
            uint8_t v = (uint8_t)(i + i);
            if (i * 2 > 0x80) v = 0x80;
            GP4_ARRAY(uint32_t, 0x00a4bbd8)[i] = (uint32_t)v * 0x10101 - 0x1a000000;
        }
        for (int i = 0x80; i < 0x100; i++) {
            alpha--;
            GP4_ARRAY(uint32_t, 0x00a4bbd8)[i] = (uint32_t)(i & 0xff) * 0x10101 + ((uint32_t)alpha << 24);
        }
    }
    int d = (int)b - (int)a;
    if (d <= 0) d = 0;
    uint8_t level = (uint8_t)(0xff - self->Table190[d]);
    int j = 0xff - level;
    uint8_t k = level > 0xbe ? self->Table390[j] : self->Table190[j];
    uint8_t* entry = (uint8_t*)&GP4_ARRAY(uint32_t, 0x00a4bbd8)[0xff - level];
    uint8_t hi = (uint8_t)((entry[3] - k) * self->Blend404a4);
    uint8_t lo = (uint8_t)((entry[0] - level) * self->Blend404a4);
    return (uint16_t)(((hi >> 10) << 12) + (lo >> 10) * 0x111);
}
GP4_IMPL(0x00482fa0, FUN_00482fa0, "thiscall(ptr[0x404a8]:{0:ptr[0x800]:bytes, 0x190*256:u8, 0x390*256:u8, 0x40494:ptr[0x1000]:bytes, 0x404a4:u32}, i32{=0,1,0x200,0x1ff,0xfffffe00}, i32{=0,1,6,0x200,0x207,0xfffffe00}, i32[0..2], i32[0..511]) -> u16; gfields={0x00643999:u8{=0,1}}")

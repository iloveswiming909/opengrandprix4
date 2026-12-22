#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046f460 {
    uint32_t Words[0x362];
};
#pragma pack(pop)

#define DAT_00a4a210 GP4_GLOBAL(uint32_t, 0x00a4a210)

// Initialises an object from its three arguments (stored at words 0x13, 0x14 and 0x305): clears its
// state words, sets four unit floats (1.0) at words 0x16/0x1b/0x20/0x25 (a 4x4-like diagonal block),
// two pi/2 angles at words 0x321/0x323..0x325, resets the counters and stores 0x126 in
// the global 0x00a4a210. Returns this.
// FUNCTION: GP4 0x0046f460
Unknown_0046f460* __fastcall SessionRecord_Init(Unknown_0046f460* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    uint32_t* w = self->Words;
    w[0x13] = a;
    w[0x14] = b;
    w[0x305] = c;
    w[0x12] = 0;
    w[0x11] = 0;
    w[0x326] = 2;
    reinterpret_cast<uint8_t*>(w)[0xc7c] = 0;
    uint32_t* p = &w[0x323];
    int32_t n = 2;
    do {
        p[-2] = 0x3fc90fdb;
        p[0] = 0x3fc90fdb;
        p++;
        n--;
    } while (n != 0);
    w[0x24] = 0;
    w[0x23] = 0;
    w[0x22] = 0;
    w[0x21] = 0;
    w[0x1f] = 0;
    w[0x1e] = 0;
    w[0x1d] = 0;
    w[0x1c] = 0;
    w[0x1a] = 0;
    w[0x19] = 0;
    w[0x18] = 0;
    w[0x17] = 0;
    w[0x25] = 0x3f800000;
    w[0x20] = 0x3f800000;
    w[0x1b] = 0x3f800000;
    w[0x16] = 0x3f800000;
    w[0x327] = 0xffffffff;
    w[0x32e] = 0x80;
    w[0x32d] = 0x80;
    w[0x361] = 0x3f800000;
    w[0x360] = 0;
    w[0x35f] = 0;
    w[0] = 0;
    DAT_00a4a210 = 0x126;
    return self;
}
GP4_IMPL(0x0046f460, SessionRecord_Init, "thiscall(ptr[0xe00]:bytes, i32, i32, i32) -> i32")

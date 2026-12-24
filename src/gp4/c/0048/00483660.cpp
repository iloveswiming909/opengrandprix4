#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_483660 {
    uint8_t Unknown00[0x80];
    int32_t Size80;
    uint8_t Unknown84[4];
    int32_t Seed88;
};
#pragma pack(pop)

// Fills a 16 x 16 byte noise tile mirrored at the edges, doubles it `levels` times with the
// tiling and smoothing passes, and with `tile` set repeats the result over a Size80 square.
// FUNCTION: GP4 0x00483660
int __fastcall FUN_00483660(Unknown_483660* self, void* /*edx*/, uint8_t* dst, int levels, int tile) {
    uint8_t buf[0x10000];
    uint8_t* out = buf;
    if (tile == 0) out = dst;
    uint8_t* p = out;
    gp4::cdecl_<0x005dd54f, int>((int)&self->Seed88);

    int k = 0;
    int countdown = 15;
    do {
        int row = k;
        if (countdown < 5) row = countdown;
        int up = 0;
        int down = 0x357;
        do {
            int col = up;
            if (down < 0x11d) col = down;
            int seed = self->Seed88;
            uint32_t n = (uint32_t)(col + seed * 131 + row);
            n ^= n << 13;
            int32_t v = (int32_t)((n * (n * n * 0x3d73u + 0xc0ae5u) - 0x2df722f3u) & 0x7fffffffu);
            gp4::x87::Ext t = gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428))
                - gp4::x87::ext_i32(v) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0920));
            if ((gp4::x87::fcom(t, gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x500) == 0x100)
                t = t * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f06b0));
            t = t * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0924));
            gp4::Regs c = {};
            c.st_in = 1;
            gp4::x87::set_in_st(c, 0, t);
            gp4::call_regs(0x005daabc, c);
            *p++ = (uint8_t)c.eax;
            down -= 0x39;
            up += 0x39;
        } while (down > -0x39);
        k++;
        countdown--;
    } while (countdown > -1);

    int size = 0x10;
    if (levels > 0) {
        int n = levels;
        do {
            gp4::thiscall_<0x004835b0, int>(self, out, size);
            size += size;
            gp4::thiscall_<0x00483380, int>(self, out, size, size);
        } while (--n != 0);
    }

    if (tile != 0) {
        for (int y = 0; y < self->Size80; y++) {
            uint8_t* d = dst + self->Size80 * y;
            for (int x = 0; x < self->Size80; x++) {
                *d++ = out[x % size + (y % size) * size];
            }
        }
    }
    return 1;
}
GP4_IMPL(0x00483660, FUN_00483660, "thiscall(ptr[0x90]:{0x80:i32[0..80],0x88:i32}, ptr[0x4000]:bytes, i32[-1..3], i32{=0,1}) -> i32; maxinsn=40000000; wall=1800")

// Lane A2 item-49 retry: seed participates as seed*131, per the add before edx*2.

// Retried with the specs/heavy.json evidence-backed fixed-work budget.

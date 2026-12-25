#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005fa124 GP4_GLOBAL(float, 0x005fa124)
#define DAT_009ed798 GP4_ARRAY(uint8_t, 0x009ed798)

namespace x = gp4::x87;

static float F(const uint8_t* p, int off) { return *reinterpret_cast<const float*>(p + off); }
static uint32_t U(const uint8_t* p, int off) { return *reinterpret_cast<const uint32_t*>(p + off); }
static int I(const uint8_t* p, int off) { return *reinterpret_cast<const int*>(p + off); }
static uint32_t& W(uint8_t* p, int off) { return *reinterpret_cast<uint32_t*>(p + off); }
static uint32_t Bits(float f) { return *reinterpret_cast<uint32_t*>(&f); }
static float Flt(uint32_t v) { return *reinterpret_cast<float*>(&v); }
static uint32_t High(uint64_t v) { return static_cast<uint32_t>(v >> 32); }

// Destroys the line list whose head is at self+head; edx keeps what the last callee left in it.
static __forceinline void FreeList(uint8_t* self, int head, uint32_t& edx) {
    while (W(self, head) != 0) {
        uint8_t* node = reinterpret_cast<uint8_t*>(W(self, head));
        uint32_t next = W(node, 0x30);
        if (node != 0) {
            gp4::thiscall_<0x005c43e0, int>(node);
            edx = High(gp4::cdecl_<0x00446a60, uint64_t>(node));
        }
        W(self, head) = next;
    }
}

// Rebuilds one of the two sets of grid lines (and, for set 1, their labels).
// Callers read edx afterwards: it is whatever the last callee left (or the incoming value).
// FUNCTION: GP4 0x005c69b0
void __cdecl FUN_005c69b0(gp4::Regs* r, int which) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    uint32_t edx = r->edx;
    if (which == 0) {
        x::Ext ratio = x::ext_f32(F(self, 0x90)) / x::ext_f32(F(self, 0x2c0));
        int count = I(self, 0x388);
        float lo = x::narrow_f32(ratio * x::ext_f32(F(self, 0x2bc)));
        float hi = x::narrow_f32(ratio * x::ext_f32(F(self, 0x2b8)));
        float step = x::narrow_f32(x::ext_f32(F(self, 0x90)) / x::ext_i32(count) / x::ext_f32(F(self, 0x2c0)));
        FreeList(self, 0x28c, edx);
        for (int i = 0; i < count; i++) {
            uint32_t color = U(self, 0x25c);
            x::Ext v = x::ext_i32(i) * x::ext_f32(step);
            float vf = x::narrow_f32(v);
            if ((x::fcom(v, x::ext_f32(lo)) & 0x4100) == 0 &&
                (x::fcom(x::ext_f32(vf), x::ext_f32(hi)) & 0x100) != 0) {
                void* mem = gp4::cdecl_<0x00446a40, void*>(0x34);
                uint8_t* line = mem != 0 ? gp4::thiscall_<0x005c43c0, uint8_t*>(mem) : 0;
                float y = x::narrow_f32(x::ext_f32(F(self, 0x88)) + x::ext_f32(F(self, 0x90)) +
                                        x::ext_f32(lo) - x::ext_f32(vf));
                gp4::thiscall_<0x005bc300, int>(line, 1, U(self, 0x84), Bits(y), color, 1);
                edx = High(gp4::thiscall_<0x005bc560, uint64_t>(line, U(self, 0x8c), 0, color));
                W(line, 0x30) = W(self, 0x28c);
                W(self, 0x28c) = reinterpret_cast<uint32_t>(line);
            }
        }
    } else if (which == 1) {
        x::Ext ratio = x::ext_f32(F(self, 0x8c)) / x::ext_f32(F(self, 0x2b4));
        float lo = x::narrow_f32(ratio * x::ext_f32(F(self, 0x2b0)));
        float hi = x::narrow_f32(ratio * x::ext_f32(F(self, 0x2ac)));
        float step;
        float unit;
        int count;
        if (self[0x3cc] != 0) {
            count = I(self, 0x38c);
            x::Ext n = x::ext_i32(count);
            step = x::narrow_f32(x::ext_f32(F(self, 0x8c)) / n / x::ext_f32(F(self, 0x2b4)));
            unit = x::narrow_f32(x::ext_f32(F(self, 0x2a4)) / n);
        } else {
            gp4::thiscall_<0x005c68e0, int>(self, 1);
            x::Ext d = x::ext_f32(F(self, 0x294)) - x::ext_f32(F(self, 0x298));
            unit = Flt(U(self, 0x3d8));
            d = d / x::ext_f32(F(self, 0x3d8));
            step = x::narrow_f32(x::ext_f32(F(self, 0x8c)) / d / x::ext_f32(F(self, 0x2b4)));
            gp4::Regs c{};
            c.st_in = 1;
            x::set_in_st(c, 0, x::ext_f32(F(self, 0x8c)) / x::ext_f32(step) / x::ext_f32(F(self, 0x2b4)));
            gp4::call_regs(0x005daabc, c);
            edx = c.edx;
            count = static_cast<int>(c.eax) + 1;
        }
        FreeList(self, 0x290, edx);
        for (int i = 0; i < count; i++) {
            uint32_t color = U(self, 0x25c);
            x::Ext fi = x::ext_i32(i);
            float fif = x::narrow_f32(fi);
            x::Ext v = fi * x::ext_f32(step);
            float vf = x::narrow_f32(v);
            if ((x::fcom(v, x::ext_f32(lo)) & 0x4100) == 0 &&
                (x::fcom(x::ext_f32(vf), x::ext_f32(hi)) & 0x100) != 0) {
                void* mem = gp4::cdecl_<0x00446a40, void*>(0x34);
                uint8_t* line = mem != 0 ? gp4::thiscall_<0x005c43c0, uint8_t*>(mem) : 0;
                float px = x::narrow_f32(x::ext_f32(F(self, 0x84)) - x::ext_f32(lo) + x::ext_f32(vf));
                gp4::thiscall_<0x005bc300, int>(line, 1, Bits(px), U(self, 0x88), color, 1);
                gp4::thiscall_<0x005bc560, int>(line, 0, U(self, 0x90), color);
                W(line, 0x30) = W(self, 0x290);
                W(self, 0x290) = reinterpret_cast<uint32_t>(line);

                void* tmem = gp4::cdecl_<0x00446a40, void*>(0x5e0);
                void* text = tmem != 0 ? gp4::thiscall_<0x005bd350, void*>(tmem) : 0;
                W(line, 0x2c) = reinterpret_cast<uint32_t>(text);
                uint32_t font = U(self, 0x7c);
                float value = x::narrow_f32(x::ext_f32(fif) * x::ext_f32(unit));
                float ty = x::narrow_f32(x::ext_f32(F(self, 0x90)) + x::ext_f32(F(self, 0x88)) +
                                         x::ext_f32(DAT_005fa124));
                float tx = x::narrow_f32(x::ext_f32(F(self, 0x84)) - x::ext_f32(lo) + x::ext_f32(vf));
                edx = High(gp4::thiscall_<0x005bd760, uint64_t>(
                    reinterpret_cast<void*>(W(line, 0x2c)), 0, 0, Bits(tx), Bits(ty), 0x3f000000, 0x3dcccccd,
                    U(self, 0xf8), U(self, 0x384), 1, font, font, font, 9, &value, 0,
                    static_cast<int>(static_cast<int8_t>(self[0x114])), DAT_009ed798));
            }
        }
    }
    r->edx = edx;
}
GP4_IMPL(0x005c69b0, FUN_005c69b0, "regs(ecx:ptr[0x3e0]:{*bytes, 0x7c:u32[0..3], 0x84:f32{=0.5,10.0,100.0}, 0x88:f32{=0.25,20.0}, 0x8c:f32{=100.0,64.0,3.0}, 0x90:f32{=100.0,48.0,7.0}, 0xf8:u32{=1,2}, 0x114:u8{=0,1}, 0x25c:u32, 0x28c:nptr[0x34]:{0x30:nptr[0x34]:{0x30:u32{=0}}}, 0x290:nptr[0x34]:{0x30:nptr[0x34]:{0x30:u32{=0}}}, 0x294:f32{=8.0,4.0}, 0x298:f32{=0.0,1.0}, 0x2a4:f32{=10.0,3.0}, 0x2ac:f32{=0.75,1.0,2.0}, 0x2b0:f32{=-1.0,0.1,0.3}, 0x2b4:f32{=1.0,3.0}, 0x2b8:f32{=0.75,1.0,2.0}, 0x2bc:f32{=-1.0,0.1,0.3}, 0x2c0:f32{=1.0,3.0}, 0x384:u32{=1,2}, 0x388:i32[0..5], 0x38c:i32[0..5], 0x3cc:u8{=0,1}, 0x3d0:f32{=1.0,2.0,3.0},0x3d8:f32{=1.0,2.0,3.0}}, edx:u32, arg0:i32{=0,1,2}) -> (edx); pop=4; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off")

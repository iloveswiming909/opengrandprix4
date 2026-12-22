#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)

// __ftol: truncates the x87 value and returns its low dword.
static __declspec(noinline) uint32_t TruncateToLevel(const gp4::x87::Ext& value) {
    gp4::Regs c{};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return c.eax;
}

// Resets the object's 25 nodes (0x2a0 bytes each from +0x174): re-parents each one from the table at
// 0x006448c0, copies its 0x40-byte block from +0x4368, and then derives the packed colour at +0x98 from the
// table entry at 0x00644030 selected by +0x20 and +0x24 (colour dword, float factor).
// FUNCTION: GP4 0x00486dc0
void __fastcall FUN_00486dc0(uint8_t* self) {
    GP4_FIELD(int32_t, self, 0xcc) = -1;
    GP4_FIELD(int32_t, self, 0xd0) = -1;
    GP4_FIELD(uint8_t, self, 0x4a04) = 1;
    GP4_FIELD(int32_t, self, 0x4b5c) = 0;
    GP4_FIELD(uint8_t, self, 0x4a54) = 0;

    int32_t index = 0;
    const uint32_t* source = reinterpret_cast<const uint32_t*>(self + 0x4368);
    uint8_t* node = self + 0x174;
    for (int32_t entry = 0x006448c0; entry < 0x006449ec; entry += 0xc) {
        node[0x160] = 1;
        gp4::thiscall_<0x00487650, void>(self, index, *reinterpret_cast<const uint32_t*>(entry));
        ++index;
        node[0] = 1;
        uint32_t* target = reinterpret_cast<uint32_t*>(node + 0x1c0);
        for (int i = 0; i < 0x10; i++) {
            target[i] = source[i];
        }
        GP4_FIELD(uint8_t, self, 0x4a07) = 1;
        node[0x1c] = 1;
        source += 0x10;
        node += 0x2a0;
    }

    const int32_t row = GP4_FIELD(int32_t, self, 0x24) + GP4_FIELD(int32_t, self, 0x20) * 2;
    const uint32_t colour = GP4_ARRAY(uint32_t, 0x00644030)[row * 2];
    const float factor = GP4_ARRAY(float, 0x00644034)[row * 2];
    GP4_FIELD(float, self, 0xa0) = factor;
    const gp4::x87::Ext scaled = gp4::x87::ext_f32(factor) * gp4::x87::ext_f32(DAT_005f0424);
    const gp4::x87::Ext rest = gp4::x87::ext_f32(DAT_005f0428) - scaled;
    GP4_FIELD(uint32_t, self, 0x9c) = colour;
    const float gain = gp4::x87::narrow_f32(scaled + scaled);
    const gp4::x87::Ext offset = rest * gp4::x87::ext_f32(DAT_005f0448);

    uint32_t red = TruncateToLevel(gp4::x87::ext_i32((colour >> 16) & 0xff) * gp4::x87::ext_f32(gain) + offset);
    if (red > 0xff) {
        red = 0xff;
    }
    uint32_t green = TruncateToLevel(gp4::x87::ext_i32((colour >> 8) & 0xff) * gp4::x87::ext_f32(gain) + offset);
    if (green > 0xff) {
        green = 0xff;
    }
    uint32_t blue = TruncateToLevel(gp4::x87::ext_i32(colour & 0xff) * gp4::x87::ext_f32(gain) + offset);
    if (blue > 0xff) {
        blue = 0xff;
    }
    GP4_FIELD(uint32_t, self, 0x98) = (((red << 8) | green) << 8) | blue;
}
GP4_IMPL(0x00486dc0, FUN_00486dc0, "thiscall(ptr[0x4e00]:{*bytes, 0x20:u32[0..3], 0x24:u32[0..1], 0x168*25/0x2a0:u32{=0x19}, 0x16c*25/0x2a0:u32{=0,1,2,0x19}}) -> void; gfields={0x00644030*8/8:u32, 0x00644034*8/8:f32{=0.0,0.25,0.5,0.75,1.0,0.3,2.0,-1.0}}")

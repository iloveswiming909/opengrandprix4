#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_0046f5d0 {
    uint8_t Unknown00[0xc7c];
    uint8_t Enabled0c7c;
    uint8_t Unknown0c7d[0x7];
    float Values0c84[11];
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f04bc GP4_GLOBAL(float, 0x005f04bc)
#define DAT_005f0798 GP4_GLOBAL(float, 0x005f0798)

static inline float f32_from_bits(uint32_t u) { union { uint32_t u; float f; } c; c.u = u; return c.f; }
static inline uint32_t f32_bits(float f) { union { uint32_t u; float f; } c; c.f = f; return c.u; }

enum : uint16_t { X87_C0 = 0x0100, X87_C2 = 0x0400, X87_C3 = 0x4000 };

// Decays the cockpit look angles at Values0c84[index] (pitch) and
// Values0c8c[index] (yaw, the same array two slots on) toward the centre,
// clamping the pitch to pi/2. Does nothing while Enabled0c7c is clear.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046f5d0
void __fastcall HandleCockpitLookCenter(Unknown_0046f5d0* self, void* /*edx*/, int32_t index)
{
    using namespace gp4::x87;
    if (self->Enabled0c7c == 0) return;
    float* values = self->Values0c84;

    if (f32_bits(values[index]) != 0x3fc90fdb) {
        Ext a = ext_f32(values[index]);
        uint16_t cc = fcom(a, ext_f32(DAT_005f04bc));
        if ((cc & (X87_C0 | X87_C3)) == 0) {
            Ext f = (a - ext_f32(DAT_005f04bc)) * ext_f32(DAT_005f0424);
            uint16_t c2 = fcom(f, ext_f32(DAT_005f0798));
            if (((c2 & X87_C0) != 0) == ((c2 & X87_C2) != 0)) {
                values[index] = narrow_f32(a - f);
            } else {
                values[index] = f32_from_bits(0x3fc90fdb);
            }
        } else {
            Ext f = (ext_f32(DAT_005f04bc) - a) * ext_f32(DAT_005f0424);
            uint16_t c2 = fcom(f, ext_f32(DAT_005f0798));
            if (((c2 & X87_C0) != 0) == ((c2 & X87_C2) != 0)) {
                values[index] = narrow_f32(f + a);
            } else {
                values[index] = f32_from_bits(0x3fc90fdb);
            }
        }
    }

    {
        Ext y = ext_f32(values[index + 2]);
        uint16_t cc = fcom(y, ext_f32(DAT_005f0420));
        if (((cc & X87_C2) != 0) == ((cc & X87_C3) != 0)) {
            uint16_t cc1 = fcom(y, ext_f32(DAT_005f0420));
            if ((cc1 & (X87_C0 | X87_C3)) != 0) {
                Ext v = fchs(y) * ext_f32(DAT_005f0424);
                uint16_t c2 = fcom(v, ext_f32(DAT_005f0798));
                if (((c2 & X87_C0) != 0) == ((c2 & X87_C2) != 0)) {
                    values[index + 2] = narrow_f32(v + ext_f32(values[index + 2]));
                } else {
                    values[index + 2] = 0.0f;
                }
            } else {
                Ext v = y * ext_f32(DAT_005f0424);
                uint16_t c2 = fcom(v, ext_f32(DAT_005f0798));
                if (((c2 & X87_C0) != 0) != ((c2 & X87_C2) != 0)) {
                    values[index + 2] = 0.0f;
                }
            }
        }
    }
}
GP4_IMPL(0x0046f5d0, HandleCockpitLookCenter, "thiscall(ptr[0xcb4]:{0xc7c:u8{0,1}, 0xc84*11/4:u32{=0x0,0x80000000,0x3f800000,0xbf800000,0x40000000,0xc0000000,0x42c80000,0xc2c80000,0x38d1b717,0xb8d1b717,0x3fc90fda,0x3fc90fdb,0x3fc90fdc}}, i32[0..8]) -> void")

#include <gp4/gp4.h>
#include <gp4/x87.h>

#define g_fZero GP4_GLOBAL(float, 0x005f0420)       // 0.0f
#define g_fColorMax GP4_GLOBAL(float, 0x005f0448)   // 255.0f

#pragma pack(push, 1)
struct Unknown_004650e0_Light {
    uint8_t Unknown000[0x1a0];
    float Direction1a0[3];
    float Diffuse1ac[3];    // red, green, blue
    float Ambient1b8[3];    // red, green, blue
    uint8_t Unknown1c4[4];
};
struct Unknown_004650e0_Vertex {
    uint8_t Unknown00[0xc];
    float Normal0c[3];
    uint32_t Color18;       // ARGB
};
#pragma pack(pop)

// CRT __ftol: takes the value on the x87 stack, returns it truncated.
static uint32_t ToInt_004650e0(const gp4::x87::Ext& value) {
    gp4::Regs c = {};
    gp4::x87::set_in_st(c, 0, value);
    c.st_in = 1;
    gp4::call_regs(0x005daabc, c);
    return c.eax;
}

// One channel, lit: ambient * min(colour, 255) + the diffuse part, capped at 255.
static uint32_t Channel_004650e0(const gp4::x87::Ext& colour, float ambient, const gp4::x87::Ext& diffuse) {
    using namespace gp4::x87;
    const bool below = (fcom(ext_f32(g_fColorMax), colour) & 0x0500u) == 0x0100u;
    const uint32_t lit = ToInt_004650e0((below ? ext_f32(g_fColorMax) : colour) * ext_f32(ambient) + diffuse);
    return lit > 0xffu ? 0xffu : lit;
}

// Lights a vertex colour with one directional light: colour = colour * diffuse * max(normal . direction, 0)
// + colour * ambient per channel, alpha 0xff. A channel is a byte, so its cap at 255 before the ambient never acts.
// FUNCTION: GP4 0x004650e0
void __fastcall FUN_004650e0(Unknown_004650e0_Light* light, void* /*edx*/, Unknown_004650e0_Vertex* vertex) {
    using namespace gp4::x87;
    Ext facing = ext_f32(light->Direction1a0[2]) * ext_f32(vertex->Normal0c[2]) +
                 ext_f32(light->Direction1a0[1]) * ext_f32(vertex->Normal0c[1]);
    facing = facing + ext_f32(light->Direction1a0[0]) * ext_f32(vertex->Normal0c[0]);
    if ((fcom(facing, ext_f32(g_fZero)) & 0x0500u) == 0x0100u) {   // below zero: the light is behind
        facing = ext_f32(g_fZero);
    }

    const uint32_t colour = vertex->Color18;
    const float diffuseRed = narrow_f32(facing * ext_f32(light->Diffuse1ac[0]));
    const float diffuseBlue = narrow_f32(facing * ext_f32(light->Diffuse1ac[2]));
    const Ext diffuseGreen = facing * ext_f32(light->Diffuse1ac[1]);
    const Ext red = ext_i32(static_cast<int32_t>((colour >> 16) & 0xff));
    const Ext green = ext_i32(static_cast<int32_t>((colour >> 8) & 0xff));
    const Ext blue = ext_i32(static_cast<int32_t>(colour & 0xff));

    const uint32_t r = Channel_004650e0(red, light->Ambient1b8[0], red * ext_f32(diffuseRed));
    const uint32_t g = Channel_004650e0(green, light->Ambient1b8[1], green * diffuseGreen);
    const uint32_t b = Channel_004650e0(blue, light->Ambient1b8[2], blue * ext_f32(diffuseBlue));
    vertex->Color18 = 0xff000000u | (r << 16) | (g << 8) | b;
}
GP4_IMPL(0x004650e0, FUN_004650e0,
         "thiscall(ptr[0x1c8]:{0x1a0*3/4:f32[-1..1], 0x1ac*3/4:f32[0..2], 0x1b8*3/4:f32[0..2]}, ptr[0x20]:{0xc*3/4:f32[-1..1], 0x18:u32}) -> void")

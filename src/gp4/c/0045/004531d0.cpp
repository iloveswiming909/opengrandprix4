#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004531d0_Vert {
    float X00;
    float Y04;
    float Z08;
};
#pragma pack(pop)

struct Unknown_004531d0_Args {
    const uint16_t* Tri;
    float* A;
    float* B;
    float* C;
    float* D;
};

// The body sits in its own frame so that compiler spills never land in the caller's arguments.
static __declspec(noinline) void plane_004531d0(const Unknown_004531d0_Args* args) {
    using namespace gp4::x87;
    const uint16_t* tri = args->Tri;
    float* a = args->A;
    float* b = args->B;
    float* c = args->C;
    float* d = args->D;
    const Unknown_004531d0_Vert* verts = GP4_GLOBAL(const Unknown_004531d0_Vert*, 0x009fb0c0);
    Unknown_004531d0_Vert v0 = verts[tri[0]];
    Unknown_004531d0_Vert v1 = verts[tri[1]];
    Unknown_004531d0_Vert v2 = verts[tri[2]];

    Ext e1x = ext_f32(v1.X00) - ext_f32(v0.X00);
    Ext e1y = ext_f32(v1.Y04) - ext_f32(v0.Y04);
    Ext e1z = ext_f32(v1.Z08) - ext_f32(v0.Z08);
    float e2x = narrow_f32(ext_f32(v2.X00) - ext_f32(v0.X00));
    float e2y = narrow_f32(ext_f32(v2.Y04) - ext_f32(v0.Y04));
    Ext e2z = ext_f32(v2.Z08) - ext_f32(v0.Z08);

    *a = narrow_f32(e2z * e1y - ext_f32(e2y) * e1z);
    *b = narrow_f32(ext_f32(e2x) * e1z - e2z * e1x);
    Ext nz = e1x * ext_f32(e2y) - ext_f32(e2x) * e1y;
    *c = narrow_f32(nz);
    *d = narrow_f32(fchs(ext_f32(v0.X00) * ext_f32(*a) + ext_f32(v0.Y04) * ext_f32(*b) +
                         nz * ext_f32(v0.Z08)));

    Ext z = ext_f32(*c);
    Ext x = ext_f32(*a);
    Ext y = ext_f32(*b);
    Ext len = fsqrt(z * z + y * y + x * x);
    Ext scale = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / len;
    if ((fcom(ext_f32(*b), ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x0500u) == 0x0100u) {
        scale = fchs(scale);
    }
    *a = narrow_f32(scale * ext_f32(*a));
    *b = narrow_f32(scale * ext_f32(*b));
    *c = narrow_f32(scale * ext_f32(*c));
    *d = narrow_f32(scale * ext_f32(*d));
}

// Plane a*x + b*y + c*z + d = 0 of the triangle whose three vertex indices into [0x9fb0c0]
// are in tri: the normal (v1 - v0) x (v2 - v0) is scaled to the length held at 0x5f0428 and
// flipped, together with d, when its y component is below the value at 0x5f0420.
// FUNCTION: GP4 0x004531d0
void __cdecl FUN_004531d0(const uint16_t* tri, float* a, float* b, float* c, float* d) {
    Unknown_004531d0_Args args = {tri, a, b, c, d};
    plane_004531d0(&args);
}
GP4_IMPL(0x004531d0, FUN_004531d0,
         "cdecl(ptr[8]:u16[0..15], ptr[8]:f32, ptr[8]:f32, ptr[8]:f32, ptr[8]:f32) -> void; gfields={0x009fb0c0:ptr[0xc0]:f32}")

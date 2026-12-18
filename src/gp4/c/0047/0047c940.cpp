#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec3_0047c940 { float x, y, z; };
struct Vertex_0047c940 { float x, y, z; uint32_t color; float u, v; };
#pragma pack(pop)

#define DAT_005f04dc GP4_GLOBAL(float, 0x005f04dc)
#define DAT_005f0660 GP4_GLOBAL(float, 0x005f0660)
#define DAT_005f0828 GP4_GLOBAL(float, 0x005f0828)
#define DAT_005f082c GP4_GLOBAL(float, 0x005f082c)
#define DAT_005f0830 GP4_GLOBAL(float, 0x005f0830)
#define DAT_006433f4 GP4_GLOBAL(float, 0x006433f4)
#define DAT_00a4b310 GP4_GLOBAL(float, 0x00a4b310)
#define DAT_00a4a310 GP4_ARRAY(float, 0x00a4a310)

// Converts the value on the x87 stack to an int with the CRT truncation routine 0x005daabc.
static int32_t Ftol_0047c940(const gp4::x87::Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

#define EMIT_0047c940(P, U, V)          \
    vert = *cursor;                     \
    *cursor = vert + 1;                 \
    vert->x = (P).x;                    \
    vert->y = (P).y;                    \
    vert->z = (P).z;                    \
    vert->color = color;                \
    vert->u = (U);                      \
    vert->v = (V);

// Emits a billboard quad (two triangles, six 24-byte vertices) centred on the object's scaled
// int position (+0x18/0x1c/0x20), half-size = (+0x60) * 0x005f0830 * 0x006433f4, alpha from the
// packed value at +0x68 clamped to 0x80. Each corner is rotated by one of the 64 matrices in the
// table at 0x00a4a310, indexed by (frame - ftol(0x00a4b310 * 0x005f0660)) & 0x3f and reversed on
// odd frames, then transformed by the caller's matrix; both through the D3DX thunk 0x0055bdef.
static __declspec(noinline) void emitQuad_0047c940(Vertex_0047c940** cursor, uint8_t* obj, const void* matrix, int frame) {
    using namespace gp4::x87;

    unsigned alpha = (unsigned)(*(int16_t*)(obj + 0x68) << 7) >> 11;
    if (alpha > 0x80) alpha = 0x80;
    const uint32_t color = (alpha << 24) | 0xffffff;

    const Ext s = ext_i32(*(int*)(obj + 0x60)) * ext_f32(DAT_005f0830) * ext_f32(DAT_006433f4);

    Vec3_0047c940 pos;
    pos.x = narrow_f32(ext_i32(*(int*)(obj + 0x18)) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828));
    const Ext y = ext_i32(*(int*)(obj + 0x1c)) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828);
    pos.z = narrow_f32(ext_i32(*(int*)(obj + 0x20)) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828));
    pos.y = narrow_f32(y + ext_f32(DAT_005f04dc));

    const float sf = narrow_f32(s);
    const float nf = -sf;
    Vec3_0047c940 c0 = { nf, sf, 0.0f };
    Vec3_0047c940 c1 = { sf, sf, 0.0f };
    Vec3_0047c940 c2 = { sf, nf, 0.0f };
    Vec3_0047c940 c3 = { nf, nf, 0.0f };

    const int32_t f = Ftol_0047c940(ext_f32(DAT_00a4b310) * ext_f32(DAT_005f0660));
    unsigned idx = ((unsigned)frame - (unsigned)f) & 0x3f;
    if (frame & 1) idx = 0x3f - idx;
    const void* rot = DAT_00a4a310 + idx * 16;

    gp4::stdcall_<0x0055bdef, void*>(&c0, &c0, rot);
    gp4::stdcall_<0x0055bdef, void*>(&c1, &c1, rot);
    gp4::stdcall_<0x0055bdef, void*>(&c2, &c2, rot);
    gp4::stdcall_<0x0055bdef, void*>(&c3, &c3, rot);
    gp4::stdcall_<0x0055bdef, void*>(&c0, &c0, matrix);
    gp4::stdcall_<0x0055bdef, void*>(&c1, &c1, matrix);
    gp4::stdcall_<0x0055bdef, void*>(&c2, &c2, matrix);
    gp4::stdcall_<0x0055bdef, void*>(&c3, &c3, matrix);

    c0.x += pos.x; c0.y += pos.y; c0.z += pos.z;
    c1.x += pos.x; c1.y += pos.y; c1.z += pos.z;
    c2.x += pos.x; c2.y += pos.y; c2.z += pos.z;
    c3.x += pos.x; c3.y += pos.y; c3.z += pos.z;

    Vertex_0047c940* vert;
    EMIT_0047c940(c0, 0.01f, 0.51f)
    EMIT_0047c940(c1, 0.24f, 0.51f)
    EMIT_0047c940(c3, 0.01f, 0.74f)
    EMIT_0047c940(c1, 0.24f, 0.51f)
    EMIT_0047c940(c2, 0.24f, 0.74f)
    EMIT_0047c940(c3, 0.01f, 0.74f)
}

// FUNCTION: GP4 0x0047c940
int __cdecl FUN_0047c940(Vertex_0047c940** cursor, uint8_t* obj, const void* matrix, int frame) {
    emitQuad_0047c940(cursor, obj, matrix, frame);
    return 2;
}
GP4_IMPL(0x0047c940, FUN_0047c940,
         "cdecl(ptr[0x10]:{0:ptr[0xa0]:bytes}, ptr[0x70]:bytes, ptr[0x48]:f32, i32) -> i32")

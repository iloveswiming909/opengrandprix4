#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec3_0047cc50 { float x, y, z; };
struct Vertex_0047cc50 { float x, y, z; uint32_t color; float u, v; };
#pragma pack(pop)

#define DAT_005f04dc GP4_GLOBAL(float, 0x005f04dc)
#define DAT_005f0570 GP4_GLOBAL(float, 0x005f0570)
#define DAT_005f0828 GP4_GLOBAL(float, 0x005f0828)
#define DAT_005f082c GP4_GLOBAL(float, 0x005f082c)
#define DAT_005f0834 GP4_GLOBAL(float, 0x005f0834)
#define DAT_005f083c GP4_GLOBAL(float, 0x005f083c)
#define DAT_005f0840 GP4_GLOBAL(float, 0x005f0840)
#define DAT_00a4b310 GP4_GLOBAL(float, 0x00a4b310)
#define DAT_00a4a310 GP4_ARRAY(float, 0x00a4a310)

static int32_t Ftol_0047cc50(const gp4::x87::Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

#define EMIT_0047cc50(P, U, V)          \
    vert = *cursor;                     \
    *cursor = vert + 1;                 \
    vert->x = (P).x;                    \
    vert->y = (P).y;                    \
    vert->z = (P).z;                    \
    vert->color = 0xffffffff;           \
    vert->u = (U);                      \
    vert->v = (V);

// Emits a billboard quad (two triangles, six 24-byte vertices) centred on the object's scaled
// int position (+0x18/0x1c/0x20), half-size from +0x60 (enlarged when above 0x005f0570). Corners
// are rotated by one of 64 matrices at 0x00a4a310 and then by the caller's matrix (D3DX thunk
// 0x0055bdef). The texture rectangle depends on frame % 3.
static __declspec(noinline) void emitQuad_0047cc50(Vertex_0047cc50** cursor, uint8_t* obj, const void* matrix, int frame) {
    using namespace gp4::x87;

    Ext s = ext_i32(*(int*)(obj + 0x60)) * ext_f32(DAT_005f0840);

    Vec3_0047cc50 pos;
    pos.x = narrow_f32(ext_i32(*(int*)(obj + 0x18)) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828));
    const Ext y = ext_i32(*(int*)(obj + 0x1c)) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828);
    pos.z = narrow_f32(ext_i32(*(int*)(obj + 0x20)) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828));
    pos.y = narrow_f32(y + ext_f32(DAT_005f04dc));

    if ((fcom(s, ext_f32(DAT_005f0570)) & 0x4100) == 0) s = s * ext_f32(DAT_005f083c);

    const float sf = narrow_f32(s);
    const float nf = -sf;
    Vec3_0047cc50 c0 = { nf, sf, 0.0f };
    Vec3_0047cc50 c1 = { sf, sf, 0.0f };
    Vec3_0047cc50 c2 = { sf, nf, 0.0f };
    Vec3_0047cc50 c3 = { nf, nf, 0.0f };

    const int32_t f = Ftol_0047cc50(ext_f32(DAT_00a4b310) * ext_f32(DAT_005f0834));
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

    Vertex_0047cc50* vert;
    const int phase = frame % 3;
    if (phase == 1) {
        EMIT_0047cc50(c0, 0.26f, 0.76f)
        EMIT_0047cc50(c1, 0.52f, 0.76f)
        EMIT_0047cc50(c3, 0.26f, 0.98f)
        EMIT_0047cc50(c1, 0.52f, 0.76f)
        EMIT_0047cc50(c2, 0.52f, 0.98f)
        EMIT_0047cc50(c3, 0.26f, 0.98f)
    } else if (phase == 2) {
        EMIT_0047cc50(c0, 0.52f, 0.52f)
        EMIT_0047cc50(c1, 0.74f, 0.52f)
        EMIT_0047cc50(c3, 0.52f, 0.74f)
        EMIT_0047cc50(c1, 0.74f, 0.52f)
        EMIT_0047cc50(c2, 0.74f, 0.74f)
        EMIT_0047cc50(c3, 0.52f, 0.74f)
    } else {
        EMIT_0047cc50(c0, 0.52f, 0.76f)
        EMIT_0047cc50(c1, 0.74f, 0.76f)
        EMIT_0047cc50(c3, 0.52f, 0.98f)
        EMIT_0047cc50(c1, 0.74f, 0.76f)
        EMIT_0047cc50(c2, 0.74f, 0.98f)
        EMIT_0047cc50(c3, 0.52f, 0.98f)
    }
}

// FUNCTION: GP4 0x0047cc50
int __cdecl FUN_0047cc50(Vertex_0047cc50** cursor, uint8_t* obj, const void* matrix, int frame) {
    emitQuad_0047cc50(cursor, obj, matrix, frame);
    return 2;
}
GP4_IMPL(0x0047cc50, FUN_0047cc50,
         "cdecl(ptr[0x10]:{0:ptr[0xa0]:bytes}, ptr[0x70]:{*bytes,0x60:i32[-3000..3000]}, ptr[0x48]:f32, i32) -> i32; gfields={0x00a4b310:f32{=0.0,1.5,100.25,-7.0,12345.5}}")

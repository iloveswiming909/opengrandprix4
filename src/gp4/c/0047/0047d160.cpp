#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec3_0047d160 { float x, y, z; };
struct Vertex_0047d160 { float x, y, z; uint32_t color; float u, v; };
struct Quad_0047d160 { Vec3_0047d160 c[4]; Vec3_0047d160 pos; float s, ns; };
#pragma pack(pop)

#define DAT_005f0828 GP4_GLOBAL(float, 0x005f0828)
#define DAT_005f082c GP4_GLOBAL(float, 0x005f082c)
#define DAT_005f083c GP4_GLOBAL(float, 0x005f083c)
#define DAT_005f0840 GP4_GLOBAL(float, 0x005f0840)

#define EMIT(P, U, V)                 \
    vert = *cursor;                   \
    *cursor = vert + 1;               \
    vert->x = (P).x;                  \
    vert->y = (P).y;                  \
    vert->z = (P).z;                  \
    vert->color = color;              \
    vert->u = (U);                    \
    vert->v = (V);

// Emits a camera-facing quad (two triangles, six vertices) centred on the object's position,
// sized by field 0x60, alpha from field 0x68; the u range alternates with the parity of `frame`.
static __declspec(noinline) void emitQuad(Vertex_0047d160** cursor, uint8_t* obj, const void* matrix, int frame) {
    Quad_0047d160 q;
    unsigned idx = (unsigned)((int)*(int16_t*)(obj + 0x68) * 0x8f) / 800u;
    unsigned alpha = 0x8f;
    if (idx <= 0x8f) alpha = idx;
    uint32_t color = (alpha << 24) | 0xffffff;
    int radius = *(int*)(obj + 0x60);
    q.pos.x = (double)*(int*)(obj + 0x18) * DAT_005f082c * DAT_005f0828;
    q.pos.y = (double)*(int*)(obj + 0x1c) * DAT_005f082c * DAT_005f0828;
    q.pos.z = (double)*(int*)(obj + 0x20) * DAT_005f082c * DAT_005f0828;
    if (frame % 6 > 3)
        q.s = (double)radius * DAT_005f0840 * DAT_005f083c;
    else
        q.s = (double)radius * DAT_005f0840;
    q.ns = -q.s;

    Vec3_0047d160& c0 = q.c[0];
    Vec3_0047d160& c1 = q.c[1];
    Vec3_0047d160& c2 = q.c[2];
    Vec3_0047d160& c3 = q.c[3];
    c0.x = q.ns; c0.y = q.s;  c0.z = 0.0f;
    c1.x = q.s;  c1.y = q.s;  c1.z = 0.0f;
    c2.x = q.s;  c2.y = q.ns; c2.z = 0.0f;
    c3.x = q.ns; c3.y = q.ns; c3.z = 0.0f;
    gp4::stdcall_<0x0055bdef, void*>(&c0, &c0, matrix);
    gp4::stdcall_<0x0055bdef, void*>(&c1, &c1, matrix);
    gp4::stdcall_<0x0055bdef, void*>(&c2, &c2, matrix);
    gp4::stdcall_<0x0055bdef, void*>(&c3, &c3, matrix);

    const Vec3_0047d160& pos = q.pos;
    c0.x += pos.x; c0.y += pos.y; c0.z += pos.z;
    c1.x += pos.x; c1.y += pos.y; c1.z += pos.z;
    c2.x += pos.x; c2.y += pos.y; c2.z += pos.z;
    c3.x += pos.x; c3.y += pos.y; c3.z += pos.z;

    Vertex_0047d160* vert;
    if (frame % 2 == 0) {
        EMIT(c0, 0.52f, 0.02f)
        EMIT(c1, 0.74f, 0.02f)
        EMIT(c3, 0.52f, 0.24f)
        EMIT(c1, 0.74f, 0.02f)
        EMIT(c2, 0.74f, 0.24f)
        EMIT(c3, 0.52f, 0.24f)
    } else {
        EMIT(c0, 0.76f, 0.02f)
        EMIT(c1, 0.98f, 0.02f)
        EMIT(c3, 0.76f, 0.24f)
        EMIT(c1, 0.98f, 0.02f)
        EMIT(c2, 0.98f, 0.24f)
        EMIT(c3, 0.76f, 0.24f)
    }
}

// FUNCTION: GP4 0x0047d160
int __cdecl FUN_0047d160(Vertex_0047d160** cursor, uint8_t* obj, const void* matrix, int frame) {
    emitQuad(cursor, obj, matrix, frame);
    return 2;
}
GP4_IMPL(0x0047d160, FUN_0047d160,
         "cdecl(ptr[0x10]:{0:ptr[0xa0]:bytes}, ptr[0x70]:bytes, ptr[0x48]:f32, i32) -> i32")

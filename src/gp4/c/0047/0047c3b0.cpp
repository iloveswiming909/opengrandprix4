#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec3_0047c3b0 { float x, y, z; };
struct Vertex_0047c3b0 { float x, y, z; uint32_t color; float u, v; };
#pragma pack(pop)

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f04e0 GP4_GLOBAL(float, 0x005f04e0)
#define DAT_005f07c8 GP4_GLOBAL(double, 0x005f07c8)
#define DAT_005f0828 GP4_GLOBAL(float, 0x005f0828)
#define DAT_005f082c GP4_GLOBAL(float, 0x005f082c)
#define DAT_005f0834 GP4_GLOBAL(float, 0x005f0834)
#define DAT_005f0838 GP4_GLOBAL(float, 0x005f0838)
#define DAT_006433f4 GP4_GLOBAL(float, 0x006433f4)
#define DAT_00a4b310 GP4_GLOBAL(float, 0x00a4b310)
#define DAT_00a4a310 GP4_ARRAY(float, 0x00a4a310)

// Converts the value on the x87 stack to an int with the CRT truncation routine 0x005daabc.
static int32_t Ftol_0047c3b0(const gp4::x87::Ext& v) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, v);
    gp4::call_regs(0x005daabc, c);
    return (int32_t)c.eax;
}

#define EMIT_0047c3b0(P, U, V)          \
    vert = *cursor;                     \
    *cursor = vert + 1;                 \
    vert->x = (P).x;                    \
    vert->y = (P).y;                    \
    vert->z = (P).z;                    \
    vert->color = color;                \
    vert->u = (U);                      \
    vert->v = (V);

// Emits two shrinking billboard quads (12 vertices) around the object's scaled int position
// (+0x18/0x1c/0x20), half-size = (+0x60) * 0x005f0838 * 0x006433f4 multiplied by the double
// 0x005f07c8 each pass. Corners are rotated by one of the 64 matrices at 0x00a4a310, indexed by
// (frame - ftol(0x00a4b310 * 0x005f0834)) & 0x3f and reversed on odd frames, then transformed by
// the caller's matrix; both through the D3DX thunk 0x0055bdef. Odd frames (frame % 2 == 1) sample
// a sub-rectangle of the texture; three rand() jitters shift the centre between the two quads.
// The original reuses the caller's arg1 slot as the half-size local and the arg0 slot as the
// rand scratch dword; hslot/rslot point at those caller slots.
static __declspec(noinline) void emitQuads_0047c3b0(Vertex_0047c3b0** cursor, uint8_t* obj,
        const void* matrix, int frame, float* hslot, int* rslot) {
    using namespace gp4::x87;

    float& h = *hslot;
    int& scratch = *rslot;

    const uint32_t color = 0xffffffff;
    h = narrow_f32(ext_i32(*(int*)(obj + 0x60)) * ext_f32(DAT_005f0838) * ext_f32(DAT_006433f4));
    float ox = narrow_f32(ext_i32(*(int*)(obj + 0x18)) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828));
    float oy = narrow_f32(ext_i32(*(int*)(obj + 0x1c)) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828));
    float oz = narrow_f32(ext_i32(*(int*)(obj + 0x20)) * ext_f32(DAT_005f082c) * ext_f32(DAT_005f0828));
    const int parity = frame % 2;

    int n = 2;
    do {
        const float nf = -h;
        Vec3_0047c3b0 c0 = { nf, h, 0.0f };
        Vec3_0047c3b0 c1 = { h, h, 0.0f };
        Vec3_0047c3b0 c2 = { h, nf, 0.0f };
        Vec3_0047c3b0 c3 = { nf, nf, 0.0f };

        const int32_t f = Ftol_0047c3b0(ext_f32(DAT_00a4b310) * ext_f32(DAT_005f0834));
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

        c0.x += ox; c0.y += oy; c0.z += oz;
        c1.x += ox; c1.y += oy; c1.z += oz;
        c2.x += ox; c2.y += oy; c2.z += oz;
        c3.x += ox; c3.y += oy; c3.z += oz;

        Vertex_0047c3b0* vert;
        if (parity == 1) {
            EMIT_0047c3b0(c0, 0.76f, 0.52f)
            EMIT_0047c3b0(c1, 0.98f, 0.52f)
            EMIT_0047c3b0(c3, 0.76f, 0.96f)
            EMIT_0047c3b0(c1, 0.98f, 0.52f)
            EMIT_0047c3b0(c2, 0.98f, 0.76f)
            EMIT_0047c3b0(c3, 0.76f, 0.96f)
        } else {
            EMIT_0047c3b0(c0, 0.76f, 0.76f)
            EMIT_0047c3b0(c1, 0.98f, 0.76f)
            EMIT_0047c3b0(c3, 0.76f, 0.98f)
            EMIT_0047c3b0(c1, 0.98f, 0.76f)
            EMIT_0047c3b0(c2, 0.98f, 0.98f)
            EMIT_0047c3b0(c3, 0.76f, 0.98f)
        }

        scratch = gp4::cdecl_<0x005db0e7, int>();
        const float j1 = narrow_f32(ext_f32(DAT_005f0424) - ext_i32(scratch) * ext_f32(DAT_005f04e0));
        scratch = gp4::cdecl_<0x005db0e7, int>();
        const Ext j2 = ext_f32(DAT_005f0424) - ext_i32(scratch) * ext_f32(DAT_005f04e0);
        ox = narrow_f32(ext_f32(j1) * ext_f32(DAT_005f0424) + ext_f32(ox));
        oy = narrow_f32(j2 * ext_f32(DAT_005f0424) + ext_f32(oy));
        scratch = gp4::cdecl_<0x005db0e7, int>();
        const Ext j3 = ext_f32(DAT_005f0424) - ext_i32(scratch) * ext_f32(DAT_005f04e0);
        oz = narrow_f32(j3 * ext_f32(DAT_005f0424) + ext_f32(oz));

        --n;
        h = narrow_f32(ext_f32(h) * ext(DAT_005f07c8));
    } while (n != 0);
}

// FUNCTION: GP4 0x0047c3b0
int __cdecl Sprite_EmitJitteredQuads(Vertex_0047c3b0** cursor, uint8_t* obj, const void* matrix, int frame) {
    emitQuads_0047c3b0(cursor, obj, matrix, frame, (float*)&obj, (int*)&cursor);
    return 4;
}
GP4_IMPL(0x0047c3b0, Sprite_EmitJitteredQuads,
         "cdecl(ptr[0x10]:{0:ptr[0x140]:bytes}, ptr[0x70]:bytes, ptr[0x48]:f32, i32) -> i32")

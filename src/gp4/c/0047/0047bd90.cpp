#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_0047bd90_Vertex { float X, Y, Z; uint32_t Color; float U, V; };
struct Unknown_0047bd90_Source {
    uint8_t Unknown00[0x18];
    int32_t X18, Y1C, Z20;
    uint8_t Unknown24[0x60 - 0x24];
    int32_t Size60;
    uint8_t Unknown64[4];
    int16_t Alpha68;
};
struct Quad_0047bd90 { float c[4][3]; float off[3]; };
#pragma pack(pop)

static inline int32_t FloatToInt(const gp4::x87::Ext& value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static inline void Emit(Unknown_0047bd90_Vertex** out, float x, float y, float z, uint32_t color, float u, float v) {
    Unknown_0047bd90_Vertex* p = *out;
    *out = p + 1;
    p->X = x; p->Y = y; p->Z = z; p->Color = color; p->U = u; p->V = v;
}

// Builds a camera-facing quad (two triangles, six vertices) for a sprite: four corners +-size rotated by one of
// 64 matrices at 0x00a4a310 (picked from the angle at 0x00a4b310 plus `frame`, mirrored on odd frames), then by
// `matrix`, offset by the source position; the texture tile depends on frame parity and `alt`.
static __declspec(noinline) void emitSprite(Unknown_0047bd90_Vertex** out,
        const Unknown_0047bd90_Source* src, const void* matrix, int32_t frame, uint8_t alt) {
    using namespace gp4::x87;

    Quad_0047bd90 q;
    q.c[0][2] = 0.0f; q.c[1][2] = 0.0f; q.c[2][2] = 0.0f; q.c[3][2] = 0.0f;
    Ext size = ext_i32(src->Size60) * ext_f32(GP4_GLOBAL(float, 0x005f0830)) * ext_f32(GP4_GLOBAL(float, 0x006433f4));
    q.off[0] = narrow_f32(ext_i32(src->X18) * ext_f32(GP4_GLOBAL(float, 0x005f082c)) * ext_f32(GP4_GLOBAL(float, 0x005f0828)));
    Ext yy = ext_i32(src->Y1C) * ext_f32(GP4_GLOBAL(float, 0x005f082c)) * ext_f32(GP4_GLOBAL(float, 0x005f0828));
    q.off[2] = narrow_f32(ext_i32(src->Z20) * ext_f32(GP4_GLOBAL(float, 0x005f082c)) * ext_f32(GP4_GLOBAL(float, 0x005f0828)));
    q.off[1] = narrow_f32(yy + ext_f32(GP4_GLOBAL(float, 0x005f04dc)));
    float p = narrow_f32(size);
    float n = narrow_f32(fchs(size));
    q.c[0][0] = n; q.c[0][1] = p;
    q.c[1][0] = p; q.c[1][1] = p;
    q.c[2][0] = p; q.c[2][1] = n;
    q.c[3][0] = n; q.c[3][1] = n;

    uint32_t idx = static_cast<uint32_t>(FloatToInt(ext_f32(GP4_GLOBAL(float, 0x00a4b310))) + frame) & 0x3f;
    if (frame & 1) idx = 0x3f - idx;
    const void* rot = reinterpret_cast<const void*>(0x00a4a310 + idx * 0x40);
    for (int i = 0; i < 4; ++i) gp4::stdcall_<0x0055bdef, float*>(q.c[i], q.c[i], rot);
    for (int i = 0; i < 4; ++i) gp4::stdcall_<0x0055bdef, float*>(q.c[i], q.c[i], matrix);
    for (int i = 0; i < 4; ++i) {
        q.c[i][0] = q.c[i][0] + q.off[0];
        q.c[i][1] = q.c[i][1] + q.off[1];
        q.c[i][2] = q.c[i][2] + q.off[2];
    }

    // vertex alpha: field 0x68 scaled 0..800 -> 0..0x5f (unsigned magic divide; negative clamps high)
    uint32_t a = static_cast<uint32_t>(static_cast<int32_t>(src->Alpha68) * 0x5f) / 800;
    if (a > 0x5f) a = 0x5f;
    uint32_t color = (a << 24) | 0xffffff;
    int32_t kind = frame % 2;
    if (alt == 1) kind += 2;
    switch (kind) {
    case 1:
        Emit(out, q.c[0][0], q.c[0][1], q.c[0][2], color, 0.26f, 0.26f);
        Emit(out, q.c[1][0], q.c[1][1], q.c[1][2], color, 0.48f, 0.26f);
        Emit(out, q.c[3][0], q.c[3][1], q.c[3][2], color, 0.24f, 0.48f);
        Emit(out, q.c[1][0], q.c[1][1], q.c[1][2], color, 0.48f, 0.26f);
        Emit(out, q.c[2][0], q.c[2][1], q.c[2][2], color, 0.48f, 0.48f);
        Emit(out, q.c[3][0], q.c[3][1], q.c[3][2], color, 0.24f, 0.48f);
        return;
    case 2:
        Emit(out, q.c[0][0], q.c[0][1], q.c[0][2], color, 0.02f, 0.26f);
        Emit(out, q.c[1][0], q.c[1][1], q.c[1][2], color, 0.24f, 0.26f);
        Emit(out, q.c[3][0], q.c[3][1], q.c[3][2], color, 0.02f, 0.48f);
        Emit(out, q.c[1][0], q.c[1][1], q.c[1][2], color, 0.24f, 0.26f);
        Emit(out, q.c[2][0], q.c[2][1], q.c[2][2], color, 0.24f, 0.48f);
        Emit(out, q.c[3][0], q.c[3][1], q.c[3][2], color, 0.02f, 0.48f);
        return;
    case 3:
        Emit(out, q.c[0][0], q.c[0][1], q.c[0][2], color, 0.52f, 0.24f);
        Emit(out, q.c[1][0], q.c[1][1], q.c[1][2], color, 0.74f, 0.24f);
        Emit(out, q.c[3][0], q.c[3][1], q.c[3][2], color, 0.52f, 0.48f);
        Emit(out, q.c[1][0], q.c[1][1], q.c[1][2], color, 0.74f, 0.24f);
        Emit(out, q.c[2][0], q.c[2][1], q.c[2][2], color, 0.74f, 0.48f);
        Emit(out, q.c[3][0], q.c[3][1], q.c[3][2], color, 0.52f, 0.48f);
        return;
    default:  // kind 0 (and negative odd frames)
        Emit(out, q.c[0][0], q.c[0][1], q.c[0][2], color, 0.02f, 0.02f);
        Emit(out, q.c[1][0], q.c[1][1], q.c[1][2], color, 0.24f, 0.02f);
        Emit(out, q.c[3][0], q.c[3][1], q.c[3][2], color, 0.02f, 0.24f);
        Emit(out, q.c[1][0], q.c[1][1], q.c[1][2], color, 0.24f, 0.02f);
        Emit(out, q.c[2][0], q.c[2][1], q.c[2][2], color, 0.24f, 0.24f);
        Emit(out, q.c[3][0], q.c[3][1], q.c[3][2], color, 0.02f, 0.24f);
        return;
    }
}

// FUNCTION: GP4 0x0047bd90
int32_t __cdecl Sprite_EmitQuad(Unknown_0047bd90_Vertex** out, const Unknown_0047bd90_Source* src,
                             const void* matrix, int32_t frame, uint8_t alt) {
    emitSprite(out, src, matrix, frame, alt);
    return 2;
}
GP4_IMPL(0x0047bd90, Sprite_EmitQuad, "cdecl(ptr[8]:{0:ptr[0x98]:bytes}, ptr[0x70]:{0x18:i32[-100000..100000], 0x1c:i32[-100000..100000], 0x20:i32[-100000..100000], 0x60:i32[0..5000], 0x68:i16[-100..1000]}, ptr[0x48]:f32{=1.0,2.0,0.5}, i32[-70..70], u8{=0,1,2}) -> i32; globals=layout=sprite_0047bd90; gfields={0x00a4b310:f32{=0.0,1.5,-3.25,40.0}, 0x00a4a310*1024/4:f32{=1.0,0.25,2.0}}")

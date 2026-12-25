#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Point_0048fa10 { float x; float y; uint32_t z; };
struct Uv_0048fa10 { uint32_t u; uint32_t v; };
struct Shape_0048fa10 {
    int32_t count;
    uint8_t Unknown004[0x1e8 - 4];
    Point_0048fa10 points[44];
    Uv_0048fa10 uvs[44];
};
struct Vertex_0048fa10 {
    float x;
    float y;
    uint32_t z;
    uint32_t rhw;
    uint32_t colour;
    uint32_t u;
    uint32_t v;
};
#pragma pack(pop)

// FUNCTION: GP4 0x0048fa10
void __stdcall FUN_0048fa10(Shape_0048fa10* shape, float angle, float centreX, float centreY,
                            Vertex_0048fa10* vertices, int32_t* vertexCount)
{
    using namespace gp4::x87;
    Vertex_0048fa10* out = vertices + *vertexCount;
    for (int32_t i = 0; i < shape->count; i++, out++) {
        float x = shape->points[i].x;
        float y = shape->points[i].y;
        if (angle == GP4_GLOBAL(float, 0x005f0420)) {
            out->x = x;
            out->y = y;
        } else {
            float c = narrow_f32(fcos(ext_f32(angle)));
            float dx = narrow_f32(ext_f32(x) - ext_f32(centreX));
            float s = narrow_f32(fsin(ext_f32(angle)));
            float dy = narrow_f32(ext_f32(y) - ext_f32(centreY));
            Ext rx = ext_f32(dx) * ext_f32(c) + ext_f32(centreX) - ext_f32(dy) * ext_f32(s);
            Ext ry = ext_f32(s) * ext_f32(dx) + ext_f32(dy) * ext_f32(c) + ext_f32(centreY);
            out->x = narrow_f32(rx);
            out->y = narrow_f32(ry);
        }
        out->z = 0;
        out->rhw = 0x3f800000;
        out->colour = 0xffffffff;
        out->u = shape->uvs[i].u;
        out->v = shape->uvs[i].v;
    }
    *vertexCount += shape->count;
}
GP4_IMPL(0x0048fa10, FUN_0048fa10, "stdcall(ptr[0x560]:{*bytes,0:i32[-1..44],0x1e8*132/4:f32}, f32{=0.0,0.5,1.0,-2.5,3.1415927}, f32, f32, ptr[0x560]:bytes, ptr[8]:{0:i32[0..4]}) -> void")

#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Source_0047ba80 {
    uint8_t Unknown00[0x18];
    int32_t PosX18;
    int32_t PosY1c;
    int32_t PosZ20;
    uint8_t Unknown24[0x3c];
    int32_t Size60;
    uint8_t Unknown64[4];
    int16_t Age68;
};
struct Vertex_0047ba80 {
    float X;
    float Y;
    float Z;
    uint32_t Colour;
    float U;
    float V;
};
#pragma pack(pop)

static __forceinline void Emit_0047ba80(Vertex_0047ba80** cursor, const float* p, uint32_t colour,
                                        float u, float v) {
    Vertex_0047ba80* out = (*cursor)++;
    out->X = p[0];
    out->Y = p[1];
    out->Z = p[2];
    out->Colour = colour;
    out->U = u;
    out->V = v;
}

// Writes two textured triangles for one square of the object at `source`: rotated by one of 64
// table matrices, transformed by `matrix`, then moved to the object's position.
static __declspec(noinline) int Body_0047ba80(Vertex_0047ba80** cursor, Source_0047ba80* source,
                                              const float* matrix, uint32_t index, float* scale_out) {
    using namespace gp4::x87;
    int32_t age = source->Age68;
    uint32_t over = (uint32_t)(age - 0x40);
    if (over >= 500) {
        over = 500;
    }
    uint32_t colour = ((uint32_t)(age - (int32_t)over) << 21) | 0xffffff;

    const Source_0047ba80* object = source;
    float scale = narrow_f32(ext_i32(object->Size60) * ext_f32(GP4_GLOBAL(float, 0x005f0830)) *
                       ext_f32(GP4_GLOBAL(float, 0x006433f4)));
    float move[3];
    move[0] = narrow_f32(ext_i32(object->PosX18) * ext_f32(GP4_GLOBAL(float, 0x005f082c)) *
                         ext_f32(GP4_GLOBAL(float, 0x005f0828)));
    move[1] = narrow_f32(ext_i32(object->PosY1c) * ext_f32(GP4_GLOBAL(float, 0x005f082c)) *
                         ext_f32(GP4_GLOBAL(float, 0x005f0828)));
    move[2] = narrow_f32(ext_i32(object->PosZ20) * ext_f32(GP4_GLOBAL(float, 0x005f082c)) *
                         ext_f32(GP4_GLOBAL(float, 0x005f0828)));

    float low = narrow_f32(ext_f32(scale) * ext_f32(GP4_GLOBAL(float, 0x005f0794)));
    float high = narrow_f32(ext_f32(scale) * ext_f32(GP4_GLOBAL(float, 0x005f0424)));

    float corner[4][3];
    corner[0][0] = low;
    corner[0][1] = high;
    corner[0][2] = 0.0f;
    corner[1][0] = high;
    corner[1][1] = high;
    corner[1][2] = 0.0f;
    corner[2][0] = high;
    corner[2][1] = low;
    corner[2][2] = 0.0f;
    corner[3][0] = low;
    corner[3][1] = low;
    corner[3][2] = 0.0f;

    gp4::Regs r = {};
    r.st_in = 1;
    set_in_st(r, 0, ext_f32(GP4_GLOBAL(float, 0x00a4b310)) * ext_f32(GP4_GLOBAL(float, 0x005f0660)));
    gp4::call_regs(0x005daabc, r);
    uint32_t turn = (index - r.eax) & 0x3f;
    if (index & 1) {
        turn = 0x3f - turn;
    }
    const float* spin = GP4_ARRAY(float, 0x00a4a310) + turn * 16;

    gp4::stdcall_<0x0055bdef, int>(corner[0], corner[0], spin);
    gp4::stdcall_<0x0055bdef, int>(corner[1], corner[1], spin);
    gp4::stdcall_<0x0055bdef, int>(corner[2], corner[2], spin);
    gp4::stdcall_<0x0055bdef, int>(corner[3], corner[3], spin);
    gp4::stdcall_<0x0055bdef, int>(corner[0], corner[0], matrix);
    gp4::stdcall_<0x0055bdef, int>(corner[1], corner[1], matrix);
    gp4::stdcall_<0x0055bdef, int>(corner[2], corner[2], matrix);
    gp4::stdcall_<0x0055bdef, int>(corner[3], corner[3], matrix);
    corner[0][0] += move[0];
    corner[0][1] += move[1];
    corner[0][2] += move[2];
    corner[1][0] += move[0];
    corner[1][1] += move[1];
    corner[1][2] += move[2];
    corner[2][0] += move[0];
    corner[2][1] += move[1];
    corner[2][2] += move[2];
    corner[3][0] += move[0];
    corner[3][1] += move[1];
    corner[3][2] += move[2];

    Emit_0047ba80(cursor, corner[0], colour, 0.01f, 0.76f);
    Emit_0047ba80(cursor, corner[1], colour, 0.24f, 0.76f);
    Emit_0047ba80(cursor, corner[3], colour, 0.01f, 0.99f);
    Emit_0047ba80(cursor, corner[1], colour, 0.24f, 0.76f);
    Emit_0047ba80(cursor, corner[2], colour, 0.24f, 0.99f);
    Emit_0047ba80(cursor, corner[3], colour, 0.01f, 0.99f);
    *scale_out = scale;
    return 2;
}

// FUNCTION: GP4 0x0047ba80
void __cdecl FUN_0047ba80(gp4::Regs* r) {
    Vertex_0047ba80** cursor = GP4_REGS_ARG(0, Vertex_0047ba80**);
    Source_0047ba80* source = GP4_REGS_ARG(1, Source_0047ba80*);
    const float* matrix = GP4_REGS_ARG(2, const float*);
    const uint32_t index = GP4_REGS_ARG(3, uint32_t);
    float scale = 0.0f;
    const int out = Body_0047ba80(cursor, source, matrix, index, &scale);
    // The original leaves the scale behind in the `source` argument slot.
    GP4_WRITE_REGS_ARG(1, float, scale);
    r->eax = static_cast<uint32_t>(out);
}
GP4_IMPL(0x0047ba80, FUN_0047ba80, "regs(arg0:ptr[8]:{0:ptr[0x98]:bytes}, arg1:ptr[0x70]:{*bytes,0x18:i32[-100000..100000],0x1c:i32[-100000..100000],0x20:i32[-100000..100000],0x60:i32[-5000..5000],0x68:i16[-100..700]}, arg2:ptr[0x40]:f32{=1.0,-0.5,0.25,2.0,0.0}, arg3:u32) -> (eax); gfields={0x00a4a310*1024/4:f32{=1.0,-0.5,0.25,2.0,0.0}, 0x00a4b310:f32{=0.0,1.0,100.5,-37.25,100000.0}, 0x006433f4:f32{=1.0,0.5,3.25}}")

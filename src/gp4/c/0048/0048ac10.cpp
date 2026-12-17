#include <gp4/gp4.h>
#include <gp4/x87.h>

using namespace gp4::x87;

#pragma pack(push, 1)
struct Vec3_0048ac10 { float X; float Y; float Z; };
struct Matrix_0048ac10 { float m[16]; };
struct Unknown_0048ac10 {
    uint8_t Unknown000[0x334];
    Matrix_0048ac10 View334;
    uint8_t Unknown374[0x4a14 - 0x374];
    Vec3_0048ac10 Dir4a14;
    float Angle4a20;
    int32_t Value4a24;
};
#pragma pack(pop)

// Inverts the rotation part of the view matrix at +0x334 (0x55c8fa, D3DXMatrixInverse-shaped),
// transforms the two negated points through it (0x55be02, D3DXVec3TransformCoord-shaped),
// stores the normalised mid-point direction, a clamped [0.5,1] value in shader 0xe, and the
// heading angle of the direction.
// FUNCTION: GP4 0x0048ac10
void __fastcall FUN_0048ac10(Unknown_0048ac10* self, void* /*edx*/, Vec3_0048ac10 pa,
                            Vec3_0048ac10 pb, float value) {
    pa.X = -pa.X;
    pa.Y = -pa.Y;
    pa.Z = -pa.Z;
    pb.X = -pb.X;
    pb.Y = -pb.Y;
    pb.Z = -pb.Z;
    Matrix_0048ac10 inv = self->View334;
    self->Value4a24 = *(int32_t*)&value;
    inv.m[12] = 0.0f;
    inv.m[13] = 0.0f;
    inv.m[14] = 0.0f;
    gp4::stdcall_<0x0055c8fa, Matrix_0048ac10*>(&inv, (float*)nullptr, &inv);
    Vec3_0048ac10 b;
    Vec3_0048ac10 a;
    gp4::stdcall_<0x0055be02, Vec3_0048ac10*>(&b, &pb, &inv);
    gp4::stdcall_<0x0055be02, Vec3_0048ac10*>(&a, &pa, &inv);

    const Ext half = ext_f32(GP4_GLOBAL(float, 0x005f0424));
    Ext x = (ext_f32(a.X) + ext_f32(b.X)) * half;
    Vec3_0048ac10 dir;
    dir.Y = narrow_f32((ext_f32(a.Y) + ext_f32(b.Y)) * ext_f32(GP4_GLOBAL(float, 0x005f0424)));
    Ext z = (ext_f32(a.Z) + ext_f32(b.Z)) * ext_f32(GP4_GLOBAL(float, 0x005f0424));
    Ext len = fsqrt(z * z + ext_f32(dir.Y) * ext_f32(dir.Y) + x * x);
    uint16_t sw = fcom(len, ext_f32(GP4_GLOBAL(float, 0x005f06f0)));
    if ((sw & 0x4100) == 0 || (sw & 0x4100) == 0x4100) {
        Ext s = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / len;
        dir.X = narrow_f32(s * x);
        dir.Y = narrow_f32(ext_f32(dir.Y) * s);
        dir.Z = narrow_f32(s * z);
    } else {
        dir.X = 0.0f;
        dir.Y = 1.0f;
        dir.Z = 0.0f;
    }
    self->Dir4a14 = dir;

    sw = fcom(ext_f32(GP4_GLOBAL(float, 0x005f0428)), ext_f32(value));
    if ((sw & 0x0500) == 0x0100) {
        value = 1.0f;
    } else {
        sw = fcom(ext_f32(GP4_GLOBAL(float, 0x005f0424)), ext_f32(value));
        if ((sw & 0x4100) == 0) {
            value = 0.5f;
        }
    }
    uint8_t* shader = (uint8_t*)gp4::cdecl_<0x0045ee70, uint32_t>(0xe);
    *(float*)(shader + 0xa4) = value;

    Ext r = fsqrt(ext_f32(dir.Z) * ext_f32(dir.Z) + ext_f32(dir.X) * ext_f32(dir.X));
    sw = fcom(r, ext(GP4_GLOBAL(double, 0x005f0968)));
    if ((sw & 0x4100) != 0) {
        self->Angle4a20 = 0.0f;
        return;
    }
    Ext s = ext(GP4_GLOBAL(double, 0x005f07c0)) / r;
    self->Angle4a20 = narrow_f32(fpatan(ext_f32(dir.X) * s, ext_f32(dir.Z) * s) *
                                 ext(GP4_GLOBAL(double, 0x005f0960)));
}
GP4_IMPL(0x0048ac10, FUN_0048ac10, "thiscall(ptr[0x4a30]:{0x334*16/4:f32[-2..2]}, f32{=0.0,1.0,-1.0,37.5}, f32{=0.0,1.0,-1.0,37.5}, f32{=0.0,1.0,-1.0,37.5}, f32{=0.0,1.0,-1.0,-37.5}, f32{=0.0,1.0,-1.0,-37.5}, f32{=0.0,1.0,-1.0,-37.5}, f32{=0.2,0.5,0.7,1.0,1.5}) -> void; gfields={0x009fb430:ptr[0xb0]:bytes}")
